#include <gtest/gtest.h>
#include "stack_utils.h"

// --- Тест 1: Перевірка базових операцій (Push та Pop) ---
TEST(StackBasicOperations, PushPopTest) {
    Node* testStack = nullptr;

    push(testStack, "перший");
    push(testStack, "другий");
    push(testStack, "третій");

    // Оскільки це стек, першим вийде той, хто зайшов останнім (третій)
    EXPECT_EQ(pop(testStack), "третій");
    EXPECT_EQ(pop(testStack), "другий");
    EXPECT_EQ(pop(testStack), "перший");

    // Перевірка, що після вилучення всіх елементів вказівник знову NULL
    EXPECT_EQ(testStack, nullptr);

    clearStack(testStack);
}

// --- Тест 2: Перевірка логіки фільтрації за довжиною (Варіант 14) ---
TEST(StackLogic, FilterByLengthTest) {
    Node* mainStack = nullptr;

    // Формуємо вхідний стек (елементи додаються зверху)
    push(mainStack, "one");    // Довжина 3
    push(mainStack, "apple");  // Довжина 5
    push(mainStack, "two");    // Довжина 3
    push(mainStack, "banana"); // Довжина 6

    // Стан mainStack (зверху вниз): [banana] -> [two] -> [apple] -> [one] -> NULL

    // Викликаємо функцію для пошуку слів довжиною 3
    Node* filtered = filterWordsByLength(mainStack, 3);

    /* * ЯК ПРАЦЮЄ ІТЕРАЦІЯ У ВАШОМУ КОДІ:
     * 1. Ітератор бачить "banana" (6) -> пропускає.
     * 2. Ітератор бачить "two" (3) -> робить push у новий стек. (newStack: [two])
     * 3. Ітератор бачить "apple" (5) -> пропускає.
     * 4. Ітератор бачить "one" (3) -> робить push у новий стек. (newStack: [one] -> [two])
     * * Останнім у новий стек було додано слово "one", тому воно на ВЕРШИНІ.
     */

    ASSERT_NE(filtered, nullptr); // Перевірка, що ми взагалі щось знайшли

    // Перевірка порядку виходу елементів
    EXPECT_EQ(pop(filtered), "one"); // Тепер цей тест пройде (зелене світло)
    EXPECT_EQ(pop(filtered), "two");

    // Перевірка, що в новому стеку більше нічого немає
    EXPECT_EQ(filtered, nullptr);

    clearStack(mainStack);
    clearStack(filtered);
}

// --- Тест 3: Робота з порожнім стеком та відсутністю збігів ---
TEST(StackEdgeCases, NoMatchesOrEmptyTest) {
    Node* mainStack = nullptr;
    push(mainStack, "cat");
    push(mainStack, "dog");

    // Шукаємо слово довжиною 10 (таких немає)
    Node* filtered = filterWordsByLength(mainStack, 10);
    EXPECT_EQ(filtered, nullptr);

    // Тест на повністю порожній вхідний стек
    Node* emptyStack = nullptr;
    Node* result = filterWordsByLength(emptyStack, 3);
    EXPECT_EQ(result, nullptr);

    clearStack(mainStack);
}