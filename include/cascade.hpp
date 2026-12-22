#pragma once

namespace cascade {

    // Initialize motors and rotation sensor
    void initialize();

    // Move lift upward
    void moveUp();

    // Move lift downward
    void moveDown();

    // Stop lift
    void stop();

    // Get rotation sensor position
    double getPosition();

    // Reset rotation sensor position
    void resetPosition();

}