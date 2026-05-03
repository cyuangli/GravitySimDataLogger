#include "linalg/linalg.hpp"
#include "physics/system.hpp"
#include <GLFW/glfw3.h>
#include <iostream>
#include <thread>
#include <chrono>
using namespace std;

int main() {

    /*
    System sys;
    auto p1 = make_unique<Particle>("Earth");
    auto p2 = make_unique<Particle>("Moon");
    p1->set_mass(2.0e13f);
    p1->set_position(Vec3(5.0f));
    p2->set_mass(2.0e13f);
    p2->set_position(Vec3(0.0f));
    sys.add(std::move(p1));
    sys.add(std::move(p2));

    float time = 0.001f;
    int step = 0;
    while (true) {

        sys.update(time);
        sys.export_particles("data/particles.csv", step);
        sys.print_particles();

        std::this_thread::sleep_for(std::chrono::milliseconds(300));
        ++step;
    }
    */
}