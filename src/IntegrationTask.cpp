#include "IntegrationTask.h"
#include <cmath>
#include <stdexcept>
namespace {
void validate(double a,double b,int n) {
    if (!std::isfinite(a)||!std::isfinite(b)) throw NonFiniteValueException("Non-finite boundary");
    if (!(a<b)) throw InvalidIntervalException();
    if(n<=0 || n>1000000) throw InvalidPartitionException(n);
    if(!std::isfinite(b-a)) throw std::overflow_error("Interval width overflow");
    if((b-a)/n==0) throw std::underflow_error("Step underflow");
}
double checked(double v) { if(!std::isfinite(v)) throw std::overflow_error("Integration result overflow"); return v; }
double value(MathFunction f,double x) { double y=f(x); if(!std::isfinite(y)) throw NonFiniteValueException("Function returned NaN/Inf"); return y; }
void checkFunction(MathFunction f) { if(!f) throw std::invalid_argument("Null function"); }
}
double rectangle(MathFunction f,double a,double b,int n) {
    validate(a,b,n); checkFunction(f); double h=(b-a)/n, s=0;
    for(int i=0;i<n;++i) s=checked(s+checked(value(f,a+(i+0.5)*h)*h));
    return s;
}
double trapezoid(MathFunction f,double a,double b,int n) {
    validate(a,b,n); checkFunction(f); double h=(b-a)/n, s=0;
    for(int i=0;i<=n;++i) s=checked(s+checked(value(f,i==n?b:a+i*h)*(i==0||i==n?h/2:h)));
    return s;
}
double simpson(MathFunction f,double a,double b,int n) {
    validate(a,b,n); checkFunction(f); if(n%2) throw InvalidPartitionException(n);
    double h=(b-a)/n, s=0;
    for(int i=0;i<=n;++i) { int w=(i==0||i==n)?1:(i%2?4:2); s=checked(s+checked(value(f,i==n?b:a+i*h)*(h/3*w))); }
    return s;
}
double integrationError(double coarse,double fine) {
    if(!std::isfinite(coarse)||!std::isfinite(fine)) throw NonFiniteValueException("Non-finite estimate");
    return std::abs(checked(fine-coarse));
}
IntegrationTask::IntegrationTask(double a,double b,int n,double accuracy) { setParameters(a,b,n,accuracy); }
void IntegrationTask::setParameters(double a,double b,int n,double accuracy) {
    validate(a,b,n); if(n%2) throw InvalidPartitionException(n);
    if(!std::isfinite(accuracy)||accuracy<=0) throw InvalidAccuracyException();
    a_=a; b_=b; n_=n; accuracy_=accuracy; results_.reset();
}
void IntegrationTask::computeAll(MathFunction f) {
#ifdef LR7_INJECT_BUG
    results_=IntegrationResults{rectangle(f,a_,b_,n_),0,0}; // deliberate premature commit
    results_->trapezoid=trapezoid(f,a_,b_,n_);
    results_->simpson=simpson(f,a_,b_,n_);
#else
    const IntegrationResults next{rectangle(f,a_,b_,n_), trapezoid(f,a_,b_,n_), simpson(f,a_,b_,n_)};
    results_=next;
#endif
}
IntegrationResults IntegrationTask::results() const { if(!results_) throw std::logic_error("Results not computed"); return *results_; }
