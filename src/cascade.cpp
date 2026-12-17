#include "main.h"
#include "pros/motors.h"
#include "../include/cascade.hpp"

const int CASCADE_UP_SPEED = 127; // speed for moving the cascade up
const int CASCADE_DOWN_SPEED = -127; // speed for moving the cascade down

// Initialize the motors ports for the cascade lift
constexpr int LEFT_CASCADE_MOTOR = 4; // Left 11W Cascade Motor
constexpr int RIGHT_CASCADE_MOTOR = -5; // Right 11W Cascade Motor
constexpr int LEFT_SMALL_CASCADE_MOTOR = -6; // Left 5.5W Cascade Motor
constexpr int RIGHT_SMALL_CASCADE_MOTOR = 7; // Right 5.5W Cascade Motor

// Defining the motors for the cascade lift
pros::Motor leftCascadeMotor(LEFT_CASCADE_MOTOR, pros::MotorGears::green); // Left 11W Cascade Motor
pros::Motor rightCascadeMotor(RIGHT_CASCADE_MOTOR, pros::MotorGears::green); // Right 11W Cascade Motor
pros::Motor leftSmallCascadeMotor(LEFT_SMALL_CASCADE_MOTOR, pros::MotorGears::green); // Left 5.5W Cascade Motor
pros::Motor rightSmallCascadeMotor(RIGHT_SMALL_CASCADE_MOTOR, pros::MotorGears::green); // Right 5.5W Cascade Motor


namespace cascade 
{
    
    void initialize() 
    {
        // Set the motors to brake mode to hold position when not moving
        leftCascadeMotor.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);
        rightCascadeMotor.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);
        leftSmallCascadeMotor.set_brake_mode(pros::E_MOTOR_BRAKE_COAST);
        rightSmallCascadeMotor.set_brake_mode(pros::E_MOTOR_BRAKE_COAST);
    }

    void moveUp() 
    {
        // Move the cascade lift up by setting the motors to a positive speed
        leftCascadeMotor.move_velocity(CASCADE_UP_SPEED);
        rightCascadeMotor.move_velocity(CASCADE_UP_SPEED);
        leftSmallCascadeMotor.move_velocity(CASCADE_UP_SPEED);
        rightSmallCascadeMotor.move_velocity(CASCADE_UP_SPEED);
    }

    void moveDown() 
    {
        // Move the cascade lift down by setting the motors to a negative speed
        leftCascadeMotor.move_velocity(CASCADE_DOWN_SPEED);
        rightCascadeMotor.move_velocity(CASCADE_DOWN_SPEED);
        leftSmallCascadeMotor.move_velocity(CASCADE_DOWN_SPEED);
        rightSmallCascadeMotor.move_velocity(CASCADE_DOWN_SPEED);
    }

    void stop() 
    {
        // Stop the cascade lift by setting the motors to zero velocity
        leftCascadeMotor.move_velocity(0);
        rightCascadeMotor.move_velocity(0);
        leftSmallCascadeMotor.move_velocity(0);
        rightSmallCascadeMotor.move_velocity(0);
    }

    double getPosition() 
    {
        // Return the average position of the cascade lift motors
        return (leftCascadeMotor.get_position() + rightCascadeMotor.get_position() +
                leftSmallCascadeMotor.get_position() + rightSmallCascadeMotor.get_position()) / 4.0;
    }
}