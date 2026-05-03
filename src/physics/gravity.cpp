#include "physics/gravity.hpp"

constexpr size_t Octree::ROOT;

Oct Oct::new_boundaries(vector<unique_ptr<Particle>>& particles)
{
    float minx = std::numeric_limits<float>::max();
    float maxx = std::numeric_limits<float>::lowest();
    float miny = std::numeric_limits<float>::max();
    float maxy = std::numeric_limits<float>::lowest();
    float minz = std::numeric_limits<float>::max();
    float maxz = std::numeric_limits<float>::lowest();

    for (auto& p : particles)
    {
        auto pos = p->get_position();
        if (pos.x < minx)
            minx = pos.x;
        if (pos.x > maxx)
            maxx = pos.x;
        
        if (pos.y < miny)
            miny = pos.y;
        if (pos.y > maxy)
            maxy = pos.y;
            
        if (pos.z < minz)
            minz = pos.z;
        if (pos.z > maxz)
            maxz = pos.z;
    }

    Vec3 center((minx + maxx) * 0.5f, (miny + maxy) * 0.5f, (minz + maxz) * 0.5f);
    float size = std::max(std::max(maxx - minx, maxy - miny), maxz - minz);

    return {center, size};
}

Oct Oct::into_octant(int octant) const
{
    float half = size * 0.5f;
    float newx = center.x + (((octant & 1) ? 1.0f : 0.0) - 0.5f) * size;
    float newy = center.y + ((((octant >> 1) & 1) ? 1.0f : 0.0)- 0.5f) * size;
    float newz = center.z + ((((octant >> 2) & 1) ? 1.0f : 0.0)- 0.5f) * size;
    
    return {Vec3(newx, newy, newz), half};
}

std::vector<Oct> Oct::subdivide() const
{
    std::vector<Oct> octs;
    for (int i = 0; i < 8; ++i)
        octs.push_back(into_octant(i));
    
    return octs;
}

Point::Point()
: children(0),
next(0),
pos(Vec3(0.0f)),
mass(0.0f),
oct({Vec3(0.0f), 0.0f}),
objects_start(0), objects_end(0)
{}

Point::Point(size_t next_, const Oct& oct_, size_t start_, size_t end_)
: children(0),
next(next_),
pos(Vec3(0.0f)),
mass(0.0f),
oct(oct_),
objects_start(start_), objects_end(end_)
{}

bool Point::is_leaf() const
{
    return children == 0;
}

bool Point::is_branch() const
{
    return children != 0;
}

bool Point::is_empty() const
{
    return mass == 0.0f;
}

size_t Point::objects_len() const
{
    return objects_end - objects_start;
}

Octree::Octree(float theta, size_t leaf_cap, size_t thread_cap)
: tsq(theta * theta),
leaf_capacity(leaf_cap),
thread_capacity(thread_cap),
atomic_len(0)
{
    points.resize(1);
    parents.resize(1);
}

void Octree::clear()
{
    atomic_len = 0;
}

template <typename Pred> size_t Octree::partition(vector<unique_ptr<Particle>>& particles, size_t start, size_t end, Pred pred)
{
    auto it = std::partition(particles.begin() + start, particles.begin() + end, pred);
    return std::distance(particles.begin() + start, it);
}

size_t Octree::subdivide(size_t point, vector<unique_ptr<Particle>>& particles, size_t start, size_t end)
{
    Vec3 center = points[point].oct.center;

    size_t split[9] = {start, 0, 0, 0, 0, 0, 0, 0, end};

    auto predZ = [center](const unique_ptr<Particle>& p) {return p->get_position().z < center.z;};
    split[4] = split[0] + partition(particles, split[0], split[8], predZ);


    auto predY1 = [center](const unique_ptr<Particle>& p) { return p->get_position().y < center.y; };
    split[2] = split[0] + partition(particles, split[0], split[4], predY1);
    split[6] = split[4] + partition(particles, split[4], split[8], predY1); // lower top

    // Partition by x < center.x in top part
    auto predX1 = [center](const unique_ptr<Particle>& p) { return p->get_position().x < center.x; };
    split[1] = split[0] + partition(particles, split[0], split[2], predX1);
    split[3] = split[2] + partition(particles, split[2], split[4], predX1);
    split[5] = split[4] + partition(particles, split[4], split[6], predX1);
    split[7] = split[6] + partition(particles, split[6], split[8], predX1);
    
    size_t len = atomic_len++;
    size_t children = len * 8 + 1;

    if (parents.size() <= len) parents.resize(len + 1);
    if (points.size() <= children + 7) points.resize(children + 8);

    parents[len] = point;
    points[point].children = children;

    std::vector<Oct> octs = points[point].oct.subdivide();

    for (int i = 0; i < 8; ++i) {
        size_t bodies_start = split[i];
        size_t bodies_end = split[i + 1];
        size_t next = (i < 7) ? children + i + 1 : points[point].next;
        points[children + i] = Point(next, octs[i], bodies_start, bodies_end);
    }

    return children;
}

