/*
	Copyright (C) 2022 - 2025
	Part of the Battle for Wesnoth Project https://www.wesnoth.org/

	This program is free software; you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation; either version 2 of the License, or
	(at your option) any later version.
	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY.

	See the COPYING file for more details.
*/

#include "draw.hpp"

#include "color.hpp"
#include "font/cairo.hpp"
#include "log.hpp"
#include "sdl/rect.hpp"
#include "sdl/texture.hpp"
#include "sdl/utils.hpp" // sdl::runtime_at_least
#include "video.hpp"

#include <boost/math/constants/constants.hpp>
#include <SDL3/SDL_rect.h>
#include <SDL3/SDL_render.h>

static lg::log_domain log_draw("draw");
#define DBG_D LOG_STREAM(debug, log_draw)
#define WRN_D LOG_STREAM(warn, log_draw)

static SDL_Renderer* renderer()
{
	return video::get_renderer();
}

static SDL_FRect rect_to_frect(const SDL_Rect& rect)
{
	SDL_FRect frect;
	frect.h = rect.h;
	frect.w = rect.w;
	frect.x = rect.x;
	frect.y = rect.y;
	return frect;
}

namespace
{
/**
 * GPUs limit the size and position of the viewport (for example
 * GL_MAX_VIEWPORT_DIMS), but SDL calculates its projection from the
 * viewport it was given, so drawing in a viewport beyond those limits comes
 * out squashed and misplaced. Widgets can be much larger than the screen,
 * such as a label with a long scrolled text, so force_viewport() only gives
 * SDL the part of the requested viewport that lies within the render
 * target. Drawing co-ordinates are then translated by the difference, so
 * they remain relative to the requested viewport.
 */
struct viewport_state
{
	/** The render target the viewport was set on. */
	SDL_Texture* target = nullptr;

	/** The viewport given to SDL. */
	rect actual;

	/** The viewport requested by force_viewport(). */
	rect requested;
};

viewport_state current_viewport;

/**
 * The viewport requested by force_viewport(), if it differs from the SDL
 * viewport and is still in effect.
 */
const rect* reduced_viewport()
{
	if(!renderer() || current_viewport.actual == current_viewport.requested) {
		return nullptr;
	}

	// Ignore it if the render target or viewport was changed by other means.
	if(SDL_GetRenderTarget(renderer()) != current_viewport.target) {
		return nullptr;
	}

	rect viewport;
	SDL_GetRenderViewport(renderer(), &viewport);
	if(viewport != current_viewport.actual) {
		return nullptr;
	}

	return &current_viewport.requested;
}

/** The offset from drawing co-ordinates to SDL viewport co-ordinates. */
point viewport_offset()
{
	const rect* requested = reduced_viewport();
	return requested ? requested->origin() - current_viewport.actual.origin() : point{};
}

rect to_sdl(const rect& r)
{
	return r.shifted_by(viewport_offset());
}

SDL_FRect to_sdl(const SDL_FRect& r)
{
	const point offset = viewport_offset();
	return {r.x + offset.x, r.y + offset.y, r.w, r.h};
}
} // namespace

/**************************************/
/* basic drawing and pixel primatives */
/**************************************/

void draw::clear()
{
	DBG_D << "clear";
	SDL_BlendMode b;
	SDL_GetRenderDrawBlendMode(renderer(), &b);
	SDL_SetRenderDrawBlendMode(renderer(), SDL_BLENDMODE_NONE);
	fill(0, 0, 0, 0);
	SDL_SetRenderDrawBlendMode(renderer(), b);
}

void draw::fill(
	const ::rect& area,
	uint8_t r, uint8_t g, uint8_t b, uint8_t a)
{
	DBG_D << "fill " << area << ' ' << color_t{r,g,b,a};
	SDL_SetRenderDrawColor(renderer(), r, g, b, a);
	SDL_FRect frect = rect_to_frect(to_sdl(area));
	SDL_RenderFillRect(renderer(), &frect);
}

void draw::fill(
	const ::rect& area,
	uint8_t r, uint8_t g, uint8_t b)
{
	draw::fill(area, r, g, b, SDL_ALPHA_OPAQUE);
}

void draw::fill(const ::rect& area, const color_t& c)
{
	draw::fill(area, c.r, c.g, c.b, c.a);
}

