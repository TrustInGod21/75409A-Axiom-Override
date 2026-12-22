#include "main.h"
#include "pros/abstract_motor.hpp"
#include "pros/motors.h"
#include "claw.hpp"


// Putting the claw speed
const int CLAW_RUN_SPEED = 127; // speed for running the claw
const int CLAW_REVERSE_SPEED = -127; // speed for reversing the claw

// Defining motors and ports
constexpr int CLAW_MOTOR_PORT = 11; // Claw motor ports

pros::Motor ClawMotor (CLAW_MOTOR_PORT, pros::MotorGears::green);

namespace claw 
{
    void initialize()
    {
        ClawMotor.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);
    }

    void open() 
    {
        ClawMotor.move_velocity(CLAW_RUN_SPEED);
    }

    void intake() 
    {
        ClawMotor.move_velocity(CLAW_REVERSE_SPEED);
    }

    void stop() 
    {
        ClawMotor.move_velocity(0);
    }
}