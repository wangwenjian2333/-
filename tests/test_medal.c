#include "test_framework.h"
#include "../src/medal.h"
#include <string.h>

static void fill_medal(Medal *m, const char *nation, int gold, int silver, int bronze, int total)
{
    strncpy(m->nation, nation, sizeof(m->nation) - 1);
    m->nation[sizeof(m->nation) - 1] = '\0';
    m->goldNumber = gold;
    m->silverNumber = silver;
    m->bronzeNumber = bronze;
    m->sum = total;
}

/* ===== Sort by total ===== */

TEST(sort_total_basic)
{
    Medal arr[3];
    fill_medal(&arr[0], "USA", 10, 5, 3, 18);
    fill_medal(&arr[1], "CHN", 15, 8, 5, 28);
    fill_medal(&arr[2], "GBR", 5, 3, 2, 10);

    medal_sort_by_total(arr, 3);

    ASSERT_STR_EQ("GBR", arr[0].nation);
    ASSERT_STR_EQ("USA", arr[1].nation);
    ASSERT_STR_EQ("CHN", arr[2].nation);
    PASS();
}

TEST(sort_total_already_sorted)
{
    Medal arr[3];
    fill_medal(&arr[0], "A", 1, 1, 1, 3);
    fill_medal(&arr[1], "B", 2, 2, 2, 6);
    fill_medal(&arr[2], "C", 3, 3, 3, 9);

    medal_sort_by_total(arr, 3);

    ASSERT_INT_EQ(3, arr[0].sum);
    ASSERT_INT_EQ(6, arr[1].sum);
    ASSERT_INT_EQ(9, arr[2].sum);
    PASS();
}

TEST(sort_total_reverse)
{
    Medal arr[4];
    fill_medal(&arr[0], "D", 10, 10, 10, 30);
    fill_medal(&arr[1], "C", 7, 7, 6, 20);
    fill_medal(&arr[2], "B", 5, 3, 2, 10);
    fill_medal(&arr[3], "A", 1, 1, 1, 3);

    medal_sort_by_total(arr, 4);

    ASSERT_INT_EQ(3, arr[0].sum);
    ASSERT_INT_EQ(10, arr[1].sum);
    ASSERT_INT_EQ(20, arr[2].sum);
    ASSERT_INT_EQ(30, arr[3].sum);
    PASS();
}

TEST(sort_total_single)
{
    Medal arr[1];
    fill_medal(&arr[0], "USA", 10, 5, 3, 18);
    medal_sort_by_total(arr, 1);
    ASSERT_INT_EQ(18, arr[0].sum);
    PASS();
}

TEST(sort_total_equal_values)
{
    Medal arr[3];
    fill_medal(&arr[0], "A", 5, 5, 5, 15);
    fill_medal(&arr[1], "B", 5, 5, 5, 15);
    fill_medal(&arr[2], "C", 5, 5, 5, 15);

    medal_sort_by_total(arr, 3);

    ASSERT_INT_EQ(15, arr[0].sum);
    ASSERT_INT_EQ(15, arr[1].sum);
    ASSERT_INT_EQ(15, arr[2].sum);
    PASS();
}

/* ===== Sort by gold ===== */

TEST(sort_gold_basic)
{
    Medal arr[3];
    fill_medal(&arr[0], "USA", 10, 5, 3, 18);
    fill_medal(&arr[1], "CHN", 15, 8, 5, 28);
    fill_medal(&arr[2], "GBR", 5, 3, 2, 10);

    medal_sort_by_gold(arr, 3);

    ASSERT_STR_EQ("GBR", arr[0].nation);
    ASSERT_STR_EQ("USA", arr[1].nation);
    ASSERT_STR_EQ("CHN", arr[2].nation);
    PASS();
}

TEST(sort_gold_reverse)
{
    Medal arr[3];
    fill_medal(&arr[0], "C", 20, 0, 0, 20);
    fill_medal(&arr[1], "B", 10, 0, 0, 10);
    fill_medal(&arr[2], "A", 1, 0, 0, 1);

    medal_sort_by_gold(arr, 3);

    ASSERT_INT_EQ(1, arr[0].goldNumber);
    ASSERT_INT_EQ(10, arr[1].goldNumber);
    ASSERT_INT_EQ(20, arr[2].goldNumber);
    PASS();
}

