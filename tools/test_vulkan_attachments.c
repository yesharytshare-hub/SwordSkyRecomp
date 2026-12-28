#include <assert.h>
#include <stdio.h>

#include "../runtime/nvn/vulkan/attachment_compat.h"

int main(void) {
    assert(vk_color_output_count(0) == 0);
    assert(vk_color_output_count(0x1) == 1);
    assert(vk_color_output_count(0x10) == 2);
    assert(vk_color_output_count(0x100) == 3);
    assert(vk_color_output_count(0x1000000) == 7);
    assert(vk_color_output_count(0x10000000) == 8);
    assert(vk_color_output_count(0x101) == 3);
    assert(vk_color_output_count(0xF0F0F0F0) == 8);
    puts("vulkan attachment tests passed");
    return 0;
}
