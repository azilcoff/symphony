#define SDL_MAIN_USE_CALLBACKS 1
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <SDL3/SDL_main.h>

static SDL_Window* window = NULL;
static SDL_Renderer* renderer = NULL;

static TTF_Font* font_light = NULL;
static TTF_Font* font_regular = NULL;
static TTF_Font* font_bold = NULL;

static SDL_Texture* texture_light = NULL;
static SDL_Texture* texture_regular = NULL;
static SDL_Texture* texture_bold = NULL;

SDL_AppResult SDL_AppInit(void** appstate, int argc, char* argv[])
{
    SDL_SetAppMetadata("Symphony", "alpha-0.1", "com.azilcoff.symphony");

    if (!SDL_Init(SDL_INIT_VIDEO))
    {
        SDL_Log("Couldn't initialize SDL: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    if (!TTF_Init())
    {
        SDL_Log("Couldn't initialize SDL_ttf: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    if (!SDL_CreateWindowAndRenderer("Symphony", 1000, 860, SDL_WINDOW_RESIZABLE, &window, &renderer))
    {
        SDL_Log("Couldn't create window/renderer: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    //Used Iosevka (https://github.com/be5invis/Iosevka) as default font

    font_light = TTF_OpenFont("./data/fonts/Font-Light", 64);
    if (font_light == NULL)
    {
        SDL_Log("Couldn't open font: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }
    font_regular = TTF_OpenFont("./data/fonts/Font-Regular", 64);
    if (font_regular == NULL)
    {
        SDL_Log("Couldn't open font: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }
    font_bold = TTF_OpenFont("./data/fonts/Font-Bold", 64);
    if (font_bold == NULL)
    {
        SDL_Log("Couldn't open font: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    SDL_Surface* surface = NULL;

    const SDL_Color fg = { 255, 255, 255, 255 };

    surface = TTF_RenderText_Blended(font_light, "This is light text", 0, fg);
    if (surface == NULL)
    {
        SDL_Log("Couldn't render text: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    texture_light = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_DestroySurface(surface);
    if (texture_light == NULL)
    {
        SDL_Log("Couldn't create texture from surface: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    surface = TTF_RenderText_Blended(font_regular, "This is regular text", 0, fg);
    if (surface == NULL)
    {
        SDL_Log("Couldn't render text: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    texture_regular = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_DestroySurface(surface);
    if (texture_regular == NULL)
    {
        SDL_Log("Couldn't create texture from surface: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    surface = TTF_RenderText_Blended(font_bold, "This is regular text", 0, fg);
    if (surface == NULL)
    {
        SDL_Log("Couldn't render text: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    texture_bold = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_DestroySurface(surface);
    if (texture_bold == NULL)
    {
        SDL_Log("Couldn't create texture from surface: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    SDL_SetRenderVSync(renderer, 1);
    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppEvent(void* appstate, SDL_Event* event)
{
    if (event->type == SDL_EVENT_QUIT)
    {
        return SDL_APP_SUCCESS;
    }
    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppIterate(void* appstate)
{
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    SDL_FRect dst = { 0.0f, 0.0f, (float)texture_light->w, (float)texture_light->h };
    SDL_RenderTexture(renderer, texture_light, NULL, &dst);

    dst = (SDL_FRect){ 0.0f, (float)texture_light->h, texture_regular->w, texture_regular->h };
    SDL_RenderTexture(renderer, texture_regular, NULL, &dst);

    dst = (SDL_FRect){ 0.0f, (float)texture_light->h + (float)texture_regular->h, texture_bold->w, texture_bold->h };
    SDL_RenderTexture(renderer, texture_bold, NULL, &dst);

    SDL_RenderPresent(renderer);
    return SDL_APP_CONTINUE;
}

void SDL_AppQuit(void *appstate, SDL_AppResult result)
{
    TTF_CloseFont(font_light);
    TTF_CloseFont(font_regular);
    TTF_CloseFont(font_bold);
    TTF_Quit();
}