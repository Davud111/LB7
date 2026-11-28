#include <gtest/gtest.h>
#include "IntegrationTask.h"
#include <limits>
namespace { double square(double x){return x*x;
} double constant(double){return 2;
} double badEndpoint(double x){return x==0?std::numeric_limits<double>::quiet_NaN():2;
} }
TEST(IntegrationTest, MethodsWithTolerance)
{
    EXPECT_NEAR(rectangle(square,0,1,1000),1.0/3,1e-6);
    EXPECT_NEAR(trapezoid(square,0,1,1000),1.0/3,1e-6);
    EXPECT_NEAR(simpson(square,0,1,1000),1.0/3,1e-12);
}
TEST(IntegrationTest, MinimumPartitions)
{
    EXPECT_NEAR(rectangle(constant,0,1,1),2,1e-12);
    EXPECT_NEAR(trapezoid(constant,0,1,1),2,1e-12);
    EXPECT_NEAR(simpson(constant,0,1,2),2,1e-12);
}
TEST(IntegrationTest, InvalidInterval)
{
    EXPECT_THROW(IntegrationTask(1,0,2),InvalidIntervalException);
    EXPECT_THROW(IntegrationTask(1,1,2),InvalidIntervalException);
}
TEST(IntegrationTest, InvalidPartitions)
{
    EXPECT_THROW(IntegrationTask(0,1,0),InvalidPartitionException);
    EXPECT_THROW(IntegrationTask(0,1,-2),InvalidPartitionException);
    EXPECT_THROW(IntegrationTask(0,1,1000002),InvalidPartitionException);
}
TEST(IntegrationTest, OddSimpson)
{
    EXPECT_THROW(simpson(square,0,1,3),InvalidPartitionException);
    EXPECT_THROW(IntegrationTask(0,1,3),InvalidPartitionException);
}
TEST(IntegrationTest, NonFinite)
{
    EXPECT_THROW(IntegrationTask(0,std::numeric_limits<double>::infinity(),2),NonFiniteValueException);
    EXPECT_THROW(IntegrationTask(std::numeric_limits<double>::quiet_NaN(),1,2),NonFiniteValueException);
    EXPECT_THROW(trapezoid(badEndpoint,0,1,2),NonFiniteValueException);
}
TEST(IntegrationTest, InvalidAccuracy)
{
    EXPECT_THROW(IntegrationTask(0,1,2,0),InvalidAccuracyException);
    EXPECT_THROW(IntegrationTask(0,1,2,std::numeric_limits<double>::infinity()),InvalidAccuracyException);
}
TEST(IntegrationTest, Overflow)
{
    EXPECT_THROW(rectangle([](double){return std::numeric_limits<double>::max();
},0,4,2),std::overflow_error);
    EXPECT_THROW(IntegrationTask(-std::numeric_limits<double>::max(),std::numeric_limits<double>::max(),2),std::overflow_error);
}
TEST(IntegrationTest, NullFunction)
{
    EXPECT_THROW(rectangle(nullptr,0,1,2),std::invalid_argument);
}
TEST(IntegrationTest, ErrorEstimate)
{
    EXPECT_NEAR(integrationError(0.3,0.4),0.1,1e-12);
}
TEST(IntegrationTaskTest, UncomputedResults)
{
    IntegrationTask t(0,1,2);
    EXPECT_FALSE(t.hasResults());
    EXPECT_THROW(t.results(),std::logic_error);
}
TEST(IntegrationTaskTest, InvalidParametersPreserveState)
{
    IntegrationTask t(0,1,100);
    t.computeAll(square);
    auto old=t.results();
    EXPECT_THROW(t.setParameters(1,0,4,1e-5),InvalidIntervalException);
    EXPECT_DOUBLE_EQ(t.a(),0);
    EXPECT_DOUBLE_EQ(t.b(),1);
    EXPECT_EQ(t.partitions(),100);
    EXPECT_DOUBLE_EQ(t.accuracy(),1e-6);
    ASSERT_TRUE(t.hasResults());
    EXPECT_DOUBLE_EQ(t.results().rectangle,old.rectangle);
    EXPECT_DOUBLE_EQ(t.results().trapezoid,old.trapezoid);
    EXPECT_DOUBLE_EQ(t.results().simpson,old.simpson);
}
TEST(IntegrationTaskTest, ComputePreservesState)
{
    IntegrationTask t(0,1,100);
    t.computeAll(square);
    auto old=t.results();
    EXPECT_THROW(t.computeAll(badEndpoint),NonFiniteValueException);
    ASSERT_TRUE(t.hasResults());
    auto now=t.results();
    EXPECT_DOUBLE_EQ(now.rectangle,old.rectangle);
    EXPECT_DOUBLE_EQ(now.trapezoid,old.trapezoid);
    EXPECT_DOUBLE_EQ(now.simpson,old.simpson);
    EXPECT_DOUBLE_EQ(t.a(),0);
    EXPECT_DOUBLE_EQ(t.b(),1);
    EXPECT_EQ(t.partitions(),100);
    EXPECT_DOUBLE_EQ(t.accuracy(),1e-6);
}
TEST(IntegrationTaskTest, FirstFailurePreservesEmptyState)
{
    IntegrationTask t(0,1,100);
    EXPECT_THROW(t.computeAll(badEndpoint),NonFiniteValueException);
    EXPECT_FALSE(t.hasResults());
}
TEST(IntegrationTaskTest, ValidParametersResetResults)
{
    IntegrationTask t(0,1,100);
    t.computeAll(square);
    t.setParameters(0,2,200,1e-5);
    EXPECT_FALSE(t.hasResults());
    t.computeAll(constant);
    EXPECT_NEAR(t.results().simpson,4,1e-12);
}
