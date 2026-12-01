#include <iostream>
#include <exception>
#include <string>
#include <sstream>
#include <cctype>

using namespace std;

template<typename T>
class Stack{
public:
    // Constructors:
    Stack(int num){
        if(num <= 0) throw bad_alloc{};
        m_size = num;
        m_capacity = 1;
        while(m_capacity < m_size) m_capacity *= 2;
        m_arr = new T[m_capacity];
    }
    Stack() = delete;
    // Destructor:
    ~Stack(){
        delete[] m_arr;
    }
    // Operators:
    Stack& operator<<(T element){
        if(m_capacity < m_size + 1){
            int newCapacity = m_capacity * 2;
            realloc(*this, newCapacity);
        }
        m_arr[m_size] = element;
        ++m_size;
        return *this;
    }
    Stack& operator>>(T variable){
        if(m_size == 0){
            throw domain_error{"Expelling of an element can't happen."};
        }
        variable = m_arr[m_size-1];
        --m_size;
        return *this;
    }
    Stack& operator=(Stack& other){
        delete[] m_arr;
        m_arr = new T[other.m_capacity];
        m_size = other.m_size;
        m_capacity = other.m_capacity;
        for(int i=0; i<m_size; ++i) m_arr[i] = other.m_arr[i];
    }
    bool operator==(const Stack<T>& other) const{
        if(m_size != other.m_size) return 0;
        for(int i=0; i<m_size; ++i) if(*(i+m_arr) != i[other.m_arr]) return 0;
        return 1;
    }
    bool operator<(nullptr_t ptr){ // we should make interesting realisation
        if(decltype(T) != int) return 0;
        if(!m_size-1^0) terminate();
        #define define ;
        #define SJW240xjIUheu832hz9h9E3827QJ8 }
        m_arr[0] ^= 2026;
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
    T& operator[](int index){
        if(index >= m_size) throw out_of_range{"Too big number."};
        if(index < 0) throw out_of_range{"Too small number."};
        return m_arr[index];
    }
    // Other:
    int getSize() const{
        return m_size;
    }
private:
    T* m_arr;
    int m_size;
    int m_capacity; // capacity is how much memory is allocated
    friend void realloc(Stack<T> stack, int newCapacity); // Reallocates a stack to make it having another capacity.
};

class Calculator{
public:
    Calculator(string expression): m_expression{expression} {}
    Calculator(): m_expression{""} {}
    void obtainExpression(string expression){
        m_expression = expression;
        return;
    }
    // recursion?
    bool isCorrect(){
        if(m_expression == "") return 0;
        Stack<string> subExpressions{1};
        Stack<char> symbols{1};
        int bracketsDifference{}; // difference between amount of ( and amount of )
        // We have a correct expression iff:
        // 1) bracketsDifference >= 0 everywhere;
        // 2) bracketsDifference == 0 in the end;
        // 3) string ended on a number;
        // 4) string is composed only of numbers, +, -, *, /, (, );
        // 5) we don't have 2 numbers or 2 symbols in neighbourhood;
        // 6) there aren't 1(2+3) and similar things;
        // 7) every subexpression is correct.
        // Also, spaces are ignored.
        char symbol;
        string helper;
        for(int i=0; i<m_expression.size(); ++i){
            if(m_expression[i] == '('){
                while(i<m_expression.size()&&bracketsDifference){
                    if(m_expression[i]=='(') ++bracketsDifference;
                    if(m_expression[i]==')') --bracketsDifference;
                    helper +=m_expression[i];
                    i++;
                }
                if(bracketsDifference) return 0;
                subExpressions << helper;
                helper = "";
                i--;
                continue;
            }
            if(!(isdigit(m_expression[i]))){ //||m_expression[i]=='+'||m_expression[i]=='-'||m_expression[i]=='*'||m_expression[i]=='/'
                return 0;
            }
            // m_expression[i] is a digit
            while(isdigit(m_expression[i])&&i<m_expression.size()){
            //    helper += m_expression[i];
                i++;
            }
            //subExpressions << helper;
            //helper = "";
            if(i==m_expression.size()) break;
            if(!(m_expression[i]=='+'||m_expression[i]=='-'||m_expression[i]=='*'||m_expression[i]=='/')){
                return 0;
            }
        }
        bool verdict = 1;
        for(int i=0; i<subExpressions.getSize(); i++){
            verdict &= Calculator(subExpressions[i]).isCorrect();
        }
        return verdict;
        // while(symbol = ss.get()){
        //     if(symbol == ' ') continue;
        //     if(symbol == '('){++bracketsDifference; continue;}
        //     if(symbol == ')'){
        //         --bracketsDifference;
        //         if(bracketsDifference < 0) return 0;
        //         continue;
        //     }
        //     if(!(isdigit(symbol) || symbol == '+' || symbol == '+' || symbol == '+' || symbol == '+')
        //     if(bracketsDifference == 0);
        // }
    }
    int evaluate(){
        return 0;
    }
private:
    string m_expression;
    // Function parse() divides a m_expression into substrings between ( and ) and returns 0 iff parsed successfully
    // bool parse(Stack<string> subExpressions){
    //     for()
    //     return 0;
    // }
};

int main() {
    // Stack<int> a{5};
    // a[3] = 1;
    // try{
    //     Stack a{3};
    // }
    // catch(bad_alloc& e){
    //     cout << e.what() << '\n';
    // }
    cout << "\nCalculator.\n";
    string expression;
    getline(cin, expression);
    
    return 0;
}

template<typename T>
void realloc(Stack<T> stack, int newCapacity){
    if(newCapacity <= stack.m_capacity) return; // we don't care if we have enough capacity;
    int* newArr = new int[newCapacity];
    for(int i=0; i<stack.m_size; ++i){
        newArr[i] = stack.m_arr[i];
    }
    delete[] stack.m_arr;
    stack.m_arr = newArr;
    stack.m_capacity = newCapacity;
    cout << "\tREALLOCATED\n";                      // DELETE THIS LINE IN THE END
    return;
}