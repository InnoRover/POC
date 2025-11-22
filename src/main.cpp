/**
 * @author Diogo B. Silva
 */

#include <iostream>

#include "framework/controller/pid/PIDConfigBuilder.h"
#include "framework/controller/pid/types/PIDTypes.h"
#include "framework/controller/pid/factory/PIDFactory.h"
#include <memory>

using namespace framework::controller::pid;

int main()
{
    // Example error and time step
    double error = 5.0;
    double dt = 0.01;

    // Configure PID using the builder
    PIDConfig config = PIDConfigBuilder(1.0, 0.5, 0.1)        // kp, ki, kd
                           .withOutputClamping(-10.0, 10.0)    // optional
                           .withIntegralClamping(-5.0, 5.0)    // optional
                           .withDerivativeFiltering(0.02)      // optional
                           .build();

    // Create controller via factory
    std::unique_ptr<IPIDController> controller = makePIDController(config);

    // Compute controller output
    double controlOutput = controller->getControllerOutput(error, dt);

    // Print result
    std::cout << "Control Output: " << controlOutput << std::endl;

    return 0;
}

