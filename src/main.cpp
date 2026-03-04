#include <stl.hpp>
#include "window.hpp"


int main() {
    Window win;

    try {
        win.initialize();
    } catch (const std::exception &e) {
        std::cerr << "Failed to initialize Vulkan: \n" << e.what();
        return -1;
    }

    win.run();
    win.deinitialize();
    return 0;
}
