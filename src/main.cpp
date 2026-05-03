#include "linalg/linalg.hpp"
#include "physics/system.hpp"
#include <GLFW/glfw3.h>
#include <iostream>
#include <thread>
#include <chrono>
#include <fstream>
#include <memory>
using namespace std;


int main(int argc, char* argv[]) {

    if (argc < 2) {
        return 1;
    }

    int duration = std::stoi(argv[1]);


    std::ofstream file("data/particles.csv", std::ios::trunc);
    if (!file.is_open()) {
        std::cerr << "Error: Cannot create data/particles.csv" << std::endl;
        return 1;
    }
    file << "step,particle_id,name,x,y,z,vx,vy,vz,mass,radius\n";

    System sys;
    auto p1 = std::make_unique<Particle>("Earth");
    auto p2 = std::make_unique<Particle>("Moon");

    p1->set_mass(2.0e13f);
    p1->set_position(Vec3(5.0f));

    p2->set_mass(2.0e13f);
    p2->set_position(Vec3(0.0f));

    sys.add(std::move(p1));
    sys.add(std::move(p2));

    float time = 0.001f;

    for (int step = 0; step < duration; ++step) {
        sys.update(time);
        sys.export_particles("data/particles.csv", step);
        sys.print_particles();

        std::this_thread::sleep_for(std::chrono::milliseconds(300));
    }

    return 0;
}