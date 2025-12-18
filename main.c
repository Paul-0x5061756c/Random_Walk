// inspired by Daniel Hirsch, who made it with SDL2
// https://www.youtube.com/watch?v=ErA4U9WqNCE



#include <raylib.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 1200
#define WIDTH 900

#define SCALE 15

typedef struct {
  int vx, vy;
} Velocity;

typedef struct {
  int x,y;
  int prev_x, prev_y;
  Color color;
} Agent;

Velocity get_rand_v()
{
  int choice = (rand()/(RAND_MAX/4));

  switch (choice) {
    case 0://up
      return (Velocity){0, -1};
    case 1: //down
      return (Velocity){0, 1};
    case 2: //left
      return (Velocity){-1, 0};
    case 3: //right
      return (Velocity){1, 0};
  }
  fprintf(stderr, "Impossible random val");
  exit(-1);
}

Color get_random_color()
{
  int choice = (rand()/(RAND_MAX/6));

  switch (choice) {
    case 0:
      return RED;
    case 1: 
      return GREEN;
    case 2: 
      return BLUE;
    case 3:
      return ORANGE;
    case 4: 
      return PINK;
    case 5: 
      return VIOLET;
  }
  fprintf(stderr, "Impossible random val");
  exit(-1);
}


int main (int argc, char *argv[]) {

  int num_agents;

  if(argc == 1)
  {
    num_agents = 5;
  }
  else if (argc == 2)
  {
    num_agents = atoi(argv[1]);
  }
  else
{
    printf("Usage: %s [num_agents]\n", argv[0]);
    return 1;
  }

  srand(time(NULL));

  SetTargetFPS(30);


  Agent* agents = (Agent*)malloc(sizeof(Agent) * num_agents);

  if(!agents){
    fprintf(stderr, "Failed to allocate memory for agents \n");
    return 1;
  }

  for(int i = 0; i < num_agents; i++){
    agents[i].x = WIDTH / 2;
    agents[i].y = HEIGHT / 2;
    agents[i].color = get_random_color(); 
    agents[i].prev_x = agents[i].x;
    agents[i].prev_y = agents[i].y;
  };

  InitWindow(WIDTH, HEIGHT,  "Random Walk");


  RenderTexture2D trail = LoadRenderTexture(WIDTH, HEIGHT);

  BeginTextureMode(trail);
  ClearBackground(BLACK);
  EndTextureMode();

  int x = WIDTH / 2;
  int y = HEIGHT / 2;

  int prevX = x;
  int prevY = y;

  Color trailColor = RED;
  Color screenBg = BLACK;


  while (!WindowShouldClose())
  {
    BeginTextureMode(trail);
    for(int i = 0; i < num_agents; i++){
      agents[i].prev_x = agents[i].x;
      agents[i].prev_y = agents[i].y;
      Velocity v = get_rand_v();
      agents[i].x += v.vx * SCALE;
      agents[i].y += v.vy * SCALE;
      DrawLine(agents[i].prev_x, agents[i].prev_y, agents[i].x, agents[i].y, agents[i].color);
    }
    EndTextureMode();

    BeginDrawing();
    ClearBackground(screenBg);
    DrawTextureRec(
      trail.texture,
      (Rectangle){ 0, 0, WIDTH, -HEIGHT },
      (Vector2){ 0, 0 },
      WHITE
    );
    EndDrawing();
  }

  UnloadRenderTexture(trail);
  CloseWindow();

  free(agents);

  return 0;
}
