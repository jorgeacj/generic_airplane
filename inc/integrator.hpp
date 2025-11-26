#ifndef INTEGRATOR_HPP
#define INTEGRATOR_HPP

#include "aircraft.hpp"

class Integrator
{
    public:
        static void step(Aircraft& aircraft, const ControlInputs& inputs, double dt)
        {
            State y = aircraft.get_state();
            State dydt = aircraft.calculate_derivatives(y, inputs);

            // Simple Euler integration: y_new = y + y' * dt
            y.position.x += dydt.position.x * dt;
            y.position.y += dydt.position.y * dt;
            y.position.z += dydt.position.z * dt;

            y.velocity.x += dydt.velocity.x * dt;
            y.velocity.y += dydt.velocity.y * dt;
            y.velocity.z += dydt.velocity.z * dt;

            y.attitude.x += dydt.attitude.x * dt;
            y.attitude.y += dydt.attitude.y * dt;
            y.attitude.z += dydt.attitude.z * dt;

            y.angular_rate.x += dydt.angular_rate.x * dt;
            y.angular_rate.y += dydt.angular_rate.y * dt;
            y.angular_rate.z += dydt.angular_rate.z * dt;

            aircraft.set_state(y);
        }
};

#endif /* INTEGRATOR_HPP */