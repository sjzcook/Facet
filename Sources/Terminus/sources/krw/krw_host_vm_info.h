// SPDX-License-Identifier: GPL-3.0-only
#ifndef KRW_HOST_VM_INFO_H
#define KRW_HOST_VM_INFO_H

#include <mach/machine.h>
#include <stdint.h>

/*
 * HOST_VM_INFO64 is a target-kernel ABI, not an SDK feature.
 *
 * Terminus targets iOS 27 kernels whose vm_statistics64_data_t is 0x1a0 bytes
 * / 0x68 integer_t words (validated on 24B156). Xcode 26.6 ships the
 * iPhoneOS 26.5 SDK, whose vm_statistics64_data_t is only 0xf8 bytes / 0x3e
 * words (rev3, ending at compressed_tag_storage_bytes). Compiling the
 * 24B156-sized buffer from that SDK header fails the compile-time checks
 * and, more importantly, would truncate the relay snapshot.
 *
 * host_statistics64() receives the destination and word count from the
 * caller and the running kernel fills its own current layout. The payload
 * size here therefore follows the target kernel rather than the SDK used to
 * build the app. Both callers treat the buffer as opaque bytes and compare
 * complete snapshots; no field is read by name.
 */
#define KRW_HOST_VM_INFO64_COUNT 0x68U
#define KRW_HOST_VM_INFO64_SIZE 0x1a0U

typedef struct {
    uint32_t words[KRW_HOST_VM_INFO64_COUNT];
} KRWHostVMInfo64Data;

_Static_assert(sizeof(KRWHostVMInfo64Data) == KRW_HOST_VM_INFO64_SIZE,
               "HOST_VM_INFO64 payload must match the 24B156 kernel (0x1a0)");
_Static_assert(sizeof(integer_t) == sizeof(uint32_t),
               "host_statistics64 counts integer_t words");

#endif /* KRW_HOST_VM_INFO_H */
