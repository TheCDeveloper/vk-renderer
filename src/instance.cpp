#include <stl.hpp>
#include <vk.hpp>
#include "instance.hpp"

#include <SDL3/SDL.h>
#include <SDL3/SDL_vulkan.h>


struct GPUInstance::Internal {
    VkInstance instance;
    std::vector<GPUDevice> gpus;
};


GPUInstance::GPUInstance(void *sdlWindow)
    : internal_(new Internal()) {

    SDL_Window *window = static_cast<SDL_Window *>(sdlWindow);

    uint32_t requiredExtCount;
    const char *const *requiredExt = SDL_Vulkan_GetInstanceExtensions(&requiredExtCount);


    VkApplicationInfo appInfo{};
    appInfo.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
    appInfo.pNext = nullptr;
    appInfo.pApplicationName = "vk-renderer";
    appInfo.applicationVersion = VK_MAKE_VERSION(0, 1, 0);
    appInfo.pEngineName = "No Engine";
    appInfo.engineVersion = VK_MAKE_VERSION(0, 1, 0);
    appInfo.apiVersion = VK_API_VERSION_1_0;

    VkInstanceCreateInfo createInfo{};
    createInfo.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
    createInfo.pNext = nullptr;
    createInfo.pApplicationInfo = &appInfo;
    createInfo.enabledExtensionCount = requiredExtCount;
    createInfo.ppEnabledExtensionNames = requiredExt;

    if (vkCreateInstance(&createInfo, nullptr, &internal_->instance) != VK_SUCCESS) {
        throw std::runtime_error("failed to create instance!");
    }
}


GPUInstance::~GPUInstance() {
    vkDestroyInstance(internal_->instance, nullptr);
}


GPUDevice &GPUInstance::selectPhysicalGPU() {
    uint32_t count;
    vkEnumeratePhysicalDevices(internal_->instance, &count, nullptr);
    std::vector<VkPhysicalDevice> gpus(count);
    vkEnumeratePhysicalDevices(internal_->instance, &count, gpus.data());

    if (count == 0) {
        throw std::runtime_error("No GPUs supporting Vulkan found!");
    }

    for (const auto &gpu : gpus) {
        internal_->gpus.emplace_back(gpu);
    }

    return *internal_->gpus.begin();
}


struct GPUDevice::Internal {
    
};


GPUDevice::GPUDevice(VkPhysicalDevice device)
    : internal_(new Internal()) {

}
