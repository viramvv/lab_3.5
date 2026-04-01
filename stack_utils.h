#ifndef STACK_UTILS_H
#define STACK_UTILS_H

#include <string>

// Структура вузла: інформаційне поле (data) та вказівник на наступний елемент (next)
struct Node {
    std::string data;
    Node* next;
};

// Додає слово на вершину стека
void push(Node*& top, const std::string& value);

// Видаляє слово з вершини та повертає його значення
std::string pop(Node*& top);

// Зчитує текст з файлу та формує стек слів
void buildStackFromFile(Node*& top, const std::string& filename);

// Друкує всі елементи стека без його руйнування
void printStack(Node* top, const std::string& title);

// Створює новий стек зі слів заданої довжини
Node* filterWordsByLength(Node* sourceTop, int targetLength);

// Повністю звільняє пам'ять, яку займає стек
void clearStack(Node*& top);

#endif