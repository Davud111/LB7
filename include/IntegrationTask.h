#pragma once
#include "IntegrationExceptions.h"
#include <optional>
using MathFunction = double (*)(double);
struct IntegrationResults { double rectangle, trapezoid, simpson; };
double rectangle(MathFunction f, double a, double b, int n);
double trapezoid(MathFunction f, double a, double b, int n);
double simpson(MathFunction f, double a, double b, int n);
double integrationError(double coarse, double fine);
class IntegrationTask {
    double a_, b_, accuracy_; int n_;
    std::optional<IntegrationResults> results_;
public:
    IntegrationTask(double a, double b, int n, double accuracy=1e-6);
    // Strong guarantee: validate before commit.
    void setParameters(double a, double b, int n, double accuracy);
    // Strong guarantee: compute all three before commit.
    void computeAll(MathFunction f);
    double a() const noexcept { return a_; }
    double b() const noexcept { return b_; }
    int partitions() const noexcept { return n_; }
    double accuracy() const noexcept { return accuracy_; }
    bool hasResults() const noexcept { return results_.has_value(); }
    IntegrationResults results() const;
};
