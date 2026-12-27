#ifndef BOIDS_ITEM
#define BOIDS_ITEM

 //#include <SDL2/SDL.h>
#include <random>
#include <vector>
#include <iostream>
#include <cmath>
#include <random>

#include <SDL2/SDL.h>
#include "../pVector/pVector.h"

#define PI 3.14159265

// Size of the world in pixels. Boids wrap around at the edges.
const float WORLD_WIDTH = 1250.0f;
const float WORLD_HEIGHT = 750.0f;

// How far a boid can see its flockmates
const float PERCEPTION_RADIUS = 100.0f;

// How wide a boid can see, centred on the way it is heading. 360 sees all around.
const float FOV_DEGREES = 120.0f;

// Boids keep away from anyone this close, even behind them, so the flock doesn't bunch up
const float AVOID_RADIUS = 50.0f;

// How strongly each rule steers
const float ALIGN_STRENGTH = 1.0f;
const float COHESION_STRENGTH = 0.5f;
const float SEPARATION_STRENGTH = 2.0f;

class boid
{
    public:
        pVector position;
        pVector velocity;
        pVector acceleration;
        float maxForce = 0.01;
        float maxSpeed = 0.5;
        bool subject = false;

        boid(float p_x, float p_y, float v_x, float v_y, float a_x, float a_y): position(p_x, p_y), velocity(v_x, v_y), acceleration(a_x, a_y) {};
        void draw_view(SDL_Renderer* renderer, float radius);
        void DrawRotatedTriangle(SDL_Renderer* renderer, float x, float y, float rotation);
        void update();
        std::vector<boid*> get_nearby_boids(std::vector<boid*> *flock, float radius);
        std::vector<boid*> get_close_boids(std::vector<boid*> *flock, float radius);
        pVector align(std::vector<boid*> *flock);
        pVector cohesion(std::vector<boid*> *flock);
        pVector seperation(std::vector<boid*> *flock);
        pVector offset_to(const boid& other);
        float distance(const boid& other);
        bool can_see(const boid& other, float radius);
        float CalculateVectorAngle();
        void draw_line(SDL_Renderer* renderer, const boid& other); 

    private:
};



#endif 