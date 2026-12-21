#include <ymir/gpu/vulkan/vulkan_api.hpp>

#include <ymir/gpu/vulkan/vulkan_debug.hpp>

#include <volk.h>

VULKAN_HPP_DEFAULT_DISPATCH_LOADER_DYNAMIC_STORAGE;

#if VK_HEADER_VERSION >= 301
using VkDynamicLoader = vk::detail::DynamicLoader;
#else
using VkDynamicLoader = vk::DynamicLoader;
#endif

// Initialize vulkan's function-pointers as early as possible
static const bool vulkan_loader = []() -> bool {
    if (volkInitialize() != VK_SUCCESS) {
        return false;
    }

    static VkDynamicLoader DynamicLoader;

    VULKAN_HPP_DEFAULT_DISPATCHER.init(
        DynamicLoader.getProcAddress<PFN_vkGetInstanceProcAddr>("vkGetInstanceProcAddr"));
    return true;
}();

namespace ymir::gpu::vulkan {

vk::UniqueInstance CreateInstance(std::span<const char *const> instanceExtensions,
                                  const VkDispatchLoaderDynamic &dispatcher) {
    vk::UniqueInstance result;
    // Create a minimal instance to enumerate physical devices
    static const vk::ApplicationInfo applicationInfo = {
        .pApplicationName = "ymir",
        .applicationVersion = VK_MAKE_VERSION(1, 0, 0),
        .pEngineName = "ymir",
        .engineVersion = VK_MAKE_VERSION(1, 0, 0),
        .apiVersion = VK_API_VERSION_1_1,
    };

    const vk::InstanceCreateInfo instanceInfo = {
        .pApplicationInfo = &applicationInfo,
        .enabledExtensionCount = static_cast<uint32_t>(instanceExtensions.size()),
        .ppEnabledExtensionNames = instanceExtensions.data(),
    };

    if (auto createResult = vk::createInstanceUnique(instanceInfo, nullptr, dispatcher);
        createResult.result == vk::Result::eSuccess) {
        return std::move(createResult.value);
    };
    return {};
}
} // namespace ymir::gpu::vulkan