#include <assert.h>
#include <stdio.h>

#include "../runtime/nvn/vulkan/depth_compat.h"

int main(void) {
    assert(vk_intel_hd520(0x8086, 0x1916));
    assert(!vk_intel_hd520(0x8086, 0x1912));
    assert(!vk_intel_hd520(0x1002, 0x1916));
    uint8_t ds[8] = {1, 0, 3};
    float offset[3] = {-1.0f, 0.0f, 0.0f};
    assert(vk_decal_depth_test(true, false, 4, offset, ds));
    assert(!vk_decal_depth_test(false, false, 4, offset, ds));
    assert(!vk_decal_depth_test(true, true, 4, offset, ds));
    assert(!vk_decal_depth_test(true, false, 0, offset, ds));
    offset[0] = 1.0f;
    assert(!vk_decal_depth_test(true, false, 4, offset, ds));
    offset[0] = -1.0f;
    ds[1] = 1;
    assert(!vk_decal_depth_test(true, false, 4, offset, ds));
    ds[1] = 0;
    ds[2] = 4;
    assert(!vk_decal_depth_test(true, false, 4, offset, ds));
    ds[2] = 3;
    ds[0] = 0;
    assert(!vk_decal_depth_test(true, false, 4, offset, ds));
    puts("vulkan depth tests passed");
    return 0;
}