TEST(sort_gold_preserves_other_fields)
{
    Medal arr[2];
    fill_medal(&arr[0], "USA", 10, 20, 30, 60);
    fill_medal(&arr[1], "CHN", 5, 25, 35, 65);

    medal_sort_by_gold(arr, 2);

    ASSERT_STR_EQ("CHN", arr[0].nation);
    ASSERT_INT_EQ(25, arr[0].silverNumber);
    ASSERT_INT_EQ(35, arr[0].bronzeNumber);
    ASSERT_INT_EQ(65, arr[0].sum);
    PASS();
}

/* ===== Max/min index ===== */

TEST(max_total_basic)
{
    Medal arr[3];
    fill_medal(&arr[0], "A", 1, 1, 1, 3);
    fill_medal(&arr[1], "B", 10, 10, 10, 30);
    fill_medal(&arr[2], "C", 5, 5, 5, 15);

    ASSERT_INT_EQ(1, medal_max_total_index(arr, 3));
    PASS();
}

TEST(min_total_basic)
{
    Medal arr[3];
    fill_medal(&arr[0], "A", 5, 5, 5, 15);
    fill_medal(&arr[1], "B", 1, 1, 1, 3);
    fill_medal(&arr[2], "C", 10, 10, 10, 30);

    ASSERT_INT_EQ(1, medal_min_total_index(arr, 3));
    PASS();
}

TEST(max_total_first_element)
{
    Medal arr[3];
    fill_medal(&arr[0], "A", 20, 20, 20, 60);
    fill_medal(&arr[1], "B", 1, 1, 1, 3);
    fill_medal(&arr[2], "C", 5, 5, 5, 15);

    ASSERT_INT_EQ(0, medal_max_total_index(arr, 3));
    PASS();
}

TEST(min_total_last_element)
{
    Medal arr[3];
    fill_medal(&arr[0], "A", 20, 20, 20, 60);
    fill_medal(&arr[1], "B", 10, 10, 10, 30);
    fill_medal(&arr[2], "C", 1, 1, 1, 3);

    ASSERT_INT_EQ(2, medal_min_total_index(arr, 3));
    PASS();
}

TEST(max_total_empty)
{
    ASSERT_INT_EQ(-1, medal_max_total_index(NULL, 0));
    PASS();
}

TEST(min_total_empty)
{
    ASSERT_INT_EQ(-1, medal_min_total_index(NULL, 0));
    PASS();
}

TEST(max_total_single)
{
    Medal arr[1];
    fill_medal(&arr[0], "A", 5, 5, 5, 15);
    ASSERT_INT_EQ(0, medal_max_total_index(arr, 1));
    PASS();
}

TEST(min_total_single)
{
    Medal arr[1];
    fill_medal(&arr[0], "A", 5, 5, 5, 15);
    ASSERT_INT_EQ(0, medal_min_total_index(arr, 1));
    PASS();
}

int main(void)
{
    printf("=== Medal Tests ===\n\n");

    printf("[Sort by Total]\n");
    RUN_TEST(sort_total_basic);
    RUN_TEST(sort_total_already_sorted);
    RUN_TEST(sort_total_reverse);
    RUN_TEST(sort_total_single);
    RUN_TEST(sort_total_equal_values);

    printf("\n[Sort by Gold]\n");
    RUN_TEST(sort_gold_basic);
    RUN_TEST(sort_gold_reverse);
    RUN_TEST(sort_gold_preserves_other_fields);

    printf("\n[Max/Min Total Index]\n");
    RUN_TEST(max_total_basic);
    RUN_TEST(min_total_basic);
    RUN_TEST(max_total_first_element);
    RUN_TEST(min_total_last_element);
    RUN_TEST(max_total_empty);
    RUN_TEST(min_total_empty);
    RUN_TEST(max_total_single);
    RUN_TEST(min_total_single);

    TEST_REPORT();
    return TEST_EXIT_CODE();
}
