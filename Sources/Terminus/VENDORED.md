# Vendored Terminus

- Upstream: <https://github.com/Revealer-team/Terminus>
- Commit: `b13ceb9300d336c7758c9d3368265a59d7bbccf7` (main)
- `sources/kaslr/kaslr_slide.c` includes upstream commit
  `413245efd3ffce3d4d91f711784503b4417673a4` ("Bound KASLR memory pressure
  dynamically"): cap the held memory at 5 GiB and release up to 256 MiB per
  pass when available memory falls under pressure. This matches the upstream
  file at `b13ceb9` byte for byte.
- License: GNU GPL v3 (see `LICENSE.txt`)

The upstream kernel engine is vendored unchanged:

- `sources/kaslr` — freed-stack KASLR disclosure and exact-kernelcache layout parser
- `sources/krw` — ANE/socket carrier, MTE-tagged pointer handling, dynamic target selection
- `third_party/libgrabkernel2`, `third_party/partial`
- `resources/*.hwx` — all sealed carrier models named by `target.m`

Previous Facet-local modifications (`target_profile.*`, lara bridge/vendor files,
the old XPF dynamic-profile handoff, and per-device profile rows) were removed.
Kernel addresses, KASLR, carrier selection, MTE pointer handling and pointer
lifetime rules now come exclusively from upstream Terminus.

## Additive RemoteCall integration

`Sources/RemoteCall/demo_target.{h,m}` and
`Sources/RemoteCall/remotecall/{layout.h,duo_milestone.*,duo_worker_io.*}` are
copied from upstream `demo/app/`. The only local change is an additive
operation-callback API in `duo_milestone.h/.m`
(`krw_duo_perform_operation` and `RCDuoRemote*` helpers) so Facet can run
SpringBoard actions inside the same verified socket-only Duo session without
altering the upstream carrier, KASLR or restore logic.

`sources/krw/krw_host_vm_info.h` carries a local SDK-compatibility change:
the 24B156 `HOST_VM_INFO64` payload is defined as 0x68 words / 0x1a0 bytes
instead of using the build SDK's `vm_statistics64_data_t` /
`HOST_VM_INFO64_COUNT`. Xcode 27's iPhoneOS 27 SDK declares the 0x1a0-byte
layout; Xcode 26.6's iPhoneOS 26.5 SDK still declares the older 0xf8-byte /
0x3e-word rev3 layout, which stopped the IPA build at compile-time asserts and
would have truncated the relay snapshot. `host_statistics64` takes the
destination and word count from the caller and the running kernel fills its own
layout, so the buffer follows the target kernel ABI independently of the build
SDK. `krw_ane_read.m` and `krw_bulk.m` now use this definition; carrier,
layout, KASLR and restore logic are unchanged, and Xcode 27 builds produce the
same 0x1a0-byte buffer as before.

`sources/krw/krw_socket.m` / `krw_internal.h` also carry a local socket
carrier safety change: the fake receive queue is now armed only for the
duration of a public read/write operation and parked (original six queue
words restored, byte count zero) on every exit path. This keeps the socket in
a kernel-safe state between operations so a jetsam kill / socket close cannot
walk app-page pointers. `pageAlias` and `scratchAddress` are retained in the
carrier state for re-arming.

Validation boundary:

- Upstream Terminus `main-latest` Demo reached `READY` and its socket-only
  RemoteCall was validated on the user's `iPhone19,7 / 24A446` in an earlier
  offline-kernelcache run.
- Facet's new build has only been host-built in this environment; it has not
  been installed or run on a physical device.
