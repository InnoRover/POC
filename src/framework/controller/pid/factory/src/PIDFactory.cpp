#include "framework/controller/pid/factory/PIDFactory.h"
#include "framework/controller/pid/parallelpidcontroller/ParallelPIDController.h"
#include <stdexcept>  // std::runtime_error
#include <memory>

namespace framework::controller::pid {

    std::unique_ptr<IPIDController> makePIDController(const PIDConfig& config)
    {
        switch (config.type) {
            case PIDType::Parallel: {
                return std::make_unique<ParallelPIDController>(config);
            }

            case PIDType::Velocity:
                // TODO: Implement a VelocityPIDController that takes PIDConfig
                //       and return it here, similar to ParallelPIDController.
                throw std::runtime_error("PIDType::Velocity is not implemented yet");
        }

        // Defensive fallback: in case a new PIDType is added but not handled
        throw std::runtime_error("Unknown PIDType in makePIDController()");
    }

} // namespace framework::controller::pid
