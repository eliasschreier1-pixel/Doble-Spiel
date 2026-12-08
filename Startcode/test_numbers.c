#include "unity.h"
#include "numbers.h"

#include <stdlib.h>

static int compareNumbers(const void *a, const void *b){
  const unsigned int *numA = (const unsigned int *)a;
  const unsigned int *numB = (const unsigned int *)b;
  if(*numA < *numB){
    return -1;
  }
  else if(*numA > *numB){
    return 1;
  }
  else{
    return 0;
  }
}


void setUp(void)
{
}

void tearDown(void)
{
}
void test_createNumbers_returns_array(void)
{
    unsigned int *numbers = createNumbers(10);
    TEST_ASSERT_NOT_NULL(numbers);
    free(numbers);
}

void test_createNumbers_has_duplicate(void)
{
    unsigned int *numbers = createNumbers(10);
    TEST_ASSERT_NOT_NULL(numbers);
    TEST_ASSERT_NOT_EQUAL(0, getDuplicate(numbers, 10));
    free(numbers);
}

void test_createNumbers_has_exactly_one_duplicate(void)
{
    unsigned int len = 10;

    // Array mit Zufallszahlen erzeugen
    unsigned int *numbers = createNumbers(len);
    TEST_ASSERT_NOT_NULL(numbers);

    // Kopie des Arrays anlegen
    unsigned int *sortedNumbers = malloc(len * sizeof(unsigned int));
    TEST_ASSERT_NOT_NULL(sortedNumbers);

    // Zahlen kopieren
    for(unsigned int i = 0; i < len; i++){
        sortedNumbers[i] = numbers[i];
    }

    // Kopie sortieren
    qsort(sortedNumbers, len, sizeof(unsigned int), compareNumbers);

    // Benachbarte gleiche Zahlen zählen
    unsigned int duplicateCount = 0;

    for(unsigned int i = 0; i < len - 1; i++){
        if(sortedNumbers[i] == sortedNumbers[i + 1]){
            duplicateCount++;
        }
    }

    // Es muss genau ein Duplikat geben
    TEST_ASSERT_EQUAL(1, duplicateCount);

    free(sortedNumbers);
    free(numbers);
}

void test_getDuplicate_returns_correct_number(void)
{
    unsigned int numbers[] = {4, 8, 2, 8, 5};

    unsigned int duplicate = getDuplicate(numbers, 5);

    TEST_ASSERT_EQUAL_UINT(8, duplicate);
}

void test_getDuplicate_returns_zero_without_duplicate(void)
{
    unsigned int numbers[] = {3, 7, 1, 9, 5};

    unsigned int duplicate = getDuplicate(numbers, 5);

    TEST_ASSERT_EQUAL_UINT(0, duplicate);
}

int main(void)
{
    UNITY_BEGIN();

    RUN_TEST(test_createNumbers_returns_array);
    RUN_TEST(test_createNumbers_has_duplicate);
    RUN_TEST(test_createNumbers_has_exactly_one_duplicate);

    RUN_TEST(test_getDuplicate_returns_correct_number);
    RUN_TEST(test_getDuplicate_returns_zero_without_duplicate);

    return UNITY_END();
}