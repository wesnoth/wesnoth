/*
	Copyright (C) 2026
	Part of the Battle for Wesnoth Project https://www.wesnoth.org/

	This program is free software; you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation; either version 2 of the License, or
	(at your option) any later version.
	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY.

	See the COPYING file for more details.
*/

#pragma once

#include <boost/asio/error.hpp>
#include <boost/asio/io_context.hpp>
#include <boost/asio/ip/tcp.hpp>
#include <boost/asio/post.hpp>
#include <boost/asio/steady_timer.hpp>

#include <chrono>
#include <cstddef>
#include <functional>
#include <memory>
#include <utility>
#include <vector>

namespace network_asio
{
/**
 * Connects to whichever of several endpoints answers first.
 *
 * boost::asio::async_connect only moves on to the next endpoint once the current one has failed. If packets to it are
 * silently dropped, as happens with broken IPv6 connectivity, that takes until the OS gives up, often over a minute.
 *
 * This instead follows the connection attempt part of RFC 8305 ("Happy Eyeballs"): address families are alternated, and
 * the next attempt is started after a short delay without abandoning the earlier ones.
 *
 * Must be owned by a std::shared_ptr. All member functions must be called from the thread running the io_context, or
 * while nothing is running it.
 */
class connect_race : public std::enable_shared_from_this<connect_race>
{
public:
	using tcp = boost::asio::ip::tcp;
	using error_code = boost::system::error_code;

	/** Called exactly once, from the io_context. The socket is null if there was an error. */
	using handler = std::function<void(const error_code&, std::unique_ptr<tcp::socket>, const tcp::endpoint&)>;

	/** Time to wait for an attempt before starting the next one. This is the value recommended by RFC 8305. */
	static constexpr std::chrono::milliseconds attempt_delay{250};

	connect_race(boost::asio::io_context& io_context, const tcp::resolver::results_type& results, handler on_complete)
		: io_context_(io_context)
		, timer_(io_context)
		, endpoints_(interleave(results))
		, on_complete_(std::move(on_complete))
	{
	}

	void start()
	{
		if(endpoints_.empty()) {
			finish_later(boost::asio::error::host_not_found);
		} else {
			start_next();
		}
	}

	/** Abandons all attempts. The handler is called with operation_aborted, unless the race was already over. */
	void cancel()
	{
		if(!finished_) {
			finish_later(boost::asio::error::operation_aborted);
		}
	}

private:
	/** Alternates address families, otherwise keeping the resolver's order of preference. */
	static std::vector<tcp::endpoint> interleave(const tcp::resolver::results_type& results)
	{
		std::vector<tcp::endpoint> preferred, other, res;
		for(const auto& entry : results) {
			const tcp::endpoint ep = entry.endpoint();
			(preferred.empty() || ep.protocol() == preferred.front().protocol() ? preferred : other).push_back(ep);
		}

		for(std::size_t i = 0; i < preferred.size() || i < other.size(); ++i) {
			if(i < preferred.size()) {
				res.push_back(preferred[i]);
			}
			if(i < other.size()) {
				res.push_back(other[i]);
			}
		}
		return res;
	}

	void start_next()
	{
		const std::size_t index = sockets_.size();
		sockets_.push_back(std::make_unique<tcp::socket>(io_context_));
		++pending_;

		sockets_[index]->async_connect(endpoints_[index],
			[self = shared_from_this(), index](const error_code& ec) { self->handle_attempt(ec, index); });

		// This also cancels any previous wait.
		timer_.expires_after(attempt_delay);
		if(sockets_.size() < endpoints_.size()) {
			timer_.async_wait([self = shared_from_this(), count = sockets_.size()](const error_code& ec) {
				// Check the count in case a failed attempt started the next one while this call was already queued.
				if(!ec && !self->finished_ && self->sockets_.size() == count) {
					self->start_next();
				}
			});
		}
	}

	void handle_attempt(const error_code& ec, std::size_t index)
	{
		--pending_;
		if(finished_) {
			return;
		}

		if(!ec) {
			std::unique_ptr<tcp::socket> winner = std::move(sockets_[index]);
			finish();
			std::exchange(on_complete_, nullptr)(ec, std::move(winner), endpoints_[index]);
		} else if(sockets_.size() < endpoints_.size()) {
			start_next();
		} else if(pending_ == 0) {
			finish();
			std::exchange(on_complete_, nullptr)(ec, nullptr, endpoints_[index]);
		}
	}

	/** Stops the timer and closes all sockets still owned by the race. */
	void finish()
	{
		finished_ = true;
		timer_.cancel();
		for(auto& socket : sockets_) {
			if(socket) {
				error_code ignored;
				socket->close(ignored);
			}
		}
	}

	void finish_later(const error_code& ec)
	{
		finish();
		boost::asio::post(io_context_, [self = shared_from_this(), ec]() {
			std::exchange(self->on_complete_, nullptr)(ec, nullptr, tcp::endpoint());
		});
	}

	boost::asio::io_context& io_context_;
	boost::asio::steady_timer timer_;

	const std::vector<tcp::endpoint> endpoints_;
	/** One socket per started attempt, with the same index as its endpoint. */
	std::vector<std::unique_ptr<tcp::socket>> sockets_;
	std::size_t pending_ = 0;
	bool finished_ = false;

	handler on_complete_;
};
}
