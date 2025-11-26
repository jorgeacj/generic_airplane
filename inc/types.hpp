#ifndef TYPES_HPP
#define TYPES_HPP

#include <vector>
#include <array>

struct Vector3 
{
    double x;
    double y;
    double z;
};

struct State
{
    //Cinemática
    Vector3 position;
    Vector3 velocity;

    //Euler
    Vector3 attitude;
    Vector3 angular_rate;

    double mass;
};

struct ControlInputs
{
    double elevator;
    double aileron;
    double rudder;
    double throttle;
};

#endif /* TYPES_HPP */