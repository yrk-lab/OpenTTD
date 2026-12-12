# Plan 9

The Plan 9 port (9front and 9legacy, amd64; 386 and ARM in progress)
is built by https://github.com/yrk-lab/ottd-p9: OpenTTD is compiled
to LLVM bitcode with a CMake toolchain, translated to Plan 9 C unit by
unit, and built with the system's own compilers and mk.  Its drivers
are on this fork's plan9-* topic branches (video, audio, console,
plumb, paths); plan9-<release> merges them.

.github/workflows/ci-plan9.yml builds each push and pull request on a
plan9-* branch in ottd-p9's toolchain image, as ci-emscripten.yml does
with emscripten's, and plays the gate: two scenarios played for 100000
ticks whose saves must equal the stock Linux build's byte for byte.
goken is the build compiled by Plan 9's compilers and run on Linux;
9front and 9legacy build and run it in a VM of that system.

Locally, the same as the CI job, with Docker:

	docker run --rm --device /dev/kvm --shm-size=2g -e sys=9front \
		-e p9rev=$(git rev-parse HEAD) \
		ghcr.io/yrk-lab/ottd-p9:v0.1-9front /ottd-p9/bin/check.sh

(p9rev must be pushed to the fork; without it the plan9-<release>
branch is built.)  Building without Docker: ottd-p9's BUILDING.md.
