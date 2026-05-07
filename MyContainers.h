#pragma once
#include <iostream>
#include <vector>
#include <list>
#include <string>

using namespace std;

// =====================================================================
// 1. КОНТЕЙНЕРИ-АРГУМЕНТИ (Завдання 10 та 19)
// =====================================================================

// Шаблон черги (Завдання 10: гнучкий масив, FIFO)
template <typename T>
class MyQueue {
private:
    vector<T> data;
public:
    void push_back(const T& val) { data.push_back(val); }
    void pop_front() { if (!data.empty()) data.erase(data.begin()); }
    T& front() { return data.front(); }
    size_t size() const { return data.size(); }
    bool empty() const { return data.empty(); }

    typedef typename vector<T>::iterator iterator;
    iterator begin() { return data.begin(); }
    iterator end() { return data.end(); }
};

// Шаблон двосторонньої черги (Завдання 19: двонаправлений список)
template <typename T>
class MyDeque {
private:
    list<T> data;
public:
    void push_back(const T& val) { data.push_back(val); }
    void pop_back() { if (!data.empty()) data.pop_back(); }
    T& back() { return data.back(); }
    size_t size() const { return data.size(); }
    bool empty() const { return data.empty(); }

    typedef typename list<T>::iterator iterator;
    iterator begin() { return data.begin(); }
    iterator end() { return data.end(); }
};

// =====================================================================
// 2. ПОПЕРЕДНІ ОГОЛОШЕННЯ (Для зовнішньої дружньої функції)
// =====================================================================
template <typename T, typename Container> class MyStack;

template <typename T, typename Container>
istream& operator>>(istream& is, MyStack<T, Container>& st);

// =====================================================================
// 3. ГОЛОВНИЙ КЛАС: ШАБЛОН СТЕКУ (Загальна версія для Deque)
// =====================================================================
template <typename T, typename Container>
class MyStack {
private:
    Container c;
public:
    void push(const T& val) { c.push_back(val); }
    void pop() { c.pop_back(); }
    T& top() { return c.back(); }
    bool empty() const { return c.empty(); }

    // Ітератор як набір методів класу
    class iterator {
    private:
        typename Container::iterator it;
    public:
        iterator(typename Container::iterator i) : it(i) {}
        iterator& operator++() { ++it; return *this; }
        T& operator*() { return *it; }
        bool operator!=(const iterator& other) const { return it != other.it; }
    };

    iterator begin() { return iterator(c.begin()); }
    iterator end() { return iterator(c.end()); }

    // Зовнішня функція-шаблон (friend)
    friend istream& operator>> <>(istream& is, MyStack<T, Container>& st);

    // Нешаблонна функція, визначена всередині класу (friend)
    friend ostream& operator<<(ostream& os, MyStack<T, Container>& st) {
        os << "Стек (згори донизу): [ ";
        for (auto it = st.begin(); it != st.end(); ++it) {
            os << *it << " ";
        }
        os << "]";
        return os;
    }
};

// =====================================================================
// 4. ЧАСТКОВА СПЕЦІАЛІЗАЦІЯ СТЕКУ ДЛЯ ЧЕРГИ
// =====================================================================
template <typename T>
class MyStack<T, MyQueue<T>> {
private:
    MyQueue<T> c;
public:
    void push(const T& val) {
        c.push_back(val);
        size_t s = c.size();
        for (size_t i = 0; i < s - 1; ++i) {
            c.push_back(c.front());
            c.pop_front();
        }
    }
    void pop() { c.pop_front(); }
    T& top() { return c.front(); }
    bool empty() const { return c.empty(); }

    class iterator {
    private:
        typename MyQueue<T>::iterator it;
    public:
        iterator(typename MyQueue<T>::iterator i) : it(i) {}
        iterator& operator++() { ++it; return *this; }
        T& operator*() { return *it; }
        bool operator!=(const iterator& other) const { return it != other.it; }
    };

    iterator begin() { return iterator(c.begin()); }
    iterator end() { return iterator(c.end()); }

    friend istream& operator>> <T, MyQueue<T>>(istream& is, MyStack<T, MyQueue<T>>& st);

    friend ostream& operator<<(ostream& os, MyStack<T, MyQueue<T>>& st) {
        os << "Стек (згори донизу): [ ";
        for (auto it = st.begin(); it != st.end(); ++it) {
            os << *it << " ";
        }
        os << "]";
        return os;
    }
};

// =====================================================================
// 5. РЕАЛІЗАЦІЯ ЗОВНІШНЬОЇ ДРУЖНЬОЇ ФУНКЦІЇ ВВОДУ
// =====================================================================
template <typename T, typename Container>
istream& operator>>(istream& is, MyStack<T, Container>& st) {
    T val;
    is >> val;
    st.push(val);
    return is;
}