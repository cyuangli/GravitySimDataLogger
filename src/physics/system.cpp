#include "physics/system.hpp"


System::System() {
    tree = std::make_unique<Octree>(
        0.5f,
        8,
        1
    );
}
void System::update(float time) {
    for (auto& p : particles) {
        p->set_initial_acceleration(p->get_final_acceleration());
        auto position = p->get_position() + p->get_velocity() * time + p->get_initial_acceleration() * (0.5f * time * time);
        p->set_position(position);
    }

    tree->build(particles);

    tree->compute_acceleration(particles);

    for (auto& p : particles) {
        auto velocity = p->get_velocity() + (p->get_initial_acceleration() + p->get_final_acceleration()) * 0.5f * time;
        p->set_velocity(velocity);
    }
}

void System::export_particles(const std::string& filename, size_t step) const {
    std::ofstream file(filename, std::ios::app);

    if (!file.is_open()) {
        std::cerr << "Error: Cannot open file " << filename << std::endl;
        return;
    }

    for (size_t i = 0; i < particles.size(); ++i) {
        const auto& p = particles[i];

        file << step << "," 
             << i << "," 
             << p->get_name() << ","
             << std::fixed << std::setprecision(6)
             << p->get_position().x << "," 
             << p->get_position().y << "," 
             << p->get_position().z << ","
             << p->get_velocity().x << ","
             << p->get_velocity().y << ","
             << p->get_velocity().z << ","
             << p->get_mass() << ","
             << p->get_radius() 
             << "\n";
    }

    file.close();
}

