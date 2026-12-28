#pragma once
#include <stdbool.h>
#include <stdint.h>

static inline bool vk_intel_hd520(uint32_t vendor_id, uint32_t device_id) {
    return vendor_id == 0x8086 && device_id == 0x1916;
}

static inline bool vk_decal_depth_test(bool enabled, bool no_bias, uint8_t poly,
                                        const float offset[3], const uint8_t ds[8]) {
    return enabled && !no_bias && (poly & 4) && (offset[0] < 0 || offset[1] < 0) &&
           ds[0] && !ds[1] && ds[2] == 3;
}