void draw::fill(uint8_t r, uint8_t g, uint8_t b, uint8_t a)
{
	DBG_D << "fill " << color_t{r,g,b,a};
	SDL_SetRenderDrawColor(renderer(), r, g, b, a);
	SDL_RenderFillRect(renderer(), nullptr);
}

void draw::fill(uint8_t r, uint8_t g, uint8_t b)
{
	draw::fill(r, g, b, SDL_ALPHA_OPAQUE);
}

void draw::fill(const color_t& c)
{
	draw::fill(c.r, c.g, c.b, c.a);
}

void draw::fill(const SDL_FRect& rect, const color_t& c)
{
	DBG_D << "sub-pixel fill";
	SDL_SetRenderDrawColor(renderer(), c.r, c.g, c.b, c.a);
	SDL_FRect frect = to_sdl(rect);
	SDL_RenderFillRect(renderer(), &frect);
}

void draw::fill(const ::rect& area)
{
	DBG_D << "fill " << area;
	SDL_FRect frect = rect_to_frect(to_sdl(area));
	SDL_RenderFillRect(renderer(), &frect);
}

void draw::fill()
{
	DBG_D << "fill";
	SDL_RenderFillRect(renderer(), nullptr);
}

void draw::set_color(uint8_t r, uint8_t g, uint8_t b, uint8_t a)
{
	DBG_D << "set color " << color_t{r,g,b,a};
	SDL_SetRenderDrawColor(renderer(), r, g, b, a);
}

void draw::set_color(uint8_t r, uint8_t g, uint8_t b)
{
	DBG_D << "set color " << color_t{r,g,b};
	SDL_SetRenderDrawColor(renderer(), r, g, b, SDL_ALPHA_OPAQUE);
}

void draw::set_color(const color_t& c)
{
	DBG_D << "set color " << c;
	SDL_SetRenderDrawColor(renderer(), c.r, c.g, c.b, c.a);
}

void draw::set_blend_mode(SDL_BlendMode b)
{
	SDL_SetRenderDrawBlendMode(renderer(), b);
}

/** Some versions of SDL have a bad rectangle drawing implementation. */
static bool sdl_bad_at_rects()
{
	// This could be done once at program start and cached,
	// but it isn't all that heavy.
	if (sdl::runtime_at_least(2,0,15) && !sdl::runtime_at_least(2,0,18)) {
		return true;
	}
	return false;
}

/** For some SDL versions, draw rectangles as lines. */
static void draw_rect_as_lines(const rect& rect)
{
	// w and h indicate the final pixel width/height of the box.
	// This is 1 greater than the difference in corner coordinates.
	if (rect.w <= 0 || rect.h <= 0) {
		return;
	}
	int x2 = rect.x + rect.w - 1;
	int y2 = rect.y + rect.h - 1;
	draw::line(rect.x, rect.y, x2, rect.y);
	draw::line(rect.x, rect.y, rect.x, y2);
	draw::line(x2, rect.y, x2, y2);
	draw::line(rect.x, y2, x2, y2);
}

void draw::rect(const ::rect& rect)
{
	DBG_D << "rect " << rect;
	if (sdl_bad_at_rects()) {
		return draw_rect_as_lines(rect);
	}
	SDL_FRect frect = rect_to_frect(to_sdl(rect));
	SDL_RenderRect(renderer(), &frect);
}

void draw::rect(const ::rect& rect,
	uint8_t r, uint8_t g, uint8_t b, uint8_t a)
{
	DBG_D << "rect " << rect << ' ' << color_t{r,g,b,a};
	SDL_SetRenderDrawColor(renderer(), r, g, b, a);
	if (sdl_bad_at_rects()) {
		return draw_rect_as_lines(rect);
	}
	SDL_FRect frect = rect_to_frect(to_sdl(rect));
	SDL_RenderRect(renderer(), &frect);
}

void draw::rect(const ::rect& rect, uint8_t r, uint8_t g, uint8_t b)
{
	draw::rect(rect, r, g, b, SDL_ALPHA_OPAQUE);
}

void draw::rect(const ::rect& rect, const color_t& c)
{
	draw::rect(rect, c.r, c.g, c.b, c.a);
}

void draw::line(int from_x, int from_y, int to_x, int to_y)
{
	DBG_D << "line from (" << from_x << ',' << from_y
	      << ") to (" << to_x << ',' << to_y << ')';
	const ::point offset = viewport_offset();
	SDL_RenderLine(renderer(), from_x + offset.x, from_y + offset.y, to_x + offset.x, to_y + offset.y);
}

