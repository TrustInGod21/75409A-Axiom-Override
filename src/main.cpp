#include "main.h"
#include "lemlib/api.hpp" // IWYU pragma: keep
#include "pros/imu.hpp"
#include "../include/robotConfigs.h"
#include "pros/misc.h"
#include "cascade.hpp"
#include "toggle.hpp"
#include "pros/motor_group.hpp"
#include "claw.hpp"

pros::Controller controller(pros::E_CONTROLLER_MASTER);

pros::MotorGroup toggleMotors({-6, 7});
/**
 * Runs initialization code. This occurs as soon as the program is started.
 *
 * All other competition modes are blocked by initialize; it is recommended
 * to keep execution time for this mode under a few seconds.
 */
void initialize() {
    pros::lcd::initialize(); // initialize brain screen
    chassis.calibrate(); // calibrate sensors
    cascade::initialize(); // initialize cascade lift
	claw::initialize();
    // print position to brain screen
    pros::Task screen_task([&]() {
        while (true) {
            // print robot location to the brain screen
            pros::lcd::print(0, "X: %f", chassis.getPose().x); // x
            pros::lcd::print(1, "Y: %f", chassis.getPose().y); // y
            pros::lcd::print(2, "Theta: %f", chassis.getPose().theta); // heading
			pros::lcd::print(3, "Cascade Position: %.2f", cascade::getPosition()); // cascade position

            // delay to save resources
            pros::delay(20);
        }
    });
}

/**
 * Runs while the robot is in the disabled state of Field Management System or
 * the VEX Competition Switch, following either autonomous or opcontrol. When
 * the robot is enabled, this task will exit.
 */
void disabled() {}

/**
 * Runs after initialize(), and before autonomous when connected to the Field
 * Management System or the VEX Competition Switch. This is intended for
 * competition-specific initialization routines, such as an autonomous selector
 * on the LCD.
 *
 * This task will exit when the robot is enabled and autonomous or opcontrol
 * starts.
 */
void competition_initialize() {}

/**
 * Runs the user autonomous code. This function will be started in its own task
 * with the default priority and stack size whenever the robot is enabled via
 * the Field Management System or the VEX Competition Switch in the autonomous
 * mode. Alternatively, this function may be called in initialize or opcontrol
 * for non-competition testing purposes.
 *
 * If the robot is disabled or communications is lost, the autonomous task
 * will be stopped. Re-enabling the robot will restart the task, not re-start it
 * from where it left off.
 */
void autonomous() {
	chassis.setPose(0, 0, 0); // reset the robot's position to (0, 0) with a heading of 0 degrees

	// Moves the robot foward 10 inches
	chassis.moveToPoint(0, 10, 99999);
}

/**
 * Runs the operator control code. This function will be started in its own task
 * with the default priority and stack size whenever the robot is enabled via
 * the Field Management System or the VEX Competition Switch in the operator
 * control mode.
 *
 * If no competition control is connected, this function will run immediately
 * following initialize().
 *
 * If the robot is disabled or communications is lost, the
 * operator control task will be stopped. Re-enabling the robot will restart the
 * task, not resume it from where it left off.
 */
void opcontrol() {

	while (true) {
		// Putting the chassis on arcade control
		int lefty = controller.get_analog(pros::E_CONTROLLER_ANALOG_LEFT_Y);
		int rightx = controller.get_analog(pros::E_CONTROLLER_ANALOG_RIGHT_X);
		chassis.arcade(lefty, rightx);

		pros::delay(20);

		/*
		---------------------CASCADE CONTROLS---------------------
		*/
		if (controller.get_digital(pros::E_CONTROLLER_DIGITAL_R1)) {
			cascade::moveDown();
		} else if (controller.get_digital(pros::E_CONTROLLER_DIGITAL_R2)) {
			cascade::moveUp();
		} else {
			cascade::stop();
		}

		/*
		---------------------TOGGLE CONTROLS---------------------
		*/
		while (controller.get_digital(pros::E_CONTROLLER_DIGITAL_B)) {
			toggle::moveFoward();
		}

		/*
		---------------------CLAW CONTROLS---------------------
		*/
		if (controller.get_digital(pros::E_CONTROLLER_DIGITAL_L1)) 
		{
			claw::open();
		}
		else if (controller.get_digital(pros::E_CONTROLLER_DIGITAL_L2)) 
		{
			claw::intake();
		}
		else 
		{
			claw::stop();
		}
	}
}