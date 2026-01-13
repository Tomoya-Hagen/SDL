#include <SDL3/SDL_error.h>
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_iostream.h>
#include <SDL3/SDL_oldnames.h>
#include <SDL3/SDL_pixels.h>
#include <SDL3/SDL_rect.h>
#include <SDL3/SDL_render.h>
#include <SDL3/SDL_surface.h>
#include <SDL3/SDL_timer.h>
#include <SDL3/SDL_video.h>
#include <iostream>
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <string>

using namespace std;
static SDL_Window *window = nullptr;
static SDL_Renderer *renderer = nullptr;
static TTF_Font *font = nullptr;
static SDL_Texture *texture = nullptr;
static unsigned char ttf[256] = {};


bool startSDL(const char *name, int width, int height)
{
    if(!SDL_Init(SDL_INIT_VIDEO))
    {
        SDL_Log("Couldn't initialize SDL: %s", SDL_GetError());
        return false;
    }

    SDL_CreateWindowAndRenderer(name, width, height, 0, &window, &renderer);

    if (!window) {
        cerr << "Window not created" << endl;
        return false;
    }
    if (!renderer) {
        cerr << "Renderer not created" << endl;
        return false;
    }
    // SDL_SetHint(SDL_HINT_MAIN_CALLBACK_RATE, "5");
    // SDL_GL_SetAttribute(SDL_GL_MULTISAMPLEBUFFERS, 1); // Enable MULTISAMPLE, i.e. FSAA
    // SDL_GL_SetAttribute(SDL_GL_MULTISAMPLESAMPLES, 16); // can be 2, 4, 8 or 16
    return true;
}

void loadFont() {
    SDL_Color color = {255, 255, 255, 255};
    SDL_Surface *text = nullptr;
    if (TTF_Init() == false) {
        cerr << "TTF init. failed!" << endl;
        return;
    }

    // font = TTF_OpenFontIO(SDL_IOFromConstMem("res/Poppins-Italic.ttf", 256), true, 18.0f);
    font = TTF_OpenFont("res/Poppins-Italic.ttf", 260.0f);
    if (!font) {
        cerr << "Opening the font failed: " << SDL_GetError() << endl;
        return;
    }

    text = TTF_RenderText_Blended(font, "Nice to meet you!", 0, color);
    if (!text) {
        cerr << "Text creation failed!" << endl;
        return;
    } else {
        texture = SDL_CreateTextureFromSurface(renderer, text);
        SDL_DestroySurface(text);
    }

    if (!texture) {
        cerr << "Texture creation failed!" << endl;
        return;
    }
}

int main(int argc, char *argv[]) {
    bool run = startSDL("window", 1000, 1000);
    // if (SDL_RWFromFile())
    // cout << SDL_GetCurrentDirectory() << endl;

    SDL_Texture *bitmapTex = nullptr;
    SDL_Surface *bitmapSurface = nullptr;
    void *pixels;
    int pitch = 100;

    bitmapSurface = SDL_LoadBMP("res/star-destroyer.bmp");
    if (!bitmapSurface) {
        cerr << "Failed to load .bmp" << endl;
    }
    bitmapTex = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_ABGR8888, SDL_TEXTUREACCESS_STREAMING, bitmapSurface->w, bitmapSurface->h);
    // bitmapTex = SDL_CreateTextureFromSurface(renderer, bitmapSurface);
    SDL_Rect rect;
    rect.x = 200;
    rect.y = 100;
    rect.w = 10;
    rect.h = 10;
    if (!bitmapTex) {
        cerr << "Failed to load bitmapTex" << endl;
    } else if (!SDL_UpdateTexture(bitmapTex, &rect, bitmapSurface->pixels, bitmapSurface->pitch)) {
        cerr << "Texture update failed!" << SDL_GetError() << endl;
    }

    loadFont();

    SDL_Texture *lock = nullptr;
    lock = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBX8888, SDL_TEXTUREACCESS_STREAMING, 1000, 1000);
    if (!lock) {
        cerr << "Lock texture creation failed!" << endl;
    }

    SDL_Event event;
    while (run) {
        if (SDL_PollEvent(&event)) {
            switch (event.type) {
                case SDL_EVENT_QUIT:
                    run = false;
                    break;
                case SDL_EVENT_KEY_DOWN:
                    switch (event.key.key) // check "SDL_KeyCode"
                        case '\b':
                            run = false;
                            break;
                        case '\r':
                            run = false;
                            break;
            }
        }
        SDL_RenderClear(renderer);
        SDL_FRect dst; // rectangle
        dst.w = 350;
        dst.h = 200;

        if (SDL_LockTexture(bitmapTex, &rect, &pixels, &pitch)) {
            for (int y = 0; y < rect.h; y++) {
                for (int x = 0; x < rect.w; x++) {
                    // Calculate the pixel's position
                    Uint32* pixel = (Uint32*)((Uint8*)pixels + y * pitch + x * sizeof(Uint32));
                    cout << "Pitch: " << to_string(pitch) << endl << "Pixels: " << to_string(*((Uint8*)pixels)) << endl;;
                    *pixel = 0xFFFF0000; // Set pixel to red
                }
            }
            SDL_UnlockTexture(lock);
        } else {
            cerr << "Texture lock failed!" << SDL_GetError() << endl;
        }
        SDL_RenderTexture(renderer, bitmapTex, NULL, NULL);

        SDL_SetRenderDrawColor(renderer, 0, 100, 100, 100);
        // SDL_RenderClear(renderer);
        SDL_RenderTexture(renderer, texture, NULL, &dst);
        SDL_RenderPresent(renderer);
    }

    SDL_DestroyWindow(window);

    if (font) {
        TTF_CloseFont(font);
    }
    TTF_Quit();
    SDL_Quit();
    return 0;
}