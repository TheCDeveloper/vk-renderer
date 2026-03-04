#pragma once
#include <memory>


class GPUInstance final {
public:
    GPUInstance(void *sdlWindow);
    ~GPUInstance();


    void selectPhysicalGPU();


private:
    struct Internal;
    std::unique_ptr<Internal> internal_;
};
