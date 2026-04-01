#include "stack_utils.h"
#include <iostream>
#include <fstream>

// Функція Push: додає новий елемент на вершину стека
void push(Node*& top, const std::string& value) {
    // Виділення пам'яті під новий вузол
    Node* newNode = new Node;
    newNode->data = value;
    // Новий вузол стає "над" поточним верхнім елементом
    newNode->next = top;
    // Вказівник вершини переміщується на новий вузол
    top = newNode;
}

// Функція Pop: витягує значення та видаляє вузол (для очищення)
std::string pop(Node*& top) {
    if (top == nullptr) return "";

    Node* temp = top;
    std::string value = temp->data;
    top = top->next;
    delete temp; // Звільнення динамічної пам'яті
    return value;
}

// Функція побудови стека з файлу (Ітераційний метод)
void buildStackFromFile(Node*& top, const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) return;

    std::string line;
    const std::string delimiters = " ,.!?;:()\"";

    while (std::getline(file, line)) {
        size_t start = line.find_first_not_of(delimiters);
        while (start != std::string::npos) {
            size_t end = line.find_first_of(delimiters, start);
            // Додаємо слово у стек. Останнє слово файлу буде на вершині.
            push(top, line.substr(start, end - start));
            start = line.find_first_not_of(delimiters, end);
        }
    }
    file.close();
}

// Функція виводу: використовує ітератор current для проходу без руйнування стека
void printStack(Node* top, const std::string& title) {
    std::cout << "\n--- " << title << " ---\n";
    Node* current = top;
    while (current != nullptr) {
        std::cout << "[" << current->data << "]" << std::endl;
        current = current->next; // Перехід до наступного вказівника
    }
}

// Виправлена функція фільтрації (враховує кирилицю UTF-8)
Node* filterWordsByLength(Node* sourceTop, int targetLength) {
    Node* newStack = nullptr;
    Node* current = sourceTop;

    while (current != nullptr) {
        // Рахуємо реальну кількість символів (не байтів)
        int actualCharCount = 0;
        std::string s = current->data;
        for (int i = 0; i < s.length(); i++) {
            // У UTF-8 символи багатобайтові. Ця перевірка рахує тільки початок символу.
            if ((unsigned char)s[i] < 128 || (unsigned char)s[i] >= 192) {
                actualCharCount++;
            }
        }

        // Порівнюємо реальну довжину з введеною користувачем
        if (actualCharCount == targetLength) {
            push(newStack, current->data);
        }
        current = current->next;
    }
    return newStack;
}

// Очищення всієї пам'яті стека
void clearStack(Node*& top) {
    while (top != nullptr) {
        pop(top);
    }
}