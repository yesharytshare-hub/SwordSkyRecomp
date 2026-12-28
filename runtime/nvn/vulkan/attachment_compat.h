#pragma once

#include <stdint.h>

static inline uint32_t vk_color_output_count(uint32_t out_mask) {
    uint32_t n = 0;
    for (uint32_t i = 0; i < 8; i++)
        if ((out_mask >> (i * 4)) & 0xF) n = i + 1;
    return n;
}
