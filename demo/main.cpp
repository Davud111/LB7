#include "IntegrationTask.h"
#include "ScopeLogger.h"
#include <iostream>
#include <iomanip>
#include <limits>
#include <cmath>
double square(double x){return x*x;}
double badEndpoint(double x){return x==0?std::numeric_limits<double>::quiet_NaN():2;}
void level3(){ ScopeLogger log("level3"); IntegrationTask t(0,1,100); t.computeAll(badEndpoint); }
void level2(){ ScopeLogger log("level2"); try {level3();} catch(const IntegrationException& e){std::cout<<"[level2] "<<e.what()<<"; rethrow\n"; throw;} }
void level1(){ ScopeLogger log("level1"); level2(); }
template<class F> void scenario(const char* name,F f){std::cout<<name<<": ";try{f();std::cout<<"unexpected success\n";}catch(const InvalidPartitionException& e){std::cout<<e.what()<<" (n="<<e.count()<<")\n";}catch(const IntegrationException& e){std::cout<<e.what()<<'\n';}catch(const std::exception& e){std::cout<<e.what()<<'\n';}}
int main(){
 std::cout<<std::fixed<<std::setprecision(9)<<"=== Normal calculation ===\n";
 IntegrationTask t(0,1,1000); t.computeAll(square); auto r=t.results();
 std::cout<<"Rectangle: "<<r.rectangle<<"\nTrapezoid: "<<r.trapezoid<<"\nSimpson: "<<r.simpson<<"\nTolerance: "<<t.accuracy()<<"\nSimpson within tolerance: "<<(std::abs(r.simpson-1.0/3)<=t.accuracy()?"YES":"NO")<<'\n';
 std::cout<<"\n=== Error scenarios ===\n";
 scenario("Reversed interval",[]{IntegrationTask x(1,0,100);});
 scenario("Zero partitions",[]{IntegrationTask x(0,1,0);});
 scenario("Odd Simpson partitions",[]{simpson(square,0,1,3);});
 scenario("NaN boundary",[]{IntegrationTask x(std::numeric_limits<double>::quiet_NaN(),1,100);});
 scenario("Invalid accuracy",[]{IntegrationTask x(0,1,100,0);});
 scenario("Overflow",[]{rectangle([](double){return std::numeric_limits<double>::max();},0,4,2);});
 scenario("Null function",[&]{t.computeAll(nullptr);});
 scenario("Uncomputed results",[]{IntegrationTask x(0,1,100); x.results();});
 std::cout<<"\n=== Strong guarantee ===\n";
 scenario("Failure after rectangle",[&]{t.computeAll(badEndpoint);}); auto after=t.results();
 std::cout<<"State preserved: "<<(after.rectangle==r.rectangle&&after.trapezoid==r.trapezoid&&after.simpson==r.simpson?"YES":"NO")<<'\n';
 std::cout<<"\n=== RAII and stack unwinding ===\n";
 try{level1();}catch(const NonFiniteValueException& e){std::cout<<"[main] Specific exception: "<<e.what()<<'\n';}catch(const IntegrationException& e){std::cout<<e.what()<<'\n';}catch(const std::exception& e){std::cout<<e.what()<<'\n';}
 std::cout<<"Program finished normally\n";
}
