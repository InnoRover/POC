#pragma once

/**
 * @file PIDTypes.h
 * @brief Defines common types and configuration structures for PID controllers.
 *
 * This file declares the `PIDType` enumeration used to select the PID
 * formulation (e.g., parallel or velocity form) and the `PIDConfig` structure,
 * which encapsulates the configuration parameters ("knobs") for PID controllers.
 *
 * These types are shared by all PID-related classes in the framework.
 *
 * @author
 *   Diogo B. Silva
 */

namespace framework::controller::pid {

    /**
     * @enum PIDType
     * @brief Enumerates the different forms of PID controller implementations.
     *
     * This enumeration is used to indicate which mathematical form of PID
     * controller should be instantiated. It can be extended as more forms
     * are implemented.
     */
    enum class PIDType {
        Parallel, ///< Standard parallel (ideal) PID form.
        Velocity, ///< Incremental / velocity form PID.
    };

    /**
     * @struct ClampingConfig
     * @brief Configuration for output clamping (output saturation).
     *
     * When enabled, the controller output is restricted to a fixed range.
     */
    struct ClampingConfig {
        bool enabled = false;
        double minOutput = 0.0;
        double maxOutput = 0.0;
    };

    /**
     * @struct IntegralClampingConfig
     * @brief Configuration for integral clamping (simple anti-windup).
     *
     * When enabled, the integral accumulator is limited to a fixed range.
     */
    struct IntegralClampingConfig {
        bool enabled = false;
        double minIntegral = 0.0;
        double maxIntegral = 0.0;
    };

    /**
     * @struct DerivativeFilterConfig
     * @brief Configuration for derivative low-pass filtering.
     *
     * A first-order low-pass filter is applied to the raw derivative term
     * when this option is enabled.
     */
    struct DerivativeFilterConfig {
        bool enabled = false;

        /**
         * @brief Filter time constant (seconds).
         *
         * Larger values produce a smoother derivative but slower response.
         */
        double tau = 0.0;
    };

    /**
     * @struct DerivativeFilterState
     * @brief Holds the runtime state for the derivative low-pass filter.
     *
     * Used internally by PID controllers when derivative filtering is enabled.
     * Stores the previously filtered derivative value and an initialization flag.
     */
    struct DerivativeFilterState {
        /// Previously filtered derivative value.
        double prevValue = 0.0;

        /// True if `prevValue` has been initialized.
        bool initialized = false;
    };

    /**
     * @struct PIDConfig
     * @brief Configuration parameters for constructing a PID controller.
     *
     * The `PIDConfig` structure aggregates all tunable parameters required to
     * construct and configure a PID controller instance. It is typically produced
     * by a builder or filled manually, and then passed to a factory function.
     *
     * @note
     * Not all fields are necessarily used by all PID implementations. For example,
     * a basic PID controller without derivative filtering may ignore
     * `useDerivativeFiltering` and `derivativeTau`.
     */
    struct PIDConfig {
        /// Desired PID formulation.
        PIDType type = PIDType::Parallel;
        /// Proportional gain.
        double kp{};
        /// Integral gain.
        double ki{};
        /// Derivative gain.
        double kd{};

        /// Output clamping configuration.
        ClampingConfig clamping{};

        /// Integral clamping configuration.
        IntegralClampingConfig integralClamping{};

        /// Derivative filtering configuration.
        DerivativeFilterConfig derivativeFilter{};
    };

} // namespace framework::controller::pid
