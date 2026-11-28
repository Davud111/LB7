#pragma once
#include <stdexcept>
#include <string>
class IntegrationException : public std::runtime_error { public: using runtime_error::runtime_error; };
class InvalidIntervalException : public IntegrationException { public: InvalidIntervalException(): IntegrationException("Expected finite a < b") {} };
class InvalidAccuracyException : public IntegrationException { public: InvalidAccuracyException(): IntegrationException("Accuracy must be finite and positive") {} };
class InvalidPartitionException : public IntegrationException {
    int n_;
public: explicit InvalidPartitionException(int n): IntegrationException("Invalid partition count: " + std::to_string(n)), n_(n) {}
    int count() const noexcept { return n_; }
};
class NonFiniteValueException : public IntegrationException { public: using IntegrationException::IntegrationException; };
