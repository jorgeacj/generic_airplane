#ifndef AIRCRAFT_HPP
#define AIRCRAFT_HPP

#include <memory>
#include "types.hpp"
#include "interfaces.hpp"

class Aircraft
{
    private:
        State current_state;
        std::unique_ptr<IAerodynamics> aero_model;
        std::unique_ptr<IPropulsion> prop_model;

    public:
        Aircraft(std::unique_ptr<IAerodynamics> aero, std::unique_ptr<IPropulsion> prop) : aero_model(std::move(aero)), prop_model(std::move(prop)) {}
        State calculate_derivatives(const State& state, const ControlInputs& inputs)
        {
            // Forces and Moments
            auto [aero_force, aero_moment]     = aero_model->calculate_aerodynamics(state, inputs);
            auto [thrust_force, thrust_moment] = prop_model->calculate_thrust(state, inputs.throttle); 

            // Summation
            Vector3 total_force;
            total_force.x = aero_force.x + thrust_force.x;
            total_force.y = aero_force.y + thrust_force.y;
            total_force.z = aero_force.z + thrust_force.z;

            //Newton-Euler equations (simplified)
            State derivative;

            // F = ma -> a = F/m
            derivative.velocity.x = total_force.x / state.mass;
            derivative.velocity.y = total_force.y / state.mass;
            derivative.velocity.z = total_force.z / state.mass;

            derivative.position = state.velocity;

            return derivative;
        }

        State& get_state()
        {
            return current_state;
        }

        void set_state(const State& s) 
        {
            current_state = s;
        }
};

#endif /* AIRCRAFT_HPP */