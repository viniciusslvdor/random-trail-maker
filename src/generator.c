#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define SDL_MAIN_HANDLED
#include <SDL2/SDL.h>

#define WIDTH 1200
#define HEIGHT 1200
#define DIRECTION_CHANGE_CHANCE 30

typedef enum AgentState { MOVING, STOPPED } AgentState;
typedef enum Direction { DIR_UP, DIR_DOWN, DIR_LEFT, DIR_RIGHT } Direction;

typedef struct {
    int x;
    int y;
} AgentPoint;

typedef struct {
    AgentPoint position;
    Direction direction;
    int velocity;
    SDL_Color color;
    AgentState state;
} Agent;

void verify_agent_position(Agent *agent) {
    if ((agent->position.x < 0) || (agent->position.x >= WIDTH)) {
        agent->state = STOPPED;
    }
    if ((agent->position.y < 0) || (agent->position.y >= HEIGHT)) {
        agent->state = STOPPED;
    }
}

void update_agent_position(Agent *agent) {
    int random_value = rand() % 100;

    if (random_value < DIRECTION_CHANGE_CHANCE) {
        agent->direction = rand() % 4;
    }

    switch (agent->direction) {
        case DIR_UP:
            agent->position.y -= (1 + agent->velocity);
            break;
        case DIR_DOWN:
            agent->position.y += (1 + agent->velocity);
            break;
        case DIR_LEFT:
            agent->position.x -= (1 + agent->velocity);
            break;
        case DIR_RIGHT:
            agent->position.x += (1 + agent->velocity);
            break;
    }
    verify_agent_position(agent);
}

SDL_Color generate_random_color() {
    int rgb[3];
    rgb[0] = rand() % 256;
    rgb[1] = rand() % 256;
    rgb[2] = rand() % 256;

    int max, min;

    if (rgb[0] > rgb[1]) {
        max = (rgb[0] > rgb[2]) ? 0 : 2;
        min = (rgb[1] < rgb[2]) ? 1 : 2;
    } else {
        max = (rgb[1] > rgb[2]) ? 1 : 2;
        int notmax = 1 + max % 2;
        min = (rgb[0] < rgb[notmax]) ? 0 : notmax;
    }
    rgb[max] = 255;
    rgb[min] = 0;

    SDL_Color color;
    color.r = rgb[0];
    color.g = rgb[1];
    color.b = rgb[2];
    color.a = 255;
    return color;
}

Agent create_agent(int velocity) {
    Agent agent;
    agent.position = (AgentPoint){WIDTH / 2, HEIGHT / 2};
    agent.direction = rand() % 4;
    agent.velocity = velocity;
    agent.color = generate_random_color();
    agent.state = MOVING;

    return agent;
}

void draw_agent_step(SDL_Renderer *renderer, const Agent *agent, int prev_x, int prev_y) {
    SDL_SetRenderDrawColor(renderer, agent->color.r, agent->color.g, agent->color.b, agent->color.a);
    SDL_RenderDrawLine(renderer, prev_x, prev_y, agent->position.x, agent->position.y);
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        fprintf(stderr, "Usage: %s <num_agents> <velocity>\n", argv[0]);
        return 1;
    }

    int num_agents = atoi(argv[1]);
    int velocity = atoi(argv[2]);

    if (num_agents < 1) {
        fprintf(stderr, "num_agents must be at least 1\n");
        return 1;
    }

    srand(time(NULL));

    printf("Number of Agents: %d\n", num_agents);
    printf("Velocity: %d\n", velocity);

    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        fprintf(stderr, "SDL_Init failed: %s\n", SDL_GetError());
        return 1;
    }

    SDL_Window *window = SDL_CreateWindow("Trail Maker", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WIDTH, HEIGHT, SDL_WINDOW_SHOWN);
    if (window == NULL) {
        fprintf(stderr, "SDL_CreateWindow failed: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (renderer == NULL) {
        fprintf(stderr, "SDL_CreateRenderer failed: %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    Agent agents[num_agents];
    for (int i = 0; i < num_agents; i++) {
        agents[i] = create_agent(velocity);
    }

    int game_is_running = 1;

    while (game_is_running) {
        SDL_Event event;

        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                game_is_running = 0;
            }
        }

        for (int i = 0; i < num_agents; i++) {
            Agent *agent = &agents[i];
            int prev_x = agent->position.x;
            int prev_y = agent->position.y;

            update_agent_position(agent);

            if (agent->state == STOPPED) {
                printf("Agent %d has gone out of bounds. Exiting...\n", i);
                game_is_running = 0;
                break;
            }

            draw_agent_step(renderer, agent, prev_x, prev_y);
        }

        SDL_RenderPresent(renderer);
        SDL_Delay(20);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}
