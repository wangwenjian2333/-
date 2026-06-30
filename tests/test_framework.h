#ifndef TEST_FRAMEWORK_H
#define TEST_FRAMEWORK_H

#include <stdio.h>
#include <math.h>
#include <string.h>

static int _test_pass_count = 0;
static int _test_fail_count = 0;
static int _test_total_count = 0;

#define TEST(name) \
    static void test_##name(void); \
    static void run_test_##name(void) { \
        _test_total_count++; \
        printf("  TEST %-50s ", #name); \
        test_##name(); \
    } \
    static void test_##name(void)

#define ASSERT_INT_EQ(expected, actual) do { \
    int _e = (expected), _a = (actual); \
    if (_e != _a) { \
        printf("FAIL\n    %s:%d: expected %d, got %d\n", __FILE__, __LINE__, _e, _a); \
        _test_fail_count++; \
        return; \
    } \
} while(0)

#define ASSERT_FLOAT_EQ(expected, actual, eps) do { \
    float _e = (expected), _a = (actual); \
    if (fabs((double)_e - (double)_a) > (eps)) { \
        printf("FAIL\n    %s:%d: expected %.6f, got %.6f\n", __FILE__, __LINE__, (double)_e, (double)_a); \
        _test_fail_count++; \
        return; \
    } \
} while(0)

#define ASSERT_DOUBLE_EQ(expected, actual, eps) do { \
    double _e = (expected), _a = (actual); \
    if (fabs(_e - _a) > (eps)) { \
        printf("FAIL\n    %s:%d: expected %.10f, got %.10f\n", __FILE__, __LINE__, _e, _a); \
        _test_fail_count++; \
        return; \
    } \
} while(0)

#define ASSERT_STR_EQ(expected, actual) do { \
    const char *_e = (expected), *_a = (actual); \
    if (strcmp(_e, _a) != 0) { \
        printf("FAIL\n    %s:%d: expected \"%s\", got \"%s\"\n", __FILE__, __LINE__, _e, _a); \
        _test_fail_count++; \
        return; \
    } \
} while(0)

#define ASSERT_TRUE(cond) do { \
    if (!(cond)) { \
        printf("FAIL\n    %s:%d: expected true\n", __FILE__, __LINE__); \
        _test_fail_count++; \
        return; \
    } \
} while(0)

#define PASS() do { \
    printf("PASS\n"); \
    _test_pass_count++; \
} while(0)

#define RUN_TEST(name) run_test_##name()

#define TEST_REPORT() do { \
    printf("\n========================================\n"); \
    printf("Results: %d passed, %d failed, %d total\n", \
           _test_pass_count, _test_fail_count, _test_total_count); \
    printf("========================================\n"); \
} while(0)

#define TEST_EXIT_CODE() (_test_fail_count > 0 ? 1 : 0)

#endif /* TEST_FRAMEWORK_H */