void draw::line(int from_x, int from_y, int to_x, int to_y, const color_t& c)
{
	DBG_D << "line from (" << from_x << ',' << from_y
	      << ") to (" << to_x << ',' << to_y
	      << ") with colour " << c;
	SDL_SetRenderDrawColor(renderer(), c.r, c.g, c.b, c.a);
	const ::point offset = viewport_offset();
	SDL_RenderLine(renderer(), from_x + offset.x, from_y + offset.y, to_x + offset.x, to_y + offset.y);
}

void draw::points(const std::vector<SDL_FPoint>& points)
{
	// We cannot decay vector<point> to SDL_Point* unless the two types are the same size.
	static_assert(sizeof(::point) == sizeof(SDL_Point));

	DBG_D << points.size() << " points";
	const ::point offset = viewport_offset();
	if(offset == ::point{}) {
		SDL_RenderPoints(renderer(), points.data(), points.size());
		return;
	}

	std::vector<SDL_FPoint> translated = points;
	for(SDL_FPoint& p : translated) {
		p.x += offset.x;
		p.y += offset.y;
	}
	SDL_RenderPoints(renderer(), translated.data(), translated.size());
}

void draw::point(int x, int y)
{
	DBG_D << "point (" << x << ',' << y << ')';
	const ::point offset = viewport_offset();
	SDL_RenderPoint(renderer(), x + offset.x, y + offset.y);
}

void draw::circle(int cx, int cy, int r, const color_t& c, uint8_t octants)
{
	draw::set_color(c);
	draw::circle(cx, cy, r, octants);
}

void draw::circle(int cx, int cy, int r, uint8_t octants)
{
	DBG_D << "circle (" << cx << ',' << cy
	      << ") -> " << r << ", oct " << int(octants);

	// Algorithm based on
	// http://de.wikipedia.org/wiki/Rasterung_von_Kreisen#Methode_von_Horn
	// version of 2011.02.07.
	int d = -r;
	int x = r;
	int y = 0;

	std::vector<SDL_FPoint> points;

	if(octants & 0x08) {
		points.push_back({static_cast<float>(cx + y), static_cast<float>(cy + x)});
	}
	if(octants & 0x01) {
		points.push_back({static_cast<float>(cx + y), static_cast<float>(cy - x)});
	}
	if(octants & 0x10) {
		points.push_back({static_cast<float>(cx - y), static_cast<float>(cy + x)});
	}
	if(octants & 0x80) {
		points.push_back({static_cast<float>(cx - y), static_cast<float>(cy - x)});
	}

	d += 2 * y + 1;
	++y;
	if(d > 0) {
		d += -2 * x + 2;
		--x;
	}

	draw::points(points);
}

void draw::disc(int cx, int cy, int r, const color_t& c, uint8_t octants)
{
	draw::set_color(c);
	draw::disc(cx, cy, r, octants);
}

void draw::disc(int cx, int cy, int r, uint8_t octants)
{
	DBG_D << "disc (" << cx << ',' << cy
	      << ") -> " << r << ", oct " << int(octants);

	int d = -r;
	int x = r;
	int y = 0;

	while(!(y > x)) {
		// I use the formula of Bresenham's line algorithm
		// to determine the boundaries of a segment.
		// The slope of the line is always 1 or -1 in this case.
		if(octants & 0x04)
			// x2 - 1 = y2 - (cy + 1) + cx
			draw::line(cx + x, cy + y + 1, cx + y + 1, cy + y + 1);
		if(octants & 0x02)
			// x2 - 1 = cy - y2 + cx
			draw::line(cx + x, cy - y, cx + y + 1, cy - y);
		if(octants & 0x20)
			// x2 + 1 = (cy + 1) - y2 + (cx - 1)
			draw::line(cx - x - 1, cy + y + 1, cx - y - 2, cy + y + 1);
		if(octants & 0x40)
			// x2 + 1 = y2 - cy + (cx - 1)
			draw::line(cx - x - 1, cy - y, cx - y - 2, cy - y);

		if(octants & 0x08)
			// y2 = x2 - cx + (cy + 1)
			draw::line(cx + y, cy + x + 1, cx + y, cy + y + 1);
		if(octants & 0x01)
			// y2 = cx - x2 + cy
			draw::line(cx + y, cy - x, cx + y, cy - y);
		if(octants & 0x10)
			// y2 = (cx - 1) - x2 + (cy + 1)
			draw::line(cx - y - 1, cy + x + 1, cx - y - 1, cy + y + 1);
		if(octants & 0x80)
			// y2 = x2 - (cx - 1) + cy
			draw::line(cx - y - 1, cy - x, cx - y - 1, cy - y);

		d += 2 * y + 1;
		++y;
		if(d > 0) {
			d += -2 * x + 2;
			--x;
		}
	}
}

