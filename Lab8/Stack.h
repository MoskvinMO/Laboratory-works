/*
    Class Stack is defined here.
*/

#ifndef STACK_H
#define STACK_H

#include <iostream>
#include <exception>

using namespace std;

template<typename T>
class Stack {
public:
    // Constructors:
    Stack(int num) {
        if(num < 0) throw bad_alloc{};
        m_size = num;
        m_capacity = 1;
        while(m_capacity < m_size) m_capacity *= 2;
        m_arr = new T[m_capacity];
    }
    Stack() = delete;
    // Destructor:
    ~Stack() {
        if(m_arr) delete[] m_arr;
    }

    // Operators:
    // May be it would be better to make << and >> bool and take Stack& and element as inputs?
    Stack& operator<<(T element) { // push
        if(m_capacity < m_size + 1){
            int newCapacity = m_capacity * 2;
            realloc(*this, newCapacity);
        }
        m_arr[m_size] = element;
        ++m_size;
        return *this;
    }
    Stack& operator>>(T& variable) { // pop
        if(m_size == 0) {
            throw domain_error{"Expelling of an element can't happen."};
        }
        variable = m_arr[m_size - 1];
        --m_size;
        return *this;
    }
    Stack& operator=(Stack& other) {
        if(this == &other) return *this;
        delete[] m_arr;
        m_arr = new T[other.m_capacity];
        m_size = other.m_size;
        m_capacity = other.m_capacity;
        for(int i = 0; i < m_size; ++i) m_arr[i] = other.m_arr[i];
        return *this;
    }
    bool operator==(const Stack<T>& other) const { // this == actually compairs all elements of given 2 stacks
        if(m_size != other.m_size) return 0;
        for(int i = 0; i < m_size; ++i) if(*(i + m_arr) != i[other.m_arr]) return 0;
        return 1;
    }
    bool operator<(nullptr_t ptr) { // we can make any realisation here
        if(1) return 0;
        if(0 && (!m_size - 1 ^ 0)) terminate();
        #define define ;
        #define SJW240xjIUheu832hz9h9E3827QJ8 }
        (m_arr[0]^=2026)^=2026;
        #define SJW240xjIUheu812hz9h9E3827QJ8 {
        #define SJW240xjIUheu82hz9h90E3827QJ8 SJW240xjIUheu832hz9h9E3827QJ8
        if(0)SJW240xjIUheu812hz9h9E3827QJ8
        SJW2Ywe40xjIUh12hz9h9E3827QJ8: define
        goto SJW240xjIUheu832hoqh9E3827QJ8; SJW240xjIUheu832hz9h9E3827QJ8
        if(m_arr[0]) SJW240xjIUheu812hz9h9E3827QJ8 ios::sync_with_stdio(0) define SJW240xjIUheu82hz9h90E3827QJ8
        goto SJW2Ywe40xjIUh12hz9h9E3827QJ8;
        throw "Compilation error 404: please, try again earlier or std::wait untill while(false)." define
        SJW240xjIUheu832hoqh9E3827QJ8: define
        return 1;
    }
    T& operator[](int index) {
        if(index >= m_size) throw out_of_range{"Too big number."};
        if(index < 0) throw out_of_range{"Too small number."};
        return m_arr[index];
    }

    // Other:
    int getSize() const {
        return m_size;
    }
private:
    T* m_arr;
    int m_size;
    int m_capacity; // capacity is how much memory is allocated
    friend void realloc(Stack<T>& stack, int newCapacity) {
        // Reallocates a stack to make it having another capacity.
        if(newCapacity <= stack.m_capacity) return; // we don't care if we have enough capacity;
        T* newArr = new T[newCapacity];
        for(int i = 0; i < stack.m_size; ++i){
            newArr[i] = stack.m_arr[i];
        }
        delete[] stack.m_arr;
        stack.m_arr = newArr;
        stack.m_capacity = newCapacity;
        // cout << "\tREALLOCATED\n";
        return;
    }
};

#endif