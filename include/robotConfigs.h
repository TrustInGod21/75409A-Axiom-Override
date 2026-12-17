#ifndef _PROS_ROBOT_CONFIGS_H_
#define _PROS_ROBOT_CONFIGS_H_
#include "main.h"
#include "lemlib/api.hpp"

// Drivetrain things
extern pros::MotorGroup left_motor_group;
extern pros::MotorGroup right_motor_group;
extern lemlib::Chassis chassis;

// Bot Motors
extern pros::Motor left_11W_Cascade_motor;
extern pros::Motor left_SmallCascade_motor;
extern pros::Motor right_11W_Cascade_motor;
extern pros::Motor right_SmallCascade_motor;

#endif
