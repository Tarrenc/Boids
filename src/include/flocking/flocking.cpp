#include "flocking.h"

flock::flock(int n_boids)
{
   for (int i = 0; i < n_boids; ++i)
    {
        this->birds.push_back(boid(generate_random_number(0,WORLD_WIDTH),generate_random_number(0,WORLD_HEIGHT),
                           generate_random_number(-1,1),generate_random_number(-1,1),
                           generate_random_number(-0.1,0.1),generate_random_number(-0.1,0.1)));
    }

    // Highlight one boid and what it can see
    if (!this->birds.empty())
    {
        this->birds[0].subject = true;
    }
}

flock::~flock(){
    std::cout << "My flock has been destroyed" << std::endl;
}

float flock::generate_random_number(float min, float max) 
{
    // Create a random device and seed the generator
    std::random_device rd;
    std::mt19937 gen(rd());

    // Define a uniform real distribution between min and max
    std::uniform_real_distribution<float> distrib(min, max);

    // Generate and return a random number
    return distrib(gen);
}

// Move the simulation forward one step
void flock::update_flock()
{
    this->tree.build(this->birds);
    float search_radius = std::fmax(PERCEPTION_RADIUS, AVOID_RADIUS);
    std::vector<boid*> candidates;

    // Work out all the steering first, so every boid reacts to the same moment in time
    for (auto& current_boid : this->birds)
    {
        this->tree.query(current_boid.position, search_radius, candidates);
        std::vector<boid*> local_flockmates = current_boid.get_nearby_boids(&candidates, PERCEPTION_RADIUS);
        std::vector<boid*> close_boids = current_boid.get_close_boids(&candidates, AVOID_RADIUS);
        pVector alignment = current_boid.align(&local_flockmates);
        pVector cohesion = current_boid.cohesion(&local_flockmates);
        pVector seperation = current_boid.seperation(&close_boids);
        current_boid.acceleration = seperation + alignment + cohesion;
    }

    // Then move everyone
    for (auto& current_boid : this->birds)
    {
        current_boid.update();
    }
}

void flock::draw_flock(SDL_Renderer* renderer)
{
    // The boids have moved since the last build
    this->tree.build(this->birds);
    if (this->show_quadtree)
    {
        this->tree.draw(renderer);
    }

    SDL_SetRenderDrawColor(renderer, 0, 255, 255, 255);
    for (auto& current_boid : this->birds)
    {
        if (current_boid.subject)
        {
            std::vector<boid*> candidates;
            this->tree.query(current_boid.position, PERCEPTION_RADIUS, candidates);
            for (auto* flockmate : current_boid.get_nearby_boids(&candidates, PERCEPTION_RADIUS))
            {
                current_boid.draw_line(renderer, *flockmate);
            }
        }
        float angle = current_boid.CalculateVectorAngle();
        current_boid.DrawRotatedTriangle(renderer, current_boid.position.x, current_boid.position.y, angle);
    }
}
