#include "main.h"
#include "pros/motors.h"
#include "../include/toggle.hpp"

// setting the speed for the toggle
const int TOGGLE_FOWARD_SPEED = 127;
const int TOGGLE_REVERSE_SPEED = 127;

constexpr int RIGHT_TOGGLE_MOTOR_PORT = -6; // Right Toggle Motor Port
constexpr int LEFT_TOGGLE_MOTOR_PORT = 7; // Left Toggle Motor Port

pros::Motor rightToggleMotor(RIGHT_TOGGLE_MOTOR_PORT, pros::MotorGears::green); // Right Toggle Motor
pros::Motor leftToggleMotor(LEFT_TOGGLE_MOTOR_PORT, pros::MotorGears::green); // Left Toggle Motor

namespace toggle 
{
    // Initialize the motors for the toggle
    void initialize() 
    {
        leftToggleMotor.set_brake_mode(pros::E_MOTOR_BRAKE_COAST);
        rightToggleMotor.set_brake_mode(pros::E_MOTOR_BRAKE_COAST);
    }

    void moveFoward() 
    {
        // Move the toggle forward by setting the motors to a positive speed
        rightToggleMotor.move_velocity(TOGGLE_FOWARD_SPEED);
        leftToggleMotor.move_velocity(TOGGLE_FOWARD_SPEED);
    }

    void stopToggle() 
    {
        // Stop the toggle by setting the motors to zero velocity
        rightToggleMotor.move_velocity(0);
        leftToggleMotor.move_velocity(0);
    }
}