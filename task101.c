
#define SDL_MAIN_HANDLED
#include <SDL2/SDL.h>
#include <stdio.h>
#include <math.h>

int main(int argc, char *argv[])
{
    SDL_Window *window;
    SDL_Renderer *renderer;

    int width = 800;
    int height = 600;

    if (SDL_Init(SDL_INIT_VIDEO) != 0)
    {
        printf("SDL init error\n");
        return 1;
    }

    window = SDL_CreateWindow("Circle Collision",
                              SDL_WINDOWPOS_CENTERED,
                              SDL_WINDOWPOS_CENTERED,
                              width, height,
                              SDL_WINDOW_SHOWN);

    renderer = SDL_CreateRenderer(window, -1, 0);

    // Circle 1 (auto moving)
    int x1 = 0;
    int y1 = 300;
    int r1 = 30;

    // Circle 2 (controlled)
    int x2 = width / 2;
    int y2 = 0;
    int r2 = 40;

    int running = 1;
    SDL_Event e;

    int collision = 0;

    while (running)
    {
        while (SDL_PollEvent(&e))
        {
            if (e.type == SDL_QUIT)
                running = 0;

            // keyboard control for second circle
            if (e.type == SDL_KEYDOWN)
            {
                switch (e.key.keysym.sym)
                {
                case SDLK_UP:
                    y2 -= 10;
                    break;
                case SDLK_DOWN:
                    y2 += 10;
                    break;
                case SDLK_LEFT:
                    x2 -= 10;
                    break;
                case SDLK_RIGHT:
                    x2 += 10;
                    break;
                }
            }
        }

        // move first circle
        x1 += 2;
        if (x1 > width)
            x1 = 0;

        // collision detection
        int dx = x1 - x2;
        int dy = y1 - y2;
        int dist = sqrt(dx * dx + dy * dy);

        if (dist < r1 + r2)
            collision = 1;
        else
            collision = 0;

        // background color change on collision
        if (collision)
            SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255); // red
        else
            SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);   // black

        SDL_RenderClear(renderer);

        // draw circle 1
        SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
        for (int i = 0; i < 360; i++)
        {
            float a = i * 3.1416 / 180;
            int x = x1 + r1 * cos(a);
            int y = y1 + r1 * sin(a);
            SDL_RenderDrawPoint(renderer, x, y);
        }

        // draw circle 2
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        for (int i = 0; i < 360; i++)
        {
            float a = i * 3.1416 / 180;
            int x = x2 + r2 * cos(a);
            int y = y2 + r2 * sin(a);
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
