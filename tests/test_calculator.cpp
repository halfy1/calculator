#include <gtest/gtest.h>
#include "PluginManager.h"
#include "ExpressionParser.h"

using namespace calculator;

class PluginManagerTest : public ::testing::Test {
protected:
    PluginManager pluginMgr;
};

TEST_F(PluginManagerTest, LoadPlugins) {
    EXPECT_TRUE(pluginMgr.load("./plugins"));
}

TEST_F(PluginManagerTest, HasUnaryFunction) {
    pluginMgr.load("./plugins");
    EXPECT_TRUE(pluginMgr.hasUnaryFunction("sin"));
    EXPECT_TRUE(pluginMgr.hasUnaryFunction("cos"));
    EXPECT_TRUE(pluginMgr.hasUnaryFunction("sqrt"));
    EXPECT_TRUE(pluginMgr.hasUnaryFunction("ln"));
    EXPECT_FALSE(pluginMgr.hasUnaryFunction("unknown"));
}

TEST_F(PluginManagerTest, HasBinaryFunction) {
    pluginMgr.load("./plugins");
    EXPECT_TRUE(pluginMgr.hasBinaryFunction("+"));
    EXPECT_TRUE(pluginMgr.hasBinaryFunction("-"));
    EXPECT_TRUE(pluginMgr.hasBinaryFunction("*"));
    EXPECT_TRUE(pluginMgr.hasBinaryFunction("/"));
    EXPECT_TRUE(pluginMgr.hasBinaryFunction("^"));
}

TEST_F(PluginManagerTest, CallUnaryFunction) {
    pluginMgr.load("./plugins");
    EXPECT_NEAR(pluginMgr.callUnary("sqrt", 16.0), 4.0, 0.01);
    EXPECT_NEAR(pluginMgr.callUnary("abs", -5.0), 5.0, 0.01);
}

TEST_F(PluginManagerTest, CallBinaryFunction) {
    pluginMgr.load("./plugins");
    EXPECT_NEAR(pluginMgr.callBinary("+", 10.0, 20.0), 30.0, 0.01);
    EXPECT_NEAR(pluginMgr.callBinary("*", 5.0, 4.0), 20.0, 0.01);
}

TEST_F(PluginManagerTest, CallUnknownFunction) {
    pluginMgr.load("./plugins");
    EXPECT_THROW(pluginMgr.callUnary("unknown", 10.0), std::runtime_error);
}

TEST_F(PluginManagerTest, LoadNonExistentDirectory) {
    EXPECT_FALSE(pluginMgr.load("./non_existent"));
}

TEST(IntegrationTest, CompleteCalculation) {
    PluginManager pm;
    pm.load("./plugins");
    ExpressionParser parser(&pm);
    
    EXPECT_DOUBLE_EQ(parser.parse("16 + 4 * (3 - 1)"), 24.0);
    EXPECT_NEAR(parser.parse("2^4 + sin(90)"), 17.0, 0.01);
    EXPECT_NEAR(parser.parse("sqrt(16) + abs(-5)"), 9.0, 0.01);
}