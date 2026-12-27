#include "quadtree.h"

void quadtree::build(std::vector<boid>& birds)
{
    // Clearing keeps the memory, so rebuilding every step is cheap
    this->nodes.clear();
    this->boids.clear();
    this->next_boid.assign(birds.size(), -1);

    this->nodes.push_back({0, 0, WORLD_WIDTH, WORLD_HEIGHT, 0, -1, -1, 0});
    for (auto& bird : birds)
    {
        this->boids.push_back(&bird);
        this->insert(this->boids.size() - 1);
    }
}

void quadtree::insert(int boid_index)
{
    // Walk down to the smallest square containing the boid
    int current = 0;
    while (this->nodes[current].first_child != -1)
    {
        current = this->child_containing(current, this->boids[boid_index]->position);
    }
    this->add_to_node(current, boid_index);

    if (this->nodes[current].count > CAPACITY && this->nodes[current].depth < MAX_DEPTH)
    {
        this->split(current);
    }
}

void quadtree::add_to_node(int node_index, int boid_index)
{
    node& square = this->nodes[node_index];
    this->next_boid[boid_index] = square.first_boid;
    square.first_boid = boid_index;
    square.count++;
}

void quadtree::split(int node_index)
{
    // Copy the square, because adding children can move the nodes in memory
    node parent = this->nodes[node_index];
    float width = parent.width / 2;
    float height = parent.height / 2;
    int first_child = this->nodes.size();

    for (int i = 0; i < 4; ++i)
    {
        // 0 = top left, 1 = top right, 2 = bottom left, 3 = bottom right
        this->nodes.push_back({parent.x + (i % 2) * width, parent.y + (i / 2) * height,
                               width, height, parent.depth + 1, -1, -1, 0});
    }
    this->nodes[node_index].first_child = first_child;
    this->nodes[node_index].first_boid = -1;
    this->nodes[node_index].count = 0;

    // Share the boids out between the children
    int index = parent.first_boid;
    while (index != -1)
    {
        int next = this->next_boid[index];
        this->add_to_node(this->child_containing(node_index, this->boids[index]->position), index);
        index = next;
    }

    // If they all landed in one child, that one needs to split too
    for (int child = first_child; child < first_child + 4; ++child)
    {
        if (this->nodes[child].count > CAPACITY && this->nodes[child].depth < MAX_DEPTH)
        {
            this->split(child);
        }
    }
}

int quadtree::child_containing(int node_index, const pVector& position) const
{
    const node& square = this->nodes[node_index];
    int right = position.x >= square.x + square.width / 2 ? 1 : 0;
    int bottom = position.y >= square.y + square.height / 2 ? 2 : 0;
    return square.first_child + right + bottom;
}

void quadtree::query(const pVector& centre, float radius, std::vector<boid*>& found) const
{
    found.clear();

    // The world wraps, so also search from where the centre would be if it were
    // one screen over in each direction. Most of these are out of reach and stop at once.
    for (int across = -1; across <= 1; ++across)
    {
        for (int down = -1; down <= 1; ++down)
        {
            this->query_node(0, centre.x + across * WORLD_WIDTH, centre.y + down * WORLD_HEIGHT, radius, found);
        }
    }
}

void quadtree::query_node(int node_index, float x, float y, float radius, std::vector<boid*>& found) const
{
    const node& square = this->nodes[node_index];

    // Skip this square if even its closest point is out of reach
    float dx = x - std::fmax(square.x, std::fmin(x, square.x + square.width));
    float dy = y - std::fmax(square.y, std::fmin(y, square.y + square.height));
    if (dx * dx + dy * dy > radius * radius)
    {
        return;
    }

    if (square.first_child != -1)
    {
        for (int i = 0; i < 4; ++i)
        {
            this->query_node(square.first_child + i, x, y, radius, found);
        }
        return;
    }

    for (int index = square.first_boid; index != -1; index = this->next_boid[index])
    {
        float across = this->boids[index]->position.x - x;
        float down = this->boids[index]->position.y - y;

        // The tiny extra margin allows for rounding. The caller checks the exact distance.
        if (across * across + down * down > radius * radius * 1.001f)
        {
            continue;
        }

        // Only count a boid from the side it is closest to, so it is never found twice
        if (across > -WORLD_WIDTH / 2 && across <= WORLD_WIDTH / 2 &&
            down > -WORLD_HEIGHT / 2 && down <= WORLD_HEIGHT / 2)
        {
            found.push_back(this->boids[index]);
        }
    }
}

void quadtree::draw(SDL_Renderer* renderer) const
{
    SDL_SetRenderDrawColor(renderer, 70, 70, 70, 255);
    for (auto& square : this->nodes)
    {
        if (square.first_child == -1)
        {
            SDL_FRect outline = {square.x, square.y, square.width, square.height};
            SDL_RenderDrawRectF(renderer, &outline);
        }
    }
}
