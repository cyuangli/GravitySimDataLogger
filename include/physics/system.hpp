#pragma once
#include "particle.hpp"
#include "gravity.hpp"
#include <memory> 
#include <vector>
#include <iostream>
#include <iomanip> 
#include <fstream>

using namespace std;


class System
{
private:
    vector<unique_ptr<Particle>> particles;
    unique_ptr<Octree> tree;    
    float total_mass = 0;
    
public:

    System();

    void update(float time);
    
    void add(std::unique_ptr<Particle> p){
        total_mass += p->get_mass();
        particles.push_back(std::move(p));
    }

    void remove(size_t i){
        if (i < particles.size()){
            total_mass -= particles[i]->get_mass();
            particles.erase(particles.begin() + i);
        }
    }

    size_t get_size() const { return particles.size(); }
    float get_total_mass() const { return total_mass; }

    void print_particles() const {
        for (size_t i = 0; i < particles.size(); ++i) {
            cout << particles[i]->get_name() << ":" << endl;
            particles[i]->print();
            cout << endl;
        }
    }

    void print() const {
        cout << "System:" << endl;
        cout << "Size: " <<  particles.size() << endl;
        cout << "Total mass: " << total_mass << endl;
    }

    void export_particles(const string& filename, size_t step) const;
};