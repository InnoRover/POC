#pragma once

/**
 * @file ParallelPIDController.h
 * @brief Declares the `ParallelPIDController` class implementing the standard
 *        parallel PID control law.
 *
 * This file defines a concrete PID controller implementation based on the
 * parallel (ideal) form:
 *
 *   u = Kp * e + Ki * ∫ e dt + Kd * de/dt
 *
 * The controller can be configured.
 * The configuration is provided via `PIDConfig`.
 *
 * @author
 *   Diogo B. Silva
 */

#include "framework/controller/pid/IPIDController.h"
#include "framework/controller/pid/types/PIDTypes.h"

namespace framework::controller::pid{

/**
 * @class ParallelPIDController
 * @brief Standard parallel-form PID controller implementation.
 *
 * This class implements the commonly used “parallel” PID formulation:
 *
 *   u = Kp * error
 *     + Ki * integral(error)
 *     + Kd * derivative(error)
 *
 * Internal state includes:
 * - integral accumulator
 * - previous error (for derivative computation)
 * - optional derivative filter memory
 *
 * Output clamping, integral clamping, and derivative filtering behavior are
 * controlled via `PIDConfig` at construction time.
 */
class ParallelPIDController final : public IPIDController {
public:

    /**
     * @brief Constructs a parallel PID controller from the given configuration.
     *
     * @param config PID configuration, including gains and optional features
     *               such as clamping and derivative filtering.
     */
    explicit ParallelPIDController(const PIDConfig& config);

    /// @copydoc IPIDController::getControllerOutput(double,double)
    [[nodiscard]] double getControllerOutput(double error, double dt) override;

    /// @copydoc IPIDController::setGains(double,double,double)
    void setGains(double kp, double ki, double kd) override;

    /// @copydoc IPIDController::reset()
    void reset() override;

    /// @copydoc IPIDController::getKp() const
    [[nodiscard]] double getKp() const override { return m_kp; }

    /// @copydoc IPIDController::getKi() const
    [[nodiscard]] double getKi() const override { return m_ki; }

    /// @copydoc IPIDController::getKd() const
    [[nodiscard]] double getKd() const override { return m_kd; }

private:
    //Core PID gains
    double m_kp;         ///< Proportional gain.
    double m_ki;         ///< Integral gain.
    double m_kd;         ///< Derivative gain.

    // Internal state
    double m_integral;   ///< Accumulated integral state.
    double m_prevError;  ///< Previous error for derivative computation.

    /**
     * @brief Output clamping settings (min/max saturation).
     */
    ClampingConfig m_clamping;

    /**
     * @brief Integral clamping (anti-windup) settings.
     */
    IntegralClampingConfig m_integralClamping;

    /**
     * @brief Derivative filtering settings (low-pass filter parameters).
     */
    DerivativeFilterConfig m_derivativeFilter;

    /**
     * @brief Internal state used by the derivative low-pass filter.
     */
    DerivativeFilterState m_filterState;
};
} // namespace framework::controller::pid
