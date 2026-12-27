#ifndef __FLOCKING_H__
#define __FLOCKING_H__


#include "../boids/boid_item.h"
#include "../screen/screen.h"
#include "../pVector/pVector.h"
#include "../quadtree/quadtree.h"
#include <vector>

class flock
{

    public:

        std::vector<boid> birds;
        bool show_quadtree = false;

        flock(int n_boids);
        void update_flock();
        void draw_flock(SDL_Renderer* renderer);
        ~flock();

    private:
        quadtree tree;
        float generate_random_number(float min, float max);

};


#endif //__FLOCKING_H__
