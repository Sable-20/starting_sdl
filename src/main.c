#include <SDL3/SDL.h>
#include <stdio.h>

#define TILE_SIZE 32
#define MAP_W 10
#define MAP_H 10

typedef struct {
  float x, y;
  float speed;
} Player;

typedef struct {
  SDL_Window *window;
  SDL_Renderer *renderer;
  Player player;
} App;

static int map[MAP_H][MAP_W] = {
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1}, {1, 0, 0, 0, 1, 0, 0, 0, 0, 1},
    {1, 0, 1, 0, 1, 0, 1, 1, 0, 1}, {1, 0, 1, 0, 0, 0, 0, 1, 0, 1},
    {1, 0, 1, 1, 1, 1, 0, 1, 0, 1}, {1, 0, 0, 0, 0, 1, 0, 0, 0, 1},
    {1, 1, 1, 1, 0, 1, 1, 0, 1, 1}, {1, 0, 0, 1, 0, 0, 0, 0, 0, 1},
    {1, 0, 0, 0, 0, 1, 1, 1, 0, 1}, {1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
};

static int is_wall(int x, int y) {
  int tx = x / TILE_SIZE;
  int ty = y / TILE_SIZE;

  if (tx < 0 || ty < 0 || tx >= MAP_W || ty >= MAP_H)
    return 1;

  return map[ty][tx] == 1;
}

static void move_player(App *app, float dx, float dy) {
  float new_x = app->player.x + dx;
  float new_y = app->player.y + dy;

  if (!is_wall((int)new_x, (int)app->player.y))
    app->player.x = new_x;

  if (!is_wall((int)app->player.x, (int)new_y))
    app->player.y = new_y;
}

static void draw(App *app) {
  SDL_SetRenderDrawColor(app->renderer, 0, 0, 0, 255);
  SDL_RenderClear(app->renderer);

  // Draw map
  for (int y = 0; y < MAP_H; y++) {
    for (int x = 0; x < MAP_W; x++) {

      SDL_FRect r = {x * TILE_SIZE, y * TILE_SIZE, TILE_SIZE, TILE_SIZE};

      if (map[y][x] == 1)
        SDL_SetRenderDrawColor(app->renderer, 60, 60, 60, 255);
      else
        SDL_SetRenderDrawColor(app->renderer, 200, 200, 200, 255);

      SDL_RenderFillRect(app->renderer, &r);
    }
  }

  // Draw player
  SDL_FRect p = {app->player.x, app->player.y, TILE_SIZE, TILE_SIZE};

  SDL_SetRenderDrawColor(app->renderer, 255, 50, 50, 255);
  SDL_RenderFillRect(app->renderer, &p);

  SDL_RenderPresent(app->renderer);
}

int main(int argc, char **argv) {
  (void)argc;
  (void)argv;

  if (SDL_Init(SDL_INIT_VIDEO) != 0) {
    printf("SDL_Init failed: %s\n", SDL_GetError());
    return 1;
  }

  SDL_Window *window = SDL_CreateWindow("SDL Maze Game", 640, 640, 0);

  if (!window) {
    printf("Window error: %s\n", SDL_GetError());
    return 1;
  }

  SDL_Renderer *renderer = SDL_CreateRenderer(window, NULL);

  if (!renderer) {
    printf("Renderer error: %s\n", SDL_GetError());
    return 1;
  }

  App app = {.window = window,
             .renderer = renderer,
             .player = {.x = 2 * TILE_SIZE, .y = 2 * TILE_SIZE, .speed = 2.5f}};

  int running = 1;
  SDL_Event e;

  while (running) {

    while (SDL_PollEvent(&e)) {
      if (e.type == SDL_EVENT_QUIT)
        running = 0;
    }

    const bool *keys = SDL_GetKeyboardState(NULL);

    if (keys[SDL_SCANCODE_W])
      move_player(&app, 0, -app.player.speed);
    if (keys[SDL_SCANCODE_S])
      move_player(&app, 0, app.player.speed);
    if (keys[SDL_SCANCODE_A])
      move_player(&app, -app.player.speed, 0);
    if (keys[SDL_SCANCODE_D])
      move_player(&app, app.player.speed, 0);

    draw(&app);
  }

  SDL_DestroyRenderer(renderer);
  SDL_DestroyWindow(window);
  SDL_Quit();

  return 0;
}