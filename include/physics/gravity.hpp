#pragma once
#include "linalg/linalg.hpp"
#include "particle.hpp"
#include <vector>
#include <memory> 

using namespace std;
struct Particle;

struct Oct
{
    Vec3 center; // This marks the center of the square
    float size; // This marks how large the square should be

    static Oct new_boundaries(vector<unique_ptr<Particle>>& particles);

    Oct into_octant(int octant) const;

    std::vector<Oct> subdivide() const;
};

struct Point 
{
    size_t children;
    size_t next;
    Vec3 pos;
    float mass;
    Oct oct;
    size_t objects_start, objects_end;

    Point();

    Point(size_t next_, const Oct& oct_, size_t start_, size_t end_);

    bool is_leaf() const;

    bool is_branch() const;

    bool is_empty() const;

    size_t objects_len() const;
};

class Octree
{
public:
    float tsq; // theta squared
    size_t leaf_capacity;
    size_t thread_capacity;

    std::vector<Point> points;
    std::vector<size_t> parents;
    size_t atomic_len;

    static constexpr size_t ROOT = 0;

    Octree(float theta, size_t leaf_cap, size_t thread_cap);

    void clear();

    template <typename Pred> size_t partition(vector<unique_ptr<Particle>>& particles, size_t start, size_t end, Pred pred);

    size_t subdivide(size_t point, vector<unique_ptr<Particle>>& particles, size_t start, size_t end);

    void propagate();

    void build(vector<unique_ptr<Particle>>& particles);

    Vec3 barnes_hut(size_t self_index, Vec3 pos, const vector<unique_ptr<Particle>>& particles) const;

    void compute_acceleration(vector<unique_ptr<Particle>>& particles) const;
};