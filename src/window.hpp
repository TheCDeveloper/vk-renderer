#pragma once
#include <memory>


class Window final {
public:
    Window();
    ~Window() noexcept;


    void initialize();
    void deinitialize();

    void run();


private:
    struct Internal;
    std::unique_ptr<Internal> internal_;
};
