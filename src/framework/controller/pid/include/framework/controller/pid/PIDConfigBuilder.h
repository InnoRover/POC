#pragma once

/**
 * @file PIDConfigBuilder.h
 * @brief Declares the `PIDConfigBuilder` helper for constructing PIDConfig objects.
 *
 * This file defines a small builder class that provides a fluent API for
 * configuring PID parameters and optional features such as output clamping,
 * integral clamping, and derivative filtering.
 *
 * The resulting `PIDConfig` can be passed to factories (e.g. `makePIDController`)
 * or directly to concrete controller constructors.
 *
 * @author
 *   Diogo B. Silva
 */

#include "types/PIDTypes.h"

namespace framework::controller::pid {

/**
 * @class PIDConfigBuilder
 * @brief Fluent builder for constructing `PIDConfig` instances.
 *
 * Example usage:
 * @code
 * using namespace framework::controller::pid;
 *
 * PIDConfig config = PIDConfigBuilder(1.0, 2.0, 3.0, PIDType::Parallel)
 *                        .withOutputClamping(-1.0, 1.0)
 *                        .withIntegralClamping(-10.0, 10.0)
 *                        .withDerivativeFiltering(0.01)
 *                        .build();
 * @endcode
 */
class PIDConfigBuilder {
public:
    /**
     * @brief Constructs a builder with the given PID gains and type.
     *
     * @param kp   Proportional gain.
     * @param ki   Integral gain.
     * @param kd   Derivative gain.
     * @param type PID formulation (e.g. parallel, velocity). Defaults to
     *             PIDType::Parallel if not specified.
     */
    PIDConfigBuilder(double kp,
                     double ki,
                     double kd,
                     PIDType type = PIDType::Parallel)
    {
        m_cfg.type = type;
        m_cfg.kp = kp;
        m_cfg.ki = ki;
        m_cfg.kd = kd;
    }

    /**
     * @brief Enables output clamping with the given bounds.
     *
     * @param minOutput Minimum allowed controller output.
     * @param maxOutput Maximum allowed controller output.
     * @return Reference to this builder (for chaining).
     */
    PIDConfigBuilder& withOutputClamping(double minOutput, double maxOutput) {
        m_cfg.clamping.enabled = true;
        m_cfg.clamping.minOutput = minOutput;
        m_cfg.clamping.maxOutput = maxOutput;
        return *this;
    }

    /**
     * @brief Enables integral clamping (anti-windup) with the given bounds.
     *
     * @param minIntegral Minimum allowed integral accumulator value.
     * @param maxIntegral Maximum allowed integral accumulator value.
     * @return Reference to this builder (for chaining).
     */
    PIDConfigBuilder& withIntegralClamping(double minIntegral, double maxIntegral) {
        m_cfg.integralClamping.enabled = true;
        m_cfg.integralClamping.minIntegral = minIntegral;
        m_cfg.integralClamping.maxIntegral = maxIntegral;
        return *this;
    }

    /**
     * @brief Enables derivative low-pass filtering with the given time constant.
     *
     * @param tau Filter time constant in seconds.
     * @return Reference to this builder (for chaining).
     */
    PIDConfigBuilder& withDerivativeFiltering(double tau) {
        m_cfg.derivativeFilter.enabled = true;
        m_cfg.derivativeFilter.tau = tau;
        return *this;
    }

    /**
     * @brief Builds and returns the configured `PIDConfig` instance.
     *
     * @return A fully configured `PIDConfig` value.
     */
    [[nodiscard]] PIDConfig build() const {
        return m_cfg;
    }

private:
    /// Aggregated PID configuration being built.
    PIDConfig m_cfg;
};

} // namespace framework::controller::pid