/********************/
/* Cairo primitives */
/********************/

void draw::cairo_circle(int cx, int cy, int r, const color_t& c, int thickness)
{
	if (r <= 0) {
		return;
	}

	int draw_size = 2 * r;
	int pixel_scale = video::get_pixel_scale();
	int render_size = draw_size * pixel_scale;

	surface sdl_surf(render_size, render_size);
	auto cairo_surface = cairo::create_surface(
		reinterpret_cast<uint8_t*>(sdl_surf->pixels), ::point(sdl_surf->w, sdl_surf->h));

	auto cairo_context = cairo::create_context(cairo_surface);
	cairo_t* ctx = cairo_context.get();
	cairo_scale(ctx, pixel_scale, pixel_scale);

	cairo_set_antialias(ctx, CAIRO_ANTIALIAS_BEST);
	cairo_set_source_rgba(ctx, 0.0, 0.0, 0.0, 0.0);
	cairo_paint(ctx);

	cairo_set_line_width(ctx, thickness);
	cairo_set_source_rgba(ctx,
		c.r / 255.0,
		c.g / 255.0,
		c.b / 255.0,
		c.a / 255.0
	);

	// Reduce the arc radius by half the stroke width so the border stays within the circle
	double half_thickness = 1.0 * thickness / 2;
	cairo_arc(ctx, r, r, r - half_thickness, 0, 2 * boost::math::constants::pi<double>());
	cairo_stroke(ctx);

	draw::blit(texture(sdl_surf), ::rect(cx - r, cy - r, draw_size, draw_size));
}

void draw::cairo_disc(int cx, int cy, int r, const color_t& c)
{
	if (r <= 0) {
		return;
	}

	int draw_size = 2 * r;
	int pixel_scale = video::get_pixel_scale();
	int render_size = draw_size * pixel_scale;

	surface sdl_surf(render_size, render_size);
	auto cairo_surface = cairo::create_surface(
		reinterpret_cast<uint8_t*>(sdl_surf->pixels), ::point(sdl_surf->w, sdl_surf->h));

	auto cairo_context = cairo::create_context(cairo_surface);
	cairo_t* ctx = cairo_context.get();
	cairo_scale(ctx, pixel_scale, pixel_scale);

	cairo_set_antialias(ctx, CAIRO_ANTIALIAS_BEST);
	cairo_set_source_rgba(ctx,
		c.r / 255.0,
		c.g / 255.0,
		c.b / 255.0,
		c.a / 255.0
	);
	cairo_arc(ctx, r, r, r, 0, 2 * boost::math::constants::pi<double>());
	cairo_fill(ctx);

	draw::blit(texture(sdl_surf), ::rect(cx - r, cy - r, draw_size, draw_size));
}

/*******************/
/* texture drawing */
/*******************/


void draw::blit(const texture& tex, const ::rect& dst)
{
	if (dst == sdl::empty_rect) {
		return draw::blit(tex);
	}

	if (!tex) { DBG_D << "null blit"; return; }
	DBG_D << "blit " << dst;

	const SDL_Rect* rect = tex.src();
	SDL_FRect fdst = rect_to_frect(to_sdl(dst));
	if(rect) {
		SDL_FRect frect = rect_to_frect(*rect);
		SDL_RenderTexture(renderer(), tex, &frect, &fdst);
	} else {
		SDL_RenderTexture(renderer(), tex, nullptr, &fdst);
	}
}

void draw::blit(const texture& tex)
{
	if (!tex) { DBG_D << "null blit"; return; }

	if(const ::rect* requested = reduced_viewport()) {
		return draw::blit(tex, ::rect{::point{}, requested->size()});
	}
	DBG_D << "blit";

	const SDL_Rect* rect = tex.src();
	if(rect) {
		SDL_FRect frect = rect_to_frect(*rect);
		SDL_RenderTexture(renderer(), tex, &frect, nullptr);
	} else {
		SDL_RenderTexture(renderer(), tex, nullptr, nullptr);
	}
}


