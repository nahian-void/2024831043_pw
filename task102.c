#define SDL_MAIN_HANDLED
#include <SDL2/SDL.h>
#include <stdio.h>
#include <math.h>

int main(int argc, char *argv[])
{
    SDL_Window *window = NULL;
    SDL_Renderer *renderer = NULL;

    int width = 800;
    int height = 600;

    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        printf("SDL init error\n");
        return 1;
    }

    window = SDL_CreateWindow("Expanding Circle",
                              SDL_WINDOWPOS_CENTERED,
                              SDL_WINDOWPOS_CENTERED,
                              width, height,
                              SDL_WINDOW_SHOWN);

    if (!window) {
        printf("window error\n");
        return 1;
    }

    renderer = SDL_CreateRenderer(window, -1, 0);

    if (!renderer) {
        printf("renderer error\n");
        return 1;
    }

    int cx = width / 2;
    int cy = height / 2;

    int radius = 20;
    int initialRadius = 20;

    int running = 1;
    SDL_Event e;

    while (running)
    {
        while (SDL_PollEvent(&e))
        {
            if (e.type == SDL_QUIT)
                running = 0;
        }


        radius = radius + 1;


        if (cx + radius >= width || cx - radius <= 0 ||
            cy + radius >= height || cy - radius <= 0)
        {
            radius = initialRadius;
        }


        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);


        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);

        for (int i = 0; i < 360; i++)
        {
            float angle = i * 3.1416 / 180;

            int x = cx + radius * cos(angle);
            int y = cy + radius * sin(angle);

            SDL_RenderDrawPoint(renderer, x, y);
        }

        SDL_RenderPresent(renderer);

        SDL_Delay(10);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}
