#ifndef LOGGER_HPP
#define LOGGER_HPP

#include <fstream>
#include <string>
#include <vector>
#include "types.hpp"

class Logger
{
    private:
        std::ofstream file;
    
    public:
        Logger(const std::string& filename)
        {
            file.open(filename);
            file << "time,pos_x,pos_y,pos_z,vel_x,vel_y,vel_z,pitch,roll,yaw\n";
        }

        ~Logger()
        {
            if (file.is_open()) 
            {
                file.close();
            }
        }

        void log(double time, const State& s)
        {
            file << time << ","
                 << s.position.x << ","
                 << s.position.y << ","
                 << s.position.z << ","
                 << s.velocity.x << ","
                 << s.velocity.y << ","
                 << s.velocity.z << ","
                 << s.attitude.y << "," 
                 << s.attitude.x << "," 
                 << s.attitude.z << "\n"; 
        }
};

#endif /* LOGGER_HPP */