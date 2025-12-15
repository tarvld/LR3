#include <iostream>
#include <string>
#include <cctype>
#include <clocale>
#include <windows.h>

using namespace std;

template <typename T>
class Element {
public:
    T data;
    Element<T>* next;

    Element(T value) : data(value), next(nullptr) {}
};

template <typename T>
class OneList {
private:
    Element<T>* begin;
    Element<T>* end;
    int count;

public:
    OneList() : begin(nullptr), end(nullptr), count(0) {}

    ~OneList() {
        clear();
    }

    OneList(const OneList& other) : begin(nullptr), end(nullptr), count(0) {
        Element<T>* current = other.begin;
        while (current != nullptr) {
            push_back(current->data);
            current = current->next;
        }
    }

    OneList& operator=(const OneList& other) {
        if (this != &other) {
            clear();
            Element<T>* current = other.begin;
            while (current != nullptr) {
                push_back(current->data);
                current = current->next;
            }
        }
        return *this;
    }

    void clear() {
        while (!empty()) {
            pop_front();
        }
    }

    void push_front(T value) {
        Element<T>* elem = new Element<T>(value);

        if (empty()) {
            begin = end = elem;
        }
        else {
            elem->next = begin;
            begin = elem;
        }
        count++;
    }

    void push_back(T value) {
        Element<T>* elem = new Element<T>(value);

        if (empty()) {
            begin = end = elem;
        }
        else {
            end->next = elem;
            end = elem;
        }
        count++;
    }

    void insert(int pos, T value) {
        if (pos < 0 || pos > count) {
            return; 
        }

        if (pos == 0) {
            push_front(value);
        }
        else if (pos == count) {
            push_back(value);
        }
        else {
            Element<T>* elem = new Element<T>(value);
            Element<T>* current = begin;

            for (int i = 0; i < pos - 1; i++) {
                current = current->next;
            }

            elem->next = current->next;
            current->next = elem;
            count++;
        }
    }

    void pop_front() {
        if (empty()) return;

        Element<T>* temp = begin;
        begin = begin->next;

        if (begin == nullptr) {
            end = nullptr;
        }

        delete temp;
        count--;
    }

    void pop_back() {
        if (empty()) return;

        if (count == 1) {
            pop_front();
            return;
        }

        Element<T>* current = begin;
        while (current->next != end) {
            current = current->next;
        }

        delete end;
        end = current;
        end->next = nullptr;
        count--;
    }

    void remove(T value) {
        if (empty()) return;

        while (!empty() && begin->data == value) {
            pop_front();
        }

        if (empty()) return;

        Element<T>* current = begin;
        while (current != nullptr && current->next != nullptr) {
            if (current->next->data == value) {
                Element<T>* toDelete = current->next;
                current->next = toDelete->next;

                if (toDelete == end) {
                    end = current;
                }

                delete toDelete;
                count--;
            }
            else {
                current = current->next;
            }
        }
    }

    int size() const {
        return count;
    }

    T& front() {
        if (empty()) {
            throw runtime_error("Список пуст");
        }
        return begin->data;
    }

    T& back() {
        if (empty()) {
            throw runtime_error("Список пуст");
        }
        return end->data;
    }

    bool empty() const {
        return count == 0;
    }

    T& operator[](int index) {
        if (index < 0 || index >= count) {
            throw out_of_range("Индекс вне диапазона");
        }

        Element<T>* current = begin;
        for (int i = 0; i < index; i++) {
            current = current->next;
        }
        return current->data;
    }

    const T& operator[](int index) const {
        if (index < 0 || index >= count) {
            throw out_of_range("Индекс вне диапазона");
        }

        Element<T>* current = begin;
        for (int i = 0; i < index; i++) {
            current = current->next;
        }
        return current->data;
    }

    class Iterator {
    private:
        Element<T>* current;
        Element<T>* prev;
        Element<T>* prevPrev;

    public:
        Iterator(Element<T>* start = nullptr) : current(start), prev(nullptr), prevPrev(nullptr) {}

        T& operator*() {
            if (current == nullptr) {
                throw runtime_error("Итератор вне границ");
            }
            return current->data;
        }

        T* operator->() {
            return &current->data;
        }

        Iterator& operator++() {
            if (current != nullptr) {
                prevPrev = prev;
                prev = current;
                current = current->next;
            }
            return *this;
        }

        Iterator operator++(int) {
            Iterator temp = *this;
            ++(*this);
            return temp;
        }

        Iterator& operator--() {
            if (prev != nullptr) {
                current = prev;
                prev = prevPrev;
                if (prev != nullptr) {
                    Element<T>* temp = begin;
                    prevPrev = nullptr;
                    while (temp != nullptr && temp->next != prev) {
                        temp = temp->next;
                    }
                    prevPrev = temp;
                }
            }
            return *this;
        }

        Iterator operator--(int) {
            Iterator temp = *this;
            --(*this);
            return temp;
        }

        bool operator!=(const Iterator& other) const {
            return current != other.current;
        }

        bool operator==(const Iterator& other) const {
            return current == other.current;
        }
    };

    Iterator beginIter() {
        return Iterator(begin);
    }

    Iterator endIter() {
        return Iterator(nullptr);
    }

    void print() const {
        Element<T>* current = begin;
        while (current != nullptr) {
            cout << current->data;
            current = current->next;
        }
    }
};

bool isRussianConsonant(char c) {
    c = tolower(c);

    string consonants = "бвгджзйклмнпрстфхцчшщ";

    return consonants.find(c) != string::npos;
}

void processString(OneList<char>& list) {
    if (list.empty()) return;

    auto it = list.beginIter();

    if (*it == 'а') {
        list.insert(0, 'а');
        ++it;
        ++it; 
    }
    else {
        ++it;
    }

    while (it != list.endIter()) {
        if (*it == 'а') {
            auto nextIt = it;
            ++nextIt;

            if (nextIt != list.endIter()) {
                char nextChar = *nextIt;
                if (isRussianConsonant(nextChar)) {
                    *it = 'А';
                }
            }
        }
        ++it;
    }
}

void setupConsole() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    setlocale(LC_ALL, "Russian");
}

int main() {
    setupConsole();

    string input;
    cout << "Введите строку для обработки: ";
    getline(cin, input);

    OneList<char> charList;

    for (char c : input) {
        charList.push_back(c);
    }

    cout << endl << "Исходная строка: ";
    charList.print();
    cout << endl;

    processString(charList);

    cout << "Результат обработки: ";
    charList.print();
    cout << endl;

    return 0;
}