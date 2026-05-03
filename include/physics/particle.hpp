#pragma once
#include "linalg/linalg.hpp"
#include <iostream>
#include <string>
using namespace std;

struct Particle
{
private:
    string name;

    Vec3 position;
    Vec3 velocity;
    Vec3 f_acceleration;
    Vec3 i_acceleration;
    
    float mass;
    float radius;

public:

    Particle(const string& _name): name(_name), position(Vec3(0,0,0)), velocity(Vec3(0,0,0)), f_acceleration(Vec3(0,0,0)), i_acceleration(Vec3(0,0,0)), mass(1.0), radius(1.0) {}
    Particle(const string& _name, const Vec3& _position, const Vec3& _velocity, const Vec3& initial_acceleration, float _mass, float _radius)
    : name(_name), position(_position), velocity(_velocity), f_acceleration(Vec3(0,0,0)), i_acceleration(initial_acceleration), mass(_mass), radius(_radius) {}

    string get_name()const { return name; }
    Vec3 get_position()const { return position; }
    Vec3 get_velocity()const { return velocity; }
    Vec3 get_initial_acceleration()const { return i_acceleration; }
    Vec3 get_final_acceleration()const { return f_acceleration; }
    float get_mass()const { return mass; }
    float get_radius()const { return radius; }

    void set_position(const Vec3& pos) { position = pos; }
    void set_velocity(const Vec3& vel) { velocity = vel; }
    void set_initial_acceleration(const Vec3& i_acc) { i_acceleration = i_acc;}
    void set_final_acceleration(const Vec3& f_acc) { f_acceleration = f_acc;}
    void set_mass(float m) { mass = m; }
    void set_radius(float r) { radius = r; }

    static Vec3 get_acceleration_components(Vec3& displacement, float dsq, float m);

    void print() const 
    {
        cout << "Mass: " << mass << endl;
        cout << "Radius: " << radius << endl;
        cout << "Position: " << position << endl;
        cout << "Velocity: " << velocity << endl;
        cout << "Acceleration: " << f_acceleration << endl;
    };
};