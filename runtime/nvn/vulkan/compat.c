#include "vk.h"

#undef vkQueueSubmit2
#undef vkGetSemaphoreCounterValue
#undef vkWaitSemaphores
#undef vkGetBufferDeviceAddress
#undef vkCmdBeginRendering
#undef vkCmdEndRendering
#undef vkCmdPipelineBarrier2
#undef vkCmdWriteTimestamp2
#undef vkCmdSetDepthBiasEnable
#undef vkCmdSetDepthTestEnable
#undef vkCmdSetDepthWriteEnable
#undef vkCmdSetStencilTestEnable
#undef vkCmdSetPrimitiveRestartEnable
#undef vkCmdSetDepthCompareOp
#undef vkCmdSetCullMode
#undef vkCmdSetFrontFace
#undef vkCmdSetPrimitiveTopology
#undef vkCmdSetStencilOp

#define LOAD(field, core, alternate, since)                                                     \
    do {                                                                                        \
        const char *name_ = g_vk.api_version >= (since) ? (core) : (alternate);                 \
        g_vk.field = (__typeof__(g_vk.field))vkGetDeviceProcAddr(g_vk.dev, name_);              \
        if (!g_vk.field && g_vk.api_version >= (since))                                         \
            g_vk.field = (__typeof__(g_vk.field))vkGetDeviceProcAddr(g_vk.dev, (alternate));     \
        if (!g_vk.field) FATAL("Vulkan command %s is unavailable (tried %s and %s)\n", core, name_, alternate); \
    } while (0)

void vk_compat_init(void) {
    LOAD(pfn_queue_submit2, "vkQueueSubmit2", "vkQueueSubmit2KHR", VK_API_VERSION_1_3);
    LOAD(pfn_get_semaphore_counter_value, "vkGetSemaphoreCounterValue", "vkGetSemaphoreCounterValueKHR", VK_API_VERSION_1_2);
    LOAD(pfn_wait_semaphores, "vkWaitSemaphores", "vkWaitSemaphoresKHR", VK_API_VERSION_1_2);
    LOAD(pfn_get_buffer_device_address, "vkGetBufferDeviceAddress", "vkGetBufferDeviceAddressKHR", VK_API_VERSION_1_2);
    LOAD(pfn_cmd_begin_rendering, "vkCmdBeginRendering", "vkCmdBeginRenderingKHR", VK_API_VERSION_1_3);
    LOAD(pfn_cmd_end_rendering, "vkCmdEndRendering", "vkCmdEndRenderingKHR", VK_API_VERSION_1_3);
    LOAD(pfn_cmd_pipeline_barrier2, "vkCmdPipelineBarrier2", "vkCmdPipelineBarrier2KHR", VK_API_VERSION_1_3);
    LOAD(pfn_cmd_write_timestamp2, "vkCmdWriteTimestamp2", "vkCmdWriteTimestamp2KHR", VK_API_VERSION_1_3);
    LOAD(pfn_CmdSetDepthBiasEnable, "vkCmdSetDepthBiasEnable", "vkCmdSetDepthBiasEnableEXT", VK_API_VERSION_1_3);
    LOAD(pfn_CmdSetDepthTestEnable, "vkCmdSetDepthTestEnable", "vkCmdSetDepthTestEnableEXT", VK_API_VERSION_1_3);
    LOAD(pfn_CmdSetDepthWriteEnable, "vkCmdSetDepthWriteEnable", "vkCmdSetDepthWriteEnableEXT", VK_API_VERSION_1_3);
    LOAD(pfn_CmdSetStencilTestEnable, "vkCmdSetStencilTestEnable", "vkCmdSetStencilTestEnableEXT", VK_API_VERSION_1_3);
    LOAD(pfn_CmdSetPrimitiveRestartEnable, "vkCmdSetPrimitiveRestartEnable", "vkCmdSetPrimitiveRestartEnableEXT", VK_API_VERSION_1_3);
    LOAD(pfn_CmdSetDepthCompareOp, "vkCmdSetDepthCompareOp", "vkCmdSetDepthCompareOpEXT", VK_API_VERSION_1_3);
    LOAD(pfn_CmdSetCullMode, "vkCmdSetCullMode", "vkCmdSetCullModeEXT", VK_API_VERSION_1_3);
    LOAD(pfn_CmdSetFrontFace, "vkCmdSetFrontFace", "vkCmdSetFrontFaceEXT", VK_API_VERSION_1_3);
    LOAD(pfn_CmdSetPrimitiveTopology, "vkCmdSetPrimitiveTopology", "vkCmdSetPrimitiveTopologyEXT", VK_API_VERSION_1_3);
    LOAD(pfn_CmdSetStencilOp, "vkCmdSetStencilOp", "vkCmdSetStencilOpEXT", VK_API_VERSION_1_3);
}
