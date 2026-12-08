#!/bin/sh

root_dir=$(cd "$(dirname "$0")/../../.." && pwd)
ios_tag=${IOS_TAG:-v0.0.1}
ios_deployment_target=${IOS_DEPLOYMENT_TARGET:-15.0}

ios_sim_triplet=${IOS_SIM_TRIPLET:-arm64-ios-simulator-wesnoth}
ios_device_triplet=${IOS_DEVICE_TRIPLET:-arm64-ios-wesnoth}
ios_build_simulator_deps=${IOS_BUILD_SIMULATOR_DEPS:-1}
ios_build_device_deps=${IOS_BUILD_DEVICE_DEPS:-1}

manifest_root="$root_dir/projectfiles/Xcode/ios/vcpkg"
ios_deps_base="$root_dir/projectfiles/Xcode/temp/iOSCompileStuff-${ios_tag}"
vcpkg_install_base="$ios_deps_base/vcpkg_installed"
vcpkg_root=${VCPKG_ROOT:-$root_dir/projectfiles/Xcode/temp/vcpkg-ios}
overlay_ports_root="$ios_deps_base/overlay-ports"
gettext_overlay_port="$overlay_ports_root/gettext-libintl"
gettext_port_patch="$manifest_root/patches/gettext-libintl-ios.patch"
glib_overlay_port="$overlay_ports_root/glib"
glib_port_patch="$manifest_root/patches/glib-ios.patch"
glib_port_patch_patch="$manifest_root/patches/glib-fix-ios-frexpl.patch"

sim_prefix="$ios_deps_base/${ios_sim_triplet}"
device_prefix="$ios_deps_base/${ios_device_triplet}"

need_cmd() {
	if ! command -v "$1" >/dev/null 2>&1; then
		echo "Error: missing required command: $1" >&2
		exit 1
	fi
}

prepare_gettext_overlay() {
	echo "==> Preparing gettext-libintl overlay from the current vcpkg port"
	rm -rf "$gettext_overlay_port"
	mkdir -p "$overlay_ports_root"
	rsync -a "$vcpkg_root/ports/gettext-libintl/" "$gettext_overlay_port/"
	git -C "$gettext_overlay_port" apply "$gettext_port_patch"
}

prepare_glib_overlay() {
	echo "==> Preparing glib overlay from the current vcpkg port"
	rm -rf "$glib_overlay_port"
	mkdir -p "$overlay_ports_root"
	rsync -a "$vcpkg_root/ports/glib/" "$glib_overlay_port/"
	git -C "$glib_overlay_port" apply "$glib_port_patch"
	rsync -a "$glib_port_patch_patch" "$glib_overlay_port/"
}

install_triplet() {
	triplet_name=$1
	install_root="$vcpkg_install_base/$triplet_name"
	echo "==> Installing iOS dependencies via vcpkg for $triplet_name"
	"$vcpkg_root/vcpkg" install \
		--x-manifest-root="$manifest_root" \
		--triplet="$triplet_name" \
		--x-install-root="$install_root" \
		--overlay-triplets="$manifest_root/triplets" \
		--overlay-ports="$overlay_ports_root"
}

sync_prefix_from_vcpkg() {
	triplet_name=$1
	prefix_dir=$2
	install_root="$vcpkg_install_base/$triplet_name"

	mkdir -p "$prefix_dir/include" "$prefix_dir/lib"

	# Sync vcpkg-managed headers/libs into the Xcode iOS dependency prefix.
	rsync -a --delete "$install_root/$triplet_name/include/" "$prefix_dir/include/"
	rsync -a --delete "$install_root/$triplet_name/lib/" "$prefix_dir/lib/"
}

build_prefix() {
	triplet_name=$1
	prefix_dir=$2
	sdk_name=$3
	min_flag=$4

	install_triplet "$triplet_name" || exit
	sync_prefix_from_vcpkg "$triplet_name" "$prefix_dir"

	echo "==> iOS dependency prefix ready: $prefix_dir"
}

need_cmd git
need_cmd cmake
need_cmd rsync
need_cmd ar
need_cmd xcrun

mkdir -p "$ios_deps_base"

if [ ! -x "$vcpkg_root/vcpkg" ]; then
	echo "==> Bootstrapping vcpkg at $vcpkg_root"
	rm -rf "$vcpkg_root"
	git clone https://github.com/microsoft/vcpkg "$vcpkg_root"
	"$vcpkg_root/bootstrap-vcpkg.sh" -disableMetrics
fi

if [ ! -f "$gettext_port_patch" ]; then
	echo "Error: gettext overlay patch not found at: $gettext_port_patch" >&2
	exit 1
fi

prepare_gettext_overlay || exit
prepare_glib_overlay || exit

if [ "$ios_build_simulator_deps" = "1" ]; then
	build_prefix "$ios_sim_triplet" "$sim_prefix" "iphonesimulator" "-mios-simulator-version-min=${ios_deployment_target}"
fi

if [ "$ios_build_device_deps" = "1" ]; then
	build_prefix "$ios_device_triplet" "$device_prefix" "iphoneos" "-miphoneos-version-min=${ios_deployment_target}"
fi

if [ "$ios_build_simulator_deps" = "1" ]; then
	echo "==> Linking convenience simulator include/lib symlinks"
	ln -sfn "temp/iOSCompileStuff-${ios_tag}/${ios_sim_triplet}/include" "$root_dir/projectfiles/Xcode/Headers.iphonesimulator"
	ln -sfn "temp/iOSCompileStuff-${ios_tag}/${ios_sim_triplet}/lib" "$root_dir/projectfiles/Xcode/lib.iphonesimulator"
fi

if [ "$ios_build_device_deps" = "1" ]; then
	echo "==> Linking convenience device include/lib symlinks"
	ln -sfn "temp/iOSCompileStuff-${ios_tag}/${ios_device_triplet}/include" "$root_dir/projectfiles/Xcode/Headers.iphoneos"
	ln -sfn "temp/iOSCompileStuff-${ios_tag}/${ios_device_triplet}/lib" "$root_dir/projectfiles/Xcode/lib.iphoneos"
fi

echo "==> Done. Built triplets:"
[ "$ios_build_simulator_deps" = "1" ] && echo "    - $ios_sim_triplet"
[ "$ios_build_device_deps" = "1" ] && echo "    - $ios_device_triplet"
