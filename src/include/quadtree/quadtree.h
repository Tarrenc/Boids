#ifndef __QUADTREE_H__
#define __QUADTREE_H__

#include <vector>
#include <SDL2/SDL.h>
#include "../boids/boid_item.h"

// Finds nearby boids without checking the whole flock.
//
// The world starts as one square. Any square holding too many boids splits into
// four, so crowded areas get small squares and empty areas stay as one big one.
// A search can then skip every square that is out of reach.
class quadtree
{
    public:
        // Rebuild from scratch. Call again whenever the boids have moved.
        void build(std::vector<boid>& birds);

        // Every boid that might be within the radius, going across the screen edges.
        // Some will be a little too far away, so check the distance of each one.
        void query(const pVector& centre, float radius, std::vector<boid*>& found) const;

        void draw(SDL_Renderer* renderer) const;

    private:
        // Boids a square can hold before it splits
        static const int CAPACITY = 8;

        // Stops boids in exactly the same place from splitting squares forever
        static const int MAX_DEPTH = 8;

        struct node
        {
            float x, y, width, height;
            int depth;
            int first_child; // The four children are next to each other. -1 if not split.
            int first_boid;  // Start of this square's list of boids. -1 if empty.
            int count;
        };

        std::vector<node> nodes;      // nodes[0] is the whole world
        std::vector<boid*> boids;
        std::vector<int> next_boid;   // The boid after each one in its square's list

        void insert(int boid_index);
        void add_to_node(int node_index, int boid_index);
        void split(int node_index);
        int child_containing(int node_index, const pVector& position) const;
        void query_node(int node_index, float x, float y, float radius, std::vector<boid*>& found) const;
};

#endif //__QUADTREE_H__
