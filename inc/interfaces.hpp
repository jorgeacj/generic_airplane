#ifndef INTERFACES_HPP
#define INTERFACES_HPP

#include <utility>
#include "types.hpp"

class IAerodynamics
{
    public:
        virtual ~IAerodynamics() = default;

    virtual std::pair<Vector3, Vector3> calculate_aerodynamics(
        const State& state,
        const ControlInputs& inputs
    ) = 0;
};

class IPropulsion
{
    public:
        virtual ~IPropulsion() = default;

    virtual std::pair<Vector3, Vector3> calculate_thrust(
        const State& state,
        double throttle
    ) = 0;
};

#endif /* INTERFACES_HPP */