static SDL_FlipMode get_flip(bool flip_h, bool flip_v)
{
	// This should be easier than it is.
	return static_cast<SDL_FlipMode>(
		static_cast<int>(flip_h ? SDL_FLIP_HORIZONTAL : SDL_FLIP_NONE)
		| static_cast<int>(flip_v ? SDL_FLIP_VERTICAL : SDL_FLIP_NONE)
	);
}

void draw::flipped(
	const texture& tex,
	const ::rect& dst,
	bool flip_h,
	bool flip_v)
{
	if (dst == sdl::empty_rect) {
		return draw::flipped(tex, flip_h, flip_v);
	}

	if (!tex) { DBG_D << "null flipped"; return; }
	DBG_D << "flipped (" << flip_h << '|' << flip_v
	      << ") to " << dst;

	SDL_FlipMode flip = get_flip(flip_h, flip_v);
	const SDL_Rect* rect = tex.src();
	SDL_FRect fdst = rect_to_frect(to_sdl(dst));
	if(rect) {
		SDL_FRect frect = rect_to_frect(*rect);
		SDL_RenderTextureRotated(renderer(), tex, &frect, &fdst, 0.0, nullptr, flip);
	} else {
		SDL_RenderTextureRotated(renderer(), tex, nullptr, &fdst, 0.0, nullptr, flip);
	}
}

void draw::flipped(const texture& tex, bool flip_h, bool flip_v)
{
	if (!tex) { DBG_D << "null flipped"; return; }

	if(const ::rect* requested = reduced_viewport()) {
		return draw::flipped(tex, ::rect{::point{}, requested->size()}, flip_h, flip_v);
	}
	DBG_D << "flipped (" << flip_h << '|' << flip_v << ')';

	SDL_FlipMode flip = get_flip(flip_h, flip_v);
	const SDL_Rect* rect = tex.src();
	if(rect) {
		SDL_FRect frect = rect_to_frect(*rect);
		SDL_RenderTextureRotated(renderer(), tex, &frect, nullptr, 0.0, nullptr, flip);
	} else {
		SDL_RenderTextureRotated(renderer(), tex, nullptr, nullptr, 0.0, nullptr, flip);
	}
}


// TODO: highdpi - maybe expose this mirrored mode to WML somehow
void draw::tiled(const texture& tex, const ::rect& dst, bool centered,
	bool mirrored)
{
	if (!tex) { DBG_D << "null tiled"; return; }
	DBG_D << "tiled (" << centered << '|' << mirrored
	      << ") " << dst;

	// Reduce clip to dst.
	auto clipper = draw::reduce_clip(dst);

	const int xoff = centered ? (dst.w - tex.w()) / 2 : 0;
	const int yoff = centered ? (dst.h - tex.h()) / 2 : 0;

	// Just blit the image however many times is necessary.
	bool vf = false;
	::rect t{dst.x - xoff, dst.y - yoff, tex.w(), tex.h()};
	for (; t.y < dst.y + dst.h; t.y += t.h, vf = !vf) {
		bool hf = false;
		for (t.x = dst.x - xoff; t.x < dst.x + dst.w; t.x += t.w, hf = !hf) {
			if (mirrored) {
				draw::flipped(tex, t, hf, vf);
			} else {
				draw::blit(tex, t);
			}
		}
	}
}

void draw::tiled_highres(const texture& tex, const ::rect& dst,
	bool centered, bool mirrored)
{
	if (!tex) { DBG_D << "null tiled_highres"; return; }
	DBG_D << "tiled_highres (" << centered << '|' << mirrored
	      << ") " << dst;

	const int pixel_scale = video::get_pixel_scale();

	// Reduce clip to dst.
	auto clipper = draw::reduce_clip(dst);

	const ::point size = tex.get_raw_size();
	const float w = float(size.x) / float(pixel_scale);
	const float h = float(size.y) / float(pixel_scale);
	const float xoff = centered ? (dst.w - w) / 2 : 0.0f;
	const float yoff = centered ? (dst.h - h) / 2 : 0.0f;

	// Just blit the image however many times is necessary.
	bool vf = false;
	SDL_FRect t{dst.x - xoff, dst.y - yoff, w, h};
	for (; t.y < dst.y + dst.h; t.y += t.h, vf = !vf) {
		bool hf = false;
		for (t.x = dst.x - xoff; t.x < dst.x + dst.w; t.x += t.w, hf = !hf) {
			const SDL_FRect sdl_t = to_sdl(t);
			if (mirrored) {
				SDL_FlipMode flip = get_flip(hf, vf);
				SDL_RenderTextureRotated(renderer(), tex, nullptr, &sdl_t, 0.0, nullptr, flip);
			} else {
				SDL_RenderTexture(renderer(), tex, nullptr, &sdl_t);
			}
		}
	}
}

