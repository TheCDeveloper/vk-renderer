#include <SDL3/SDL_error.h>
#include <stl.hpp>
#include "window.hpp"

#include <SDL3/SDL.h>


struct Window::Internal {
    SDL_Window *window;
};


Window::Window()
    : internal_(new Internal()) {

    if (!SDL_Init(SDL_INIT_VIDEO)) {
        throw std::runtime_error(std::string("SDL: failed to initialize: ") + SDL_GetError());
    }

    internal_->window = SDL_CreateWindow("vk-renderer", 800, 450, SDL_WINDOW_VULKAN);
}


Window::~Window() noexcept {
    SDL_DestroyWindow(internal_->window);
    SDL_Quit();
}


void Window::initialize() {

}


void Window::deinitialize() {

}


void Window::run() {
    bool running = true;
    while (running) {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            switch (event.type) {
                case SDL_EVENT_QUIT:
                    running = false;
                    break;

                default:
                    break;
            }
        }
    }
}
