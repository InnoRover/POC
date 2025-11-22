#pragma once

/**
 * @file IPIDController.h
 * @brief Declares the abstract interface for PID controller implementations.
 *
 * This file defines the `framework::controller::pid::IPIDController` interface.
 * It represents the contract that all PID-style controllers in the framework
 * must fulfill. Concrete implementations (parallel, velocity, etc.) derive from
 * this interface.
 *
 * @author
 *   Diogo B. Silva
 */

/// @namespace framework::controller::pid
/// @brief Contains PID-specific controller interfaces and implementations.
namespace framework::controller::pid {

    /**
     * @class IPIDController
     * @brief Abstract interface for all PID controller implementations.
     *
     * The `IPIDController` interface defines the contract that all PID controllers
     * must fulfill: given an error and a time step, compute a control effort based
     * on proportional, integral, and derivative action.
     *
     * This interface does **not** attempt to represent every possible controller
     * type, only PID-style controllers.
     */
    class IPIDController {
    public:
        /**
         * @brief Virtual destructor for polymorphic cleanup.
         */
        virtual ~IPIDController() = default;

        /**
         * @brief Computes the PID controller output for the given error and time step.
         *
         * This method updates the internal PID state (integral, derivative, etc.)
         * and returns the corresponding control effort.
         *
         * @param error The current control error (setpoint - measurement).
         * @param dt    Time step since the last call, in seconds.
         *
         * @return The control effort computed by the PID controller.
         *
         * @warning The caller is responsible for ensuring that `dt > 0`. Passing
         *          zero may lead to division-by-zero in the derivative term.
         */
        [[nodiscard]] virtual double getControllerOutput(double error, double dt) = 0;

        /**
         * @brief Sets the PID gains.
         *
         * @param kp Proportional gain.
         * @param ki Integral gain.
         * @param kd Derivative gain.
         */
        virtual void setGains(double kp, double ki, double kd) = 0;

        /**
         * @brief Resets the internal state of the controller.
         *
         * This should clear any stored integral term, previous error, and any
         * other internal state used by the implementation.
         */
        virtual void reset() = 0;

        /**
        * @brief Returns the current proportional gain.
        */
        [[nodiscard]] virtual double getKp() const = 0;

        /**
        * @brief Returns the current integral gain.
        */
        [[nodiscard]] virtual double getKi() const = 0;

        /**
         * @brief Returns the current derivative gain.
         */
        [[nodiscard]] virtual double getKd() const = 0;
    };
} // namespace framework::controller::pid