void draw::smooth_shaded(const texture& tex,
	const std::array<SDL_Vertex, 4>& verts)
{
	DBG_D << "smooth shade, verts:";
	for (const SDL_Vertex& v : verts) {
		DBG_D << "  {(" << v.position.x << ',' << v.position.y << ") "
			<< v.color.r << "," << v.color.g << "," << v.color.b << "," << v.color.a
			<< " (" << v.tex_coord.x << ',' << v.tex_coord.y
			<< ")}";
	}
	std::array<SDL_Vertex, 4> translated = verts;
	const ::point offset = viewport_offset();
	for(SDL_Vertex& v : translated) {
		v.position.x += offset.x;
		v.position.y += offset.y;
	}

	int indices[6] = {0, 1, 2, 2, 1, 3};
	SDL_RenderGeometry(renderer(), tex, &translated[0], 4, indices, 6);
}

/***************************/
/* RAII state manipulation */
/***************************/


draw::clip_setter::clip_setter(const ::rect& clip)
	: c_(draw::get_clip()), clip_enabled_(draw::clip_enabled())
{
	draw::force_clip(clip);
}

draw::clip_setter::~clip_setter()
{
	if (clip_enabled_) {
		draw::force_clip(c_);
	} else {
		draw::disable_clip();
	}
}

draw::clip_setter draw::override_clip(const ::rect& clip)
{
	return draw::clip_setter(clip);
}

draw::clip_setter draw::reduce_clip(const ::rect& clip)
{
	if (!draw::clip_enabled()) {
		return draw::clip_setter(clip);
	}
	return draw::clip_setter(draw::get_clip().intersect(clip));
}

void draw::force_clip(const ::rect& clip)
{
	// TODO: highdpi - fix whatever reason there is for this guard (CI fail)
	if (!renderer()) {
		WRN_D << "trying to force clip will null renderer";
		return;
	}
	DBG_D << "forcing clip to " << clip;

	::rect sdl_clip = to_sdl(clip);

	// Workaround for https://github.com/libsdl-org/SDL/issues/16827
	if (sdl_clip.w < 0 || sdl_clip.h < 0) {
		WRN_D << "clamping negative clip rect dimensions: logical=" << clip << " sdl=" << sdl_clip;
		sdl_clip = {0, 0, 0, 0};
	} else if (sdl_clip.x < 0 || sdl_clip.y < 0) {
		// Intersect with origin (0,0) in viewport space so negative coordinates
		// never reach SDL_GetRectIntersection if the rect is completely off-screen.
		if (sdl_clip.x < 0) {
			sdl_clip.w = std::max(0, sdl_clip.w + sdl_clip.x);
			sdl_clip.x = 0;
		}
		if (sdl_clip.y < 0) {
			sdl_clip.h = std::max(0, sdl_clip.h + sdl_clip.y);
			sdl_clip.y = 0;
		}
	}
	SDL_SetRenderClipRect(renderer(), &sdl_clip);
}

rect draw::get_clip()
{
	// TODO: highdpi - fix whatever reason there is for this guard (CI fail)
	if (!renderer()) {
		return {};
	}

	if (!SDL_RenderClipEnabled(renderer())) {
		return draw::get_viewport();
	}

	::rect clip;
	SDL_GetRenderClipRect(renderer(), &clip);
	clip.shift(-viewport_offset());
	return clip;
}

bool draw::clip_enabled()
{
	if (!renderer()) {
		return false;
	}
	return SDL_RenderClipEnabled(renderer());
}

void draw::disable_clip()
{
	if (!renderer()) {
		return;
	}
	SDL_SetRenderClipRect(renderer(), nullptr);
	DBG_D << "clip disabled";
}

bool draw::null_clip()
{
	if (!renderer()) {
		return true;
	}
	if (!SDL_RenderClipEnabled(renderer())) {
		return false;
	}
	::rect clip;
	SDL_GetRenderClipRect(renderer(), &clip);
	return clip.w <= 0 || clip.h <= 0;
}


