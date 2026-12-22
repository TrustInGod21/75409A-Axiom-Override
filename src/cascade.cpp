#include "main.h"
#include "pros/motors.h"
#include "../include/cascade.hpp"

const int CASCADE_UP_SPEED = 127; // speed for moving the cascade up
const int CASCADE_DOWN_SPEED = -127; // speed for moving the cascade down

// // Initialize the motors ports for the cascade lift
// constexpr int LEFT_CASCADE_MOTOR = 4; // Left 11W Cascade Motor
// constexpr int RIGHT_CASCADE_MOTOR = -5; // Right 11W Cascade Motor
// constexpr int LEFT_SMALL_CASCADE_MOTOR = -7; // Left 5.5W Cascade Motor
// constexpr int RIGHT_SMALL_CASCADE_MOTOR = 6; // Right 5.5W Cascade Motor

// Rotation sensor port for the cascade lift
constexpr int CASCADE_ROTATION_SENSOR_PORT = 8; // Rotation sensor port

// Defining the motors for the cascade lift
pros::Motor leftCascadeMotor(4, pros::MotorGears::green); // Left 11W Cascade Motor
pros::Motor rightCascadeMotor(-5, pros::MotorGears::green); // Right 11W Cascade Motor
pros::Motor leftSmallCascadeMotor(-7, pros::MotorGears::green); // Left 5.5W Cascade Motor
pros::Motor rightSmallCascadeMotor(6, pros::MotorGears::green); // Right 5.5W Cascade Motor

// Rotation sensor
pros::Rotation cascadeRotationSensor(CASCADE_ROTATION_SENSOR_PORT); 


namespace cascade 
{
    
    void initialize() 
    {
        // Set the motors to brake mode to hold position when not moving
        leftCascadeMotor.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);
        rightCascadeMotor.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);
        leftSmallCascadeMotor.set_brake_mode(pros::E_MOTOR_BRAKE_COAST);
        rightSmallCascadeMotor.set_brake_mode(pros::E_MOTOR_BRAKE_COAST);
        cascadeRotationSensor.reset_position(); // Reset the rotation sensor position to zero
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
        // Get data from the rotation sensor in centidegrees (1 degree = 10 centidegrees)
        double position = cascadeRotationSensor.get_position();
        return position / 100.0;
    }
    
    void resetPosition() 
    {
        // Reset the rotation sensor position to zero
        cascadeRotationSensor.reset_position();
    }
}