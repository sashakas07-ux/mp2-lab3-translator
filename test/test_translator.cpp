#include <gtest/gtest.h>
#include <stdexcept>
#include "translator.h"

TEST(TranslatorTest, BasicPrecedenceAndPostfix) {
translator t("3 + 4 * 2 / (1 - 5)");
EXPECT_EQ(t.getInfix(), "3 + 4 * 2 / (1 - 5)");
EXPECT_EQ(t.getPostfix(), "3 4 2 * 1 5 - / +");
EXPECT_DOUBLE_EQ(t.calculate(), 1.0);
}

TEST(TranslatorTest, LeftAssociativity) {
EXPECT_DOUBLE_EQ(translator("10 - 3 - 2").calculate(), 5.0);
EXPECT_DOUBLE_EQ(translator("20 / 4 / 2").calculate(), 2.5);
}

TEST(TranslatorTest, ParenthesesAndFloats) {
translator t("(1.5 + 2.5) * 2.5");
EXPECT_DOUBLE_EQ(t.calculate(), 10.0);
EXPECT_NEAR(translator("(0.1 + 0.2) * 10").calculate(), 3.0, 1e-9);
EXPECT_DOUBLE_EQ(translator(".5 + .5").calculate(), 1.0);
}

TEST(TranslatorTest, UnaryMinus) {
translator t1("-3 + 4");
EXPECT_EQ(t1.getPostfix(), "3 ~ 4 +");
EXPECT_DOUBLE_EQ(t1.calculate(), 1.0);

EXPECT_DOUBLE_EQ(translator("-(2 + 3) * 4").calculate(), -20.0);
EXPECT_DOUBLE_EQ(translator("-(-5)").calculate(), 5.0);
EXPECT_DOUBLE_EQ(translator("2 + (-3) * (-4)").calculate(), 14.0);
}

TEST(TranslatorTest, VariablesAndMultipleEvaluations) {
translator t("x * (y + x) - z");
EXPECT_EQ(t.getPostfix(), "x y x + * z -");

Vector<std::string> vars = t.getVariables();
ASSERT_EQ(vars.size(), 3u);
EXPECT_EQ(vars[0], "x");
EXPECT_EQ(vars[1], "y");
EXPECT_EQ(vars[2], "z");

EXPECT_DOUBLE_EQ(t.calculate({{"x", 2.0}, {"y", 3.0}, {"z", 1.0}}), 9.0);
EXPECT_DOUBLE_EQ(t.calculate({{"x", 5.0}, {"y", 1.0}, {"z", 4.0}}), 26.0);
EXPECT_THROW(t.calculate({{"x", 2.0}}), std::invalid_argument);
}

TEST(TranslatorTest, InvalidSyntaxThrows) {
EXPECT_THROW(translator(""), std::invalid_argument);
EXPECT_THROW(translator("   "), std::invalid_argument);
EXPECT_THROW(translator("()"), std::invalid_argument);
EXPECT_THROW(translator("(2 + 3"), std::invalid_argument);
EXPECT_THROW(translator("2 + 3)"), std::invalid_argument);
EXPECT_THROW(translator("2 +"), std::invalid_argument);
EXPECT_THROW(translator("* 2"), std::invalid_argument);
EXPECT_THROW(translator("2 + * 3"), std::invalid_argument);
EXPECT_THROW(translator("2 + + 3"), std::invalid_argument);
EXPECT_THROW(translator("2 3"), std::invalid_argument);
EXPECT_THROW(translator("2(3)"), std::invalid_argument);
EXPECT_THROW(translator("1.2.3"), std::invalid_argument);
EXPECT_THROW(translator("."), std::invalid_argument);
EXPECT_THROW(translator("2 & 3"), std::invalid_argument);
}

TEST(TranslatorTest, DivisionByZeroThrows) {
translator t("10 / (5 - 5)");
EXPECT_THROW(t.calculate(), std::runtime_error);
}

TEST(TranslatorTest, SetExpressionPreservesPreviousOnError) {
translator t("2 + 3");
EXPECT_THROW(t.setExpression("2 +"), std::invalid_argument);
EXPECT_EQ(t.getInfix(), "2 + 3");
EXPECT_DOUBLE_EQ(t.calculate(), 5.0);
}