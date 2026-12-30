vcpkg_repo_url="https://github.com/microsoft/vcpkg"

die() {
	printf 'Error: %s\n' "$*" >&2
	exit 1
}

need_cmd() {
	command -v "$1" >/dev/null 2>&1 || die "$1 is not installed or not on PATH."
}
vcpkg_checkout_has_baseline() {
	# We archive overlay ports directly from ${vcpkg_baseline}, so a reused
	# temp checkout has to contain that commit before we can proceed.
	git -C "${vcpkg_root}" merge-base --is-ancestor "${vcpkg_baseline}" HEAD
}

clone_vcpkg_checkout() {
	# Start at the baseline instead of the latest commit. vcpkg's own scripts and
	# tool version affect whether cached packages can be reused, so otherwise
	# unrelated vcpkg changes would cause everything to be rebuilt.
	git clone --filter=blob:none --no-checkout "${vcpkg_repo_url}" "${vcpkg_root}" || return
	if ! git -C "${vcpkg_root}" reset --quiet --hard "${vcpkg_baseline}"; then
		# Don't leave an empty checkout behind, the next run would try to use it.
		rm -rf "${vcpkg_root}"
		return 1
	fi
}

refresh_vcpkg_checkout() {
	git -C "${vcpkg_root}" fetch --filter=blob:none || return
	git -C "${vcpkg_root}" merge --ff-only @{u}
}

reclone_vcpkg_checkout() {
	rm -rf "${vcpkg_root}" || die "Failed to remove ${vcpkg_root}."
	clone_vcpkg_checkout
}

ensure_vcpkg_checkout() {
	if [[ ! -e "${vcpkg_root}" ]]; then
		clone_vcpkg_checkout || return
	elif ! vcpkg_checkout_has_baseline && ! refresh_vcpkg_checkout; then
		reclone_vcpkg_checkout || return
	fi

	vcpkg_checkout_has_baseline
}

prepare_overlay_port() {
	port_name=$1
	overlay_dir=$2
	port_patch=$3
	extract_root="${overlay_ports_root}/.${port_name}-baseline"
	archive_path="${extract_root}/${port_name}.tar"

	[ -f "${port_patch}" ] || die "Missing ${port_name} overlay patch: ${port_patch}"

	rm -rf "${overlay_dir}" "${extract_root}" || die "Failed to clean ${port_name} overlay directories."
	mkdir -p "${overlay_ports_root}" "${extract_root}" || die "Failed to create ${overlay_ports_root}."

	git -C "${vcpkg_root}" archive --format=tar "${vcpkg_baseline}" "ports/${port_name}" > "${archive_path}" \
		|| die "Failed to archive ${port_name} port from baseline ${vcpkg_baseline}."
	tar -xf "${archive_path}" -C "${extract_root}" || die "Failed to extract ${archive_path}."
	mv "${extract_root}/ports/${port_name}" "${overlay_dir}" || die "Failed to stage ${overlay_dir}."
	rm -rf "${extract_root}"

	patch -d "${overlay_dir}" -p1 < "${port_patch}" || die "Failed to apply ${port_patch}."
}
