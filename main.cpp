#include <iostream>
#include <fstream>
#include "stack_utils.h"

int main() {
    // Налаштування для Windows, щоб бачити кирилицю
    setlocale(LC_ALL, "Ukrainian");

    // --- Автоматичне створення тестового файлу для наочності ---
    std::ofstream testFile("words.txt");
    if (testFile.is_open()) {
        testFile << "яблуко, банани, груша, слива, кавун, диня, абрикос";
        testFile.close();
    }

    Node* mainStack = nullptr;
    Node* resultStack = nullptr;

    // Спроба зчитати файл
    buildStackFromFile(mainStack, "words.txt");

    // Перевірка, чи не порожній стек після читання
    if (mainStack == nullptr) {
        std::cout << "Помилка: Не вдалося зчитати дані з файлу 'words.txt'!" << std::endl;
        std::cout << "Переконайтеся, що файл знаходиться у папці з бінарним файлом." << std::endl;
        return 1;
    }

    printStack(mainStack, "Перший стек (всі слова з файлу)");

    std::cout << "\nВведіть довжину слів для фільтрації: ";
    int len;
    if (!(std::cin >> len)) {
        std::cout << "Помилка введення!" << std::endl;
        return 1;
    }

    // Створення другого стека
    resultStack = filterWordsByLength(mainStack, len);

    // Вивід результатів
    printStack(resultStack, "Другий стек (слова заданої довжини)");

    // Очищення
    clearStack(mainStack);
    clearStack(resultStack);

    return 0;
}