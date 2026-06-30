#include "test_framework.h"
#include "../src/calculator.h"

/* ===== V0: simple two-digit addition ===== */

TEST(v0_basic_add)
{
    ASSERT_INT_EQ(7, calc_v0_add("3+4"));
    PASS();
}

TEST(v0_zero_add)
{
    ASSERT_INT_EQ(0, calc_v0_add("0+0"));
    PASS();
}

TEST(v0_nine_plus_nine)
{
    ASSERT_INT_EQ(18, calc_v0_add("9+9"));
    PASS();
}

TEST(v0_null_input)
{
    ASSERT_INT_EQ(0, calc_v0_add(NULL));
    PASS();
}

/* ===== V1: addition/subtraction chain ===== */

TEST(v1_single_add)
{
    ASSERT_INT_EQ(3, calc_v1_add_sub("1+2"));
    PASS();
}

TEST(v1_chain_add_sub)
{
    /* 1+2+2+1+2+5+4-1-3+4-8 = 9 */
    ASSERT_INT_EQ(9, calc_v1_add_sub("1+2+2+1+2+5+4-1-3+4-8"));
    PASS();
}

TEST(v1_all_subtraction)
{
    /* 9-1-2-3 = 3 */
    ASSERT_INT_EQ(3, calc_v1_add_sub("9-1-2-3"));
    PASS();
}

TEST(v1_single_digit)
{
    ASSERT_INT_EQ(5, calc_v1_add_sub("5"));
    PASS();
}

TEST(v1_null_input)
{
    ASSERT_INT_EQ(0, calc_v1_add_sub(NULL));
    PASS();
}

/* ===== V2: multiplication/division chain ===== */

TEST(v2_simple_mul)
{
    /* 2*3 = 6 */
    ASSERT_INT_EQ(6, calc_v2_mul_div("2*3"));
    PASS();
}

TEST(v2_chain)
{
    /* 2*2/4*1/1*2*3/2 = ((((((2*2)/4)*1)/1)*2)*3)/2 = 3 */
    ASSERT_INT_EQ(3, calc_v2_mul_div("2*2/4*1/1*2*3/2"));
    PASS();
}

TEST(v2_division)
{
    /* 8/2/2 = 2 */
    ASSERT_INT_EQ(2, calc_v2_mul_div("8/2/2"));
    PASS();
}

TEST(v2_single_digit)
{
    ASSERT_INT_EQ(7, calc_v2_mul_div("7"));
    PASS();
}

TEST(v2_null_input)
{
    ASSERT_INT_EQ(0, calc_v2_mul_div(NULL));
    PASS();
}

/* ===== V3: operator precedence (single digit) ===== */

TEST(v3_basic_precedence)
{
    /* 2+2*3+2/2-1 = 2+6+1-1 = 8 */
    ASSERT_FLOAT_EQ(8.0f, calc_v3_precedence("2+2*3+2/2-1"), 0.01f);
    PASS();
}

TEST(v3_add_only)
{
    /* 3+4 = 7 (no precedence issue) */
    ASSERT_FLOAT_EQ(7.0f, calc_v3_precedence("3+4"), 0.01f);
    PASS();
}

TEST(v3_sub_with_mul)
{
    /* 9-2*3 = 9-6 = 3 */
    ASSERT_FLOAT_EQ(3.0f, calc_v3_precedence("9-2*3"), 0.01f);
    PASS();
}

TEST(v3_null_input)
{
    ASSERT_FLOAT_EQ(0.0f, calc_v3_precedence(NULL), 0.01f);
    PASS();
}

/* ===== V4 getOperand ===== */

TEST(v4_get_operand_integer)
{
    const char *s = "123+";
    double val = 0.0;
    int ret = calc_get_operand(&s, &val);
    ASSERT_INT_EQ(0, ret);
    ASSERT_DOUBLE_EQ(123.0, val, 0.0001);
    ASSERT_TRUE(*s == '+');
    PASS();
}

TEST(v4_get_operand_decimal)
{
    const char *s = "2.5*";
    double val = 0.0;
    int ret = calc_get_operand(&s, &val);
    ASSERT_INT_EQ(0, ret);
    ASSERT_DOUBLE_EQ(2.5, val, 0.0001);
    ASSERT_TRUE(*s == '*');
    PASS();
}

TEST(v4_get_operand_end_of_string)
{
    const char *s = "42";
    double val = 0.0;
    int ret = calc_get_operand(&s, &val);
    ASSERT_INT_EQ(0, ret);
    ASSERT_DOUBLE_EQ(42.0, val, 0.0001);
    ASSERT_TRUE(*s == '\0');
    PASS();
}

TEST(v4_get_operand_null)
{
    ASSERT_INT_EQ(-1, calc_get_operand(NULL, NULL));
    PASS();
}

TEST(v4_get_operand_not_number)
{
    const char *s = "+5";
    double val = 0.0;
    int ret = calc_get_operand(&s, &val);
    ASSERT_INT_EQ(-1, ret);
    PASS();
}

/* ===== V4 full expression evaluation ===== */

TEST(v4_simple_expression)
{
    /* 1+2 = 3 */
    ASSERT_DOUBLE_EQ(3.0, calc_v4_evaluate("1+2"), 0.0001);
    PASS();
}

TEST(v4_expression_with_precedence)
{
    /* 1-2.5*4+10.2/5.1 = 1-10+2 = -7 */
    ASSERT_DOUBLE_EQ(-7.0, calc_v4_evaluate("1-2.5*4+10.2/5.1"), 0.0001);
    PASS();
}

TEST(v4_multiplication_only)
{
    /* 3*4 = 12 */
    ASSERT_DOUBLE_EQ(12.0, calc_v4_evaluate("3*4"), 0.0001);
    PASS();
}

TEST(v4_division_only)
{
    /* 10/2 = 5 */
    ASSERT_DOUBLE_EQ(5.0, calc_v4_evaluate("10/2"), 0.0001);
    PASS();
}

TEST(v4_complex_expression)
{
    /* 2.5+3.5*2-1 = 2.5+7-1 = 8.5 */
    ASSERT_DOUBLE_EQ(8.5, calc_v4_evaluate("2.5+3.5*2-1"), 0.0001);
    PASS();
}

TEST(v4_single_number)
{
    ASSERT_DOUBLE_EQ(42.0, calc_v4_evaluate("42"), 0.0001);
    PASS();
}

TEST(v4_null_input)
{
    ASSERT_DOUBLE_EQ(0.0, calc_v4_evaluate(NULL), 0.0001);
    PASS();
}

TEST(v4_decimal_division)
{
    /* 10.5/3.5 = 3 */
    ASSERT_DOUBLE_EQ(3.0, calc_v4_evaluate("10.5/3.5"), 0.0001);
    PASS();
}

TEST(v4_chained_operations)
{
    /* 1+2+3+4 = 10 */
    ASSERT_DOUBLE_EQ(10.0, calc_v4_evaluate("1+2+3+4"), 0.0001);
    PASS();
}

TEST(v4_all_subtraction)
{
    /* 10-3-2-1 = 4 */
    ASSERT_DOUBLE_EQ(4.0, calc_v4_evaluate("10-3-2-1"), 0.0001);
    PASS();
}

int main(void)
{
    printf("=== Calculator Tests ===\n\n");

    printf("[V0 - Simple Addition]\n");
    RUN_TEST(v0_basic_add);
    RUN_TEST(v0_zero_add);
    RUN_TEST(v0_nine_plus_nine);
    RUN_TEST(v0_null_input);

    printf("\n[V1 - Addition/Subtraction Chain]\n");
    RUN_TEST(v1_single_add);
    RUN_TEST(v1_chain_add_sub);
    RUN_TEST(v1_all_subtraction);
    RUN_TEST(v1_single_digit);
    RUN_TEST(v1_null_input);

    printf("\n[V2 - Multiplication/Division Chain]\n");
    RUN_TEST(v2_simple_mul);
    RUN_TEST(v2_chain);
    RUN_TEST(v2_division);
    RUN_TEST(v2_single_digit);
    RUN_TEST(v2_null_input);

    printf("\n[V3 - Operator Precedence]\n");
    RUN_TEST(v3_basic_precedence);
    RUN_TEST(v3_add_only);
    RUN_TEST(v3_sub_with_mul);
    RUN_TEST(v3_null_input);

    printf("\n[V4 - getOperand]\n");
    RUN_TEST(v4_get_operand_integer);
    RUN_TEST(v4_get_operand_decimal);
    RUN_TEST(v4_get_operand_end_of_string);
    RUN_TEST(v4_get_operand_null);
    RUN_TEST(v4_get_operand_not_number);

    printf("\n[V4 - Full Expression Evaluation]\n");
    RUN_TEST(v4_simple_expression);
    RUN_TEST(v4_expression_with_precedence);
    RUN_TEST(v4_multiplication_only);
    RUN_TEST(v4_division_only);
    RUN_TEST(v4_complex_expression);
    RUN_TEST(v4_single_number);
    RUN_TEST(v4_null_input);
    RUN_TEST(v4_decimal_division);
    RUN_TEST(v4_chained_operations);
    RUN_TEST(v4_all_subtraction);

    TEST_REPORT();
    return TEST_EXIT_CODE();
}
