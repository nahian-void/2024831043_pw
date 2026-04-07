#include <SDL2/SDL.h>
#include <stdio.h>
#include <math.h>

int main(int argc, char* argv[])
{
    SDL_Window *window = NULL;
    SDL_Renderer *renderer = NULL;

    int width = 800;
    int height = 600;


    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        printf("SDL could not initialize!\n");
        return 1;
    }


    window = SDL_CreateWindow("Circle Drawing",
                              SDL_WINDOWPOS_CENTERED,
                              SDL_WINDOWPOS_CENTERED,
                              width, height,
                              SDL_WINDOW_SHOWN);

    if (window == NULL) {
        printf("Window could not be created!\n");
        return 1;
    }


    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    if (renderer == NULL) {
        printf("Renderer error\n");
        return 1;
    }


    int cx = width / 2;
    int cy = height / 2;

    int radius = 100;

    int running = 1;
    SDL_Event event;

    while (running) {

        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = 0;
            }
        }


        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);


        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);

        for (int angle = 0; angle < 360; angle++) {
            float rad = angle * 3.1416 / 180;

            int x = cx + radius * cos(rad);
            int y = cy + radius * sin(rad);

            SDL_RenderDrawPoint(renderer, x, y);
        }

        SDL_RenderPresent(renderer);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}
