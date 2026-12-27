#include "boid_item.h"

void boid::update()
{
    this->position = this->velocity + this->position;
    this->velocity = this->velocity + this->acceleration;
    this->acceleration = pVector(0,0);
    this->velocity.limit(maxSpeed);

    if (this->position.x > WORLD_WIDTH)
    {
        this->position.x -= WORLD_WIDTH;
        //this->position.y = 750 - this->position.y;
    }
    else if (this->position.x < 0)
    {
        this->position.x += WORLD_WIDTH;
        //this->position.y = 750 - this->position.y;
    }

    if (this->position.y > WORLD_HEIGHT)
    {
        this->position.y -= WORLD_HEIGHT;
        //this->position.x = 750 - this->position.x;
    }
    else if (this->position.y < 0)
    {
        this->position.y += WORLD_HEIGHT;
        //this->position.x = 750 - this->position.x;
    }
}

// Shortest vector from this boid to another, going across the screen edges if that is closer
pVector boid::offset_to(const boid& other)
{
    float dx = other.position.x - this->position.x;
    float dy = other.position.y - this->position.y;

    if (dx > WORLD_WIDTH / 2) dx -= WORLD_WIDTH;
    else if (dx < -WORLD_WIDTH / 2) dx += WORLD_WIDTH;

    if (dy > WORLD_HEIGHT / 2) dy -= WORLD_HEIGHT;
    else if (dy < -WORLD_HEIGHT / 2) dy += WORLD_HEIGHT;

    return pVector(dx, dy);
}

float boid::distance(const boid& other)
{
    return this->offset_to(other).magnitude();
}

// True if the other boid is close enough and inside the field of view
bool boid::can_see(const boid& other, float radius)
{
    static const float cos_half_fov = cosf(FOV_DEGREES * PI / 360.0f);

    pVector offset = this->offset_to(other);
    float distance = offset.magnitude();
    if (distance >= radius)
    {
        return false;
    }

    // A boid that isn't moving has no heading, so it sees all around
    float speed = this->velocity.magnitude();
    if (FOV_DEGREES >= 360.0f || speed == 0)
    {
        return true;
    }

    // dot = speed * distance * cos(angle between heading and the other boid)
    return this->velocity.dot(offset) >= speed * distance * cos_half_fov;
}


std::vector<boid*> boid::get_nearby_boids(std::vector<boid*> *flock, float radius)
{
    std::vector<boid*> nearby_boids;

    for (auto* other : *flock)
    {
        if (other != this && this->can_see(*other, radius))
        {
            nearby_boids.push_back(other);
        }
    }

    return nearby_boids;
}

// Every boid within the radius, whether or not it is in the field of view
std::vector<boid*> boid::get_close_boids(std::vector<boid*> *flock, float radius)
{
    std::vector<boid*> close_boids;

    for (auto* other : *flock)
    {
        if (other != this && this->distance(*other) < radius)
        {
            close_boids.push_back(other);
        }
    }

    return close_boids;
}

// The three rules below push gently for small corrections and harder for big ones.
// Always pushing at full strength makes boids overshoot and jitter.

// Match the average velocity of the flockmates
pVector boid::align(std::vector<boid*> *flock)
{
    if (flock->empty())
    {
        return pVector(0,0);
    }

    pVector average = pVector(0,0);
    for (auto* other : *flock)
    {
        average = average + other->velocity;
    }
    average = average / flock->size();

    pVector steer = (average - this->velocity) / this->maxSpeed;
    return steer.scaled(this->maxForce * ALIGN_STRENGTH);
}

// Head for the middle of the flockmates, harder the further away it is
pVector boid::cohesion(std::vector<boid*> *flock)
{
    if (flock->empty())
    {
        return pVector(0,0);
    }

    pVector average = pVector(0,0);
    for (auto* other : *flock)
    {
        average = average + this->offset_to(*other);
    }
    average = average / flock->size();

    pVector steer = average / PERCEPTION_RADIUS;
    return steer.scaled(this->maxForce * COHESION_STRENGTH);
}

