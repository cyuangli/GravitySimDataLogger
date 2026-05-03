#include "physics/particle.hpp"

float EPSILON = 1.0e-6f;
float G = 6.6743e-11f;

Vec3 Particle::get_acceleration_components(Vec3& displacement, float dsq, float m)
{
    float distanceSquared = dsq + EPSILON * EPSILON; 
    
    if (m == 0.0f || distanceSquared == 0.0f)
        return {0.0f, 0.0f, 0.0f};

    auto factor = G * m / distanceSquared;
    
    Vec3 acc = displacement * (factor / sqrt(distanceSquared));

    return acc;
}