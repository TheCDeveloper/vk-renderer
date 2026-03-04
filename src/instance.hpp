#pragma once
#include <memory>


class GPUContext;

class GPUDevice final {
public:
    GPUDevice(VkPhysicalDevice device);
    
    
    GPUContext *createContext();


private:
    struct Internal;
    std::unique_ptr<Internal> internal_;
};


class GPUInstance final {
public:
    GPUInstance(void *sdlWindow);
    ~GPUInstance();


    GPUDevice &selectPhysicalGPU();


private:
    struct Internal;
    std::unique_ptr<Internal> internal_;
};