draw::viewport_setter::viewport_setter(const ::rect& view)
	: v_(), c_(), clip_enabled_(draw::clip_enabled())
{
	// Get the clip first, as it's interpreted relative to the current viewport.
	v_ = draw::get_viewport();
	if (clip_enabled_) {
		c_ = draw::get_clip();
	}
	draw::force_viewport(view);
	if (clip_enabled_) {
		// adjust clip for difference in viewport position
		::rect c_view = {
			c_.x + v_.x - view.x,
			c_.y + v_.y - view.y,
			c_.w, c_.h
		};
		draw::force_clip(c_view);
	}
}

draw::viewport_setter::~viewport_setter()
{
	draw::force_viewport(v_);
	if (clip_enabled_) {
		draw::force_clip(c_);
	} else {
		draw::disable_clip();
	}
}

draw::viewport_setter draw::set_viewport(const ::rect& viewport)
{
	return draw::viewport_setter(viewport);
}

void draw::force_viewport(const ::rect& viewport)
{
	if (!renderer()) {
		WRN_D << "trying to force viewport will null renderer";
		return;
	}
	DBG_D << "forcing viewport to " << viewport;

	// Only give SDL the part within the render target, see viewport_state.
	::rect actual = viewport;
	const ::rect bounds = video::draw_area();
	if(!bounds.empty()) {
		actual.clip(bounds);
		if(actual.empty()) {
			// Nothing can be seen, but SDL still needs a valid viewport.
			actual = {bounds.origin(), {1, 1}};
		}
	}

	SDL_SetRenderViewport(renderer(), &actual);

	// Store what SDL reports, so reduced_viewport() can compare it exactly.
	SDL_GetRenderViewport(renderer(), &actual);
	current_viewport = {SDL_GetRenderTarget(renderer()), actual, viewport};
}

rect draw::get_viewport()
{
	if (!renderer()) {
		WRN_D << "no renderer available to get viewport";
		return {};
	}

	if(const ::rect* requested = reduced_viewport()) {
		return *requested;
	}

	::rect viewport;
	SDL_GetRenderViewport(renderer(), &viewport);

	if (viewport == sdl::empty_rect) {
		return video::draw_area();
	}
	return viewport;
}

draw::render_target_setter::render_target_setter(const texture& t)
	: target_()
	, viewport_()
	, requested_viewport_()
	, clip_()
{
	// Validate we can render to this texture.
	assert(!t || t.get_access() == SDL_TEXTUREACCESS_TARGET);

	if (!renderer()) {
		WRN_D << "can't set render target with null renderer";
		return;
	}

	target_ = video::get_render_target();
	SDL_GetRenderViewport(renderer(), &viewport_);
	SDL_GetRenderClipRect(renderer(), &clip_);

	const ::rect* requested = reduced_viewport();
	requested_viewport_ = requested ? *requested : viewport_;

	if (t) {
		video::force_render_target(t);
	} else {
		video::reset_render_target();
	}
}

draw::render_target_setter::~render_target_setter()
{
	if (!renderer()) {
		WRN_D << "can't reset render target with null renderer";
		return;
	}
	video::force_render_target(target_);
	SDL_SetRenderViewport(renderer(), &viewport_);

	::rect actual;
	SDL_GetRenderViewport(renderer(), &actual);
	current_viewport = {SDL_GetRenderTarget(renderer()), actual, requested_viewport_};

	if (clip_ == sdl::empty_rect) {
		SDL_SetRenderClipRect(renderer(), nullptr);
		return;
	}

	// Workaround for https://github.com/libsdl-org/SDL/issues/16827
	::rect safe_clip = clip_;
	if (safe_clip.w < 0 || safe_clip.h < 0) {
		safe_clip = {0, 0, 0, 0};
	} else {
		if (safe_clip.x < 0) {
			safe_clip.w = std::max(0, safe_clip.w + safe_clip.x);
			safe_clip.x = 0;
		}
		if (safe_clip.y < 0) {
			safe_clip.h = std::max(0, safe_clip.h + safe_clip.y);
			safe_clip.y = 0;
		}
	}
	SDL_SetRenderClipRect(renderer(), &safe_clip);
}

draw::render_target_setter draw::set_render_target(const texture& t)
{
	if (t) {
		DBG_D << "setting render target to "
		      << t.w() << 'x' << t.h() << " texture";
	} else {
		DBG_D << "setting render target to main render buffer";
	}
	return draw::render_target_setter(t);
}