void Octree::propagate()
{
    size_t len = atomic_len;

    for (int i = int(len) - 1; i >= 0; --i)
    {
        size_t point = parents[i];
        size_t child_index = points[point].children;

        Vec3 pos_sum = Vec3(0.0f);
        float mass_sum = 0.0f;

        for (int j = 0; j < 8; ++j)
        {
            const Point& child = points[child_index + j];
            pos_sum += child.pos * child.mass;
            mass_sum += child.mass;
        }

        points[point].mass = mass_sum;
        points[point].pos = (mass_sum > 0.0) ? pos_sum / mass_sum : Vec3(0.0f);
    }
}

void Octree::build(vector<unique_ptr<Particle>>& particles)
{
    clear();

    size_t new_len = 8 * particles.size() + 2048;
    points.resize(new_len, Point());
    parents.resize(new_len / 8, 0);

    points[Octree::ROOT] = Point(0, Oct::new_boundaries(particles), 0, particles.size());

    std::vector<size_t> stack;
    stack.push_back(Octree::ROOT);

    while (!stack.empty())
    {
        size_t point = stack.back();
        stack.pop_back();

        size_t start = points[point].objects_start;
        size_t end = points[point].objects_end;
        size_t len = end - start;

        // Stop subdividing if: we're at leaf capacity, or only 1 particle (prevents infinite loop)
        if (len <= leaf_capacity || len == 1)
        {
            Vec3 pos_sum = Vec3(0.0f);
            float mass_sum = 0.0f;

            for (size_t i = start; i < end; ++i)
            {
                pos_sum += particles[i]->get_position() * particles[i]->get_mass();
                mass_sum += particles[i]->get_mass();
            }

            points[point].pos = mass_sum > 0.0f ? pos_sum / mass_sum : Vec3(0.0f);
            points[point].mass = mass_sum;
        }
        else
        {
            // Subdivide and add children to stack
            size_t children = subdivide(point, particles, start, end);
            
            for (int i = 0; i < 8; ++i)
            {
                size_t c = children + i;
                if (points[c].objects_len() > 0)
                    stack.push_back(c);
            }
        }
    }
    
    propagate();
}
Vec3 Octree::barnes_hut(size_t self_index, Vec3 pos, const vector<unique_ptr<Particle>>& particles) const 
{
    Vec3 acc = Vec3(0.0f);

    size_t point = Octree::ROOT;
    while (true) {
        const Point& p = points[point];

        Vec3 d = p.pos - pos;
        float dsq = d.dot(d);

        if (p.oct.size * p.oct.size < dsq * tsq) 
        {
            acc += Particle::get_acceleration_components(d, dsq, p.mass);

            if (p.next == 0) 
                break;
            point = p.next;
        } 
        else if (p.is_leaf()) 
        {
            for (size_t i = p.objects_start; i < p.objects_end; ++i) {
                
                if (i == self_index)
                    continue;
                Vec3 diff = particles[i]->get_position() - pos;
                float distsq = diff.dot(diff);
                acc += Particle::get_acceleration_components(diff, distsq, particles[i]->get_mass());
            }
            if (p.next == 0) 
                break;
            point = p.next;
        } 
        else 
        {
            point = p.children;
        }
    }

    return acc;
}

void Octree::compute_acceleration(vector<unique_ptr<Particle>>& particles) const
{
    for (size_t i = 0; i < particles.size(); ++i)
        particles[i]->set_final_acceleration(barnes_hut(i, particles[i]->get_position(), particles));
}