// Move away from each close boid, harder the closer it is, fading to nothing at AVOID_RADIUS
pVector boid::seperation(std::vector<boid*> *flock)
{
    pVector steer = pVector(0,0);

    for (auto* other : *flock)
    {
        pVector away = other->offset_to(*this);
        float distance = away.magnitude();
        if (distance > 0 && distance < AVOID_RADIUS)
        {
            steer = steer + (away / distance).scaled(1 - distance / AVOID_RADIUS);
        }
    }

    steer = steer.scaled(this->maxForce * SEPARATION_STRENGTH);
    steer.limit(this->maxForce * SEPARATION_STRENGTH);
    return steer;
}

void boid::DrawRotatedTriangle(SDL_Renderer* renderer, float x, float y, float rotation) 
{
// Triangle dimensions (height and base half-length)
    const float height = 20.0f;
    const float halfBase = 5.0f;

    // Convert rotation angle to radians
    float angle = rotation * PI / 180.0f;

    // Calculate the vertices of the triangle
    std::vector<pVector> vertices(3);

    // Top vertex
    vertices[0].x = x; 
    vertices[0].y = y;

    // Bottom left vertex (rotated to the left)
    float leftAngle = angle + 3.0f * PI / 2.0f; // 270 degrees
    vertices[1].x = x + halfBase * cosf(leftAngle) - height * cosf(angle);
    vertices[1].y = y + halfBase * sinf(leftAngle) - height * sinf(angle);

    // Bottom right vertex (rotated to the right)
    float rightAngle = angle + PI / 2.0f; // 90 degrees
    vertices[2].x = x + halfBase * cosf(rightAngle) - height * cosf(angle);
    vertices[2].y = y + halfBase * sinf(rightAngle) - height * sinf(angle);

    // Draw the triangle
    if (this->subject)
    {
        SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
        this->draw_view(renderer, PERCEPTION_RADIUS);
    }
    SDL_RenderDrawLineF(renderer, vertices[0].x, vertices[0].y, vertices[1].x, vertices[1].y);
    SDL_RenderDrawLineF(renderer, vertices[1].x, vertices[1].y, vertices[2].x, vertices[2].y);
    SDL_RenderDrawLineF(renderer, vertices[2].x, vertices[2].y, vertices[0].x, vertices[0].y);
    SDL_SetRenderDrawColor(renderer, 0, 255, 255, 255);
}

float boid::CalculateVectorAngle() {
    // Use atan2 to get the angle in radians
    float angleRadians = atan2f(this->velocity.y, this->velocity.x);
    // Convert the angle from radians to degrees
    float angleDegrees = angleRadians * 180.0f / PI;
    return angleDegrees;
}

// Draw the area this boid can see: a slice of a circle, facing the way it is heading
void boid::draw_view(SDL_Renderer* renderer, float radius)
{
    const int segments = 48;
    std::vector<SDL_FPoint> points;

    float fov = FOV_DEGREES * PI / 180.0f;
    float start = atan2f(this->velocity.y, this->velocity.x) - fov / 2;

    // The straight sides start and end at the boid. A full circle has none.
    bool full_circle = FOV_DEGREES >= 360.0f;
    if (!full_circle)
    {
        points.push_back({this->position.x, this->position.y});
    }
    for (int i = 0; i <= segments; ++i)
    {
        float angle = start + fov * i / segments;
        points.push_back({this->position.x + radius * cosf(angle), this->position.y + radius * sinf(angle)});
    }
    if (!full_circle)
    {
        points.push_back({this->position.x, this->position.y});
    }

    SDL_RenderDrawLinesF(renderer, points.data(), points.size());
}

void boid::draw_line(SDL_Renderer* renderer, const boid& other) 
{
    // Set the drawing color (e.g., white)
    SDL_SetRenderDrawColor(renderer, 255, 0, 0, SDL_ALPHA_OPAQUE);

    // Draw the line, running off the screen edge if the other boid is across it
    pVector offset = this->offset_to(other);
    SDL_RenderDrawLine(renderer, this->position.x, this->position.y, this->position.x + offset.x, this->position.y + offset.y);

    // Present the renderer (update the screen)
    //SDL_RenderPresent(renderer);
}


