#define SDL_MAIN_HANDLED
#include <SDL.h>
#include <SDL_syswm.h>
#include <bgfx/bgfx.h>
#if __has_include(<bgfx/platform.h>)
#include <bgfx/platform.h>
#endif
#include <cstdio>
#include <string>

static void Log(const std::string& msg) {
    FILE* f = std::fopen("log.txt", "a");
    if (f) {
        std::fprintf(f, "%s\n", msg.c_str());
        std::fclose(f);
    }
}

static void Fail(SDL_Window* w, const std::string& msg) {
    Log("ERROR: " + msg);
    SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Strategy Game", msg.c_str(), w);
}

int main(int, char**) {
    constexpr int kWidth = 1280;
    constexpr int kHeight = 720;

    Log("--- start ---");

    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        Fail(nullptr, std::string("SDL_Init failed: ") + SDL_GetError());
        return 1;
    }

    SDL_Window* window = SDL_CreateWindow(
        "Strategy Game",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        kWidth, kHeight, SDL_WINDOW_SHOWN);
    if (!window) {
        Fail(nullptr, std::string("SDL_CreateWindow failed: ") + SDL_GetError());
        return 1;
    }
    Log("window created");

    SDL_SysWMinfo wmi;
    SDL_VERSION(&wmi.version);
    if (SDL_GetWindowWMInfo(window, &wmi) != SDL_TRUE) {
        Fail(window, std::string("SDL_GetWindowWMInfo failed: ") + SDL_GetError());
        return 1;
    }

    // نجرب طرق الرسم بالترتيب حتى تنجح واحدة
    const bgfx::RendererType::Enum candidates[] = {
        bgfx::RendererType::Direct3D11,
        bgfx::RendererType::Direct3D12,
        bgfx::RendererType::OpenGL,
    };

    bool ok = false;
    for (auto type : candidates) {
        bgfx::Init init;
        init.type = type;
#if defined(_WIN32)
        init.platformData.nwh = wmi.info.win.window;
#endif
        init.resolution.width = kWidth;
        init.resolution.height = kHeight;
        init.resolution.reset = BGFX_RESET_VSYNC;

        Log(std::string("trying renderer: ") + bgfx::getRendererName(type));
        if (bgfx::init(init)) {
            Log(std::string("renderer OK: ") +
                bgfx::getRendererName(bgfx::getRendererType()));
            ok = true;
            break;
        }
        Log(std::string("renderer failed: ") + bgfx::getRendererName(type));
    }

    if (!ok) {
        Fail(window, "bgfx could not start any renderer (D3D11, D3D12, OpenGL). See log.txt");
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    bgfx::setViewClear(0, BGFX_CLEAR_COLOR | BGFX_CLEAR_DEPTH, 0x1e3a5fff);
    bgfx::setViewRect(0, 0, 0, kWidth, kHeight);

    bool running = true;
    while (running) {
        SDL_Event e;
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT) running = false;
        }
        bgfx::touch(0);
        bgfx::frame();
    }

    bgfx::shutdown();
    SDL_DestroyWindow(window);
    SDL_Quit();
    Log("clean exit");
    return 0;
}
