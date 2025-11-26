#include "aircraft.hpp"
#include "integrator.hpp"
#include "logger.hpp"
#include <iostream>

class Cessna : public IAerodynamics
{
    std::pair<Vector3, Vector3> calculate_aerodynamics(const State& s, const ControlInputs& in) override 
    {
        return {{0,0,0},{0,0,0}};
    }
};

class PistonEngine : public IPropulsion
{
    std::pair<Vector3, Vector3> calculate_thrust(const State& s, const double throttle) override
    {
        return {{10.0 * throttle,0,0},{0,0,0}};
    }
};

int main()
{
    auto my_plane = std::make_unique<Aircraft>(
        std::make_unique<Cessna>(),
        std::make_unique<PistonEngine>()
    );

    ControlInputs inputs = {0.1,0.0,0.0,0.8};
    double dt = 0.01;

    Logger logger("simulation_data.csv");
    std::cout << "Starting simulator..." << std::endl;

    for (double t = 0; t < 10.0; t += dt)
    {
        logger.log(t, my_plane->get_state());
        Integrator::step(*my_plane, inputs, dt);      
    }

    std::cout << "Simulation complete." << std::endl;
}