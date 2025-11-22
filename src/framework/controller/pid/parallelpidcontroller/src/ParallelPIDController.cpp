#include "framework/controller/pid/parallelpidcontroller/ParallelPIDController.h"
#include <algorithm> // std::clamp

namespace framework::controller::pid {

ParallelPIDController::ParallelPIDController(const PIDConfig& config)
    : m_kp(config.kp),
      m_ki(config.ki),
      m_kd(config.kd),
      m_integral(0.0),
      m_prevError(0.0),
      m_clamping(config.clamping),
      m_integralClamping(config.integralClamping),
      m_derivativeFilter(config.derivativeFilter)
{
}

double ParallelPIDController::getControllerOutput(double error, double dt)
{
    // Basic safety: avoid division by zero. Contract says dt > 0,
    // but we defensively handle bad input.
    if (dt <= 0.0) {
        return 0.0;
    }

    const double proportionalTerm = m_kp * error;

    m_integral += error * dt;

    if (m_integralClamping.enabled) {
        m_integral = std::clamp(
            m_integral,
            m_integralClamping.minIntegral,
            m_integralClamping.maxIntegral
        );
    }

    const double integralTerm = m_ki * m_integral;

    // Raw derivative (finite difference)
    double derivative = (error - m_prevError) / dt;
    m_prevError = error;

    // Optional low-pass filtering on derivative
    if (m_derivativeFilter.enabled && m_derivativeFilter.tau > 0.0) {
        const double alpha = dt / (m_derivativeFilter.tau + dt);

        if (!m_filterState.initialized) {
            // First-time initialization of filter state
            m_filterState.prevValue = derivative;
            m_filterState.initialized = true;
        }

        derivative = alpha * derivative +
                     (1.0 - alpha) * m_filterState.prevValue;

        m_filterState.prevValue = derivative;
    }

    const double derivativeTerm = m_kd * derivative;

    double controlOutput = proportionalTerm + integralTerm + derivativeTerm;

    if (m_clamping.enabled) {
        controlOutput = std::clamp(controlOutput, m_clamping.minOutput, m_clamping.maxOutput);
    }

    return controlOutput;
}

void ParallelPIDController::setGains(double kp, double ki, double kd)
{
    m_kp = kp;
    m_ki = ki;
    m_kd = kd;
}

void ParallelPIDController::reset()
{
    m_integral = 0.0;
    m_prevError = 0.0;

    m_filterState.prevValue = 0.0;
    m_filterState.initialized = false;
}

} // namespace framework::controller::pid
