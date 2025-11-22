#pragma once

/**
 * @file PIDFactory.h
 * @brief Declares factory functions for creating PID controllers from PIDConfig.
 *
 * This file provides a convenience function `makePIDController()` that selects
 * the appropriate concrete PID implementation based on the `PIDType` stored
 * in a `PIDConfig` instance.
 *
 * @author
 *   Diogo B. Silva
 */

#include <memory>
#include "framework/controller/pid/IPIDController.h"
#include "framework/controller/pid/types/PIDTypes.h"

namespace framework::controller::pid {

    /**
     * @brief Creates a PID controller instance based on the given configuration.
     *
     * The concrete type is selected using `config.type`. For example:
     * - `PIDType::Parallel` -> creates a `ParallelPIDController`
     *
     * @param config PID configuration describing gains and optional features.
     *
     * @return A `std::unique_ptr<IPIDController>` pointing to the created controller.
     *
     * @throws std::runtime_error If the requested PID type is not supported.
     */
    [[nodiscard]] std::unique_ptr<IPIDController> makePIDController(const PIDConfig& config);

} // namespace framework::controller::pid
