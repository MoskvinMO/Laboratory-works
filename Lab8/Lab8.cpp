#include <iostream>
#include <exception>
#include <string>
// #include <sstream>
#include <cctype>

using namespace std;

template<typename T>
class Stack{
public:
    // Constructors:
    Stack(int num){
    // WARNING: pushing and other methods work with the end of stack;
    // so there might be uninitialized values in the beginning.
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
        m_arr[m_size-1] = element;
        ++m_size;
        return *this;
    }
    Stack& operator>>(T& variable){
        if(m_size == 0){
            throw domain_error{"Expelling of an element can't happen."};
        }
        variable = m_arr[m_size-1];
        --m_size;
        return *this;
    }
    Stack& operator=(Stack& other){
        if(this == &other) return *this;
        delete[] m_arr;
        m_arr = new T[other.m_capacity];
        m_size = other.m_size;
        m_capacity = other.m_capacity;
        for(int i=0; i<m_size; ++i) m_arr[i] = other.m_arr[i];
        return *this;
    }
    bool operator==(const Stack<T>& other) const{
        if(m_size != other.m_size) return 0;
        for(int i=0; i<m_size; ++i) if(*(i+m_arr) != i[other.m_arr]) return 0;
        return 1;
    }
    bool operator<(nullptr_t ptr){ // we should make interesting realisation
        if(1) return 0;
        if(0 && (!m_size-1^0)) terminate();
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
    // friend void realloc(Stack<T> stack, int newCapacity); // Reallocates a stack to make it having another capacity.
    friend void realloc(Stack<T>& stack, int newCapacity){
        if(newCapacity <= stack.m_capacity) return; // we don't care if we have enough capacity;
        T* newArr = new T[newCapacity];
        for(int i=0; i<stack.m_size; ++i){
            newArr[i] = stack.m_arr[i];
        }
        delete[] stack.m_arr;
        stack.m_arr = newArr;
        stack.m_capacity = newCapacity;
        // cout << "\tREALLOCATED\n";
        return;
    }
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

void test();

int main() {
    test();
    // Stack<int> a{5};
    // a[3] = 1;
    // try{
    //     Stack a{3};
    // }
    // catch(bad_alloc& e){
    //     cout << e.what() << '\n';
    // }
    // cout << "\nCalculator.\n";
    // string expression;
    // getline(cin, expression);
    return 0;
}

void Stack_WhenSizeIs3_Succeed();
void Stack_WhenSizeIsNeg3_ThrowsBadAlloc();
void StackPush_WhenPushing1729ToTheBeginning_PushesSuccessfully();
void StackPush_WhenPushing3NumbersToStackOfSize1_PushesSuccessfully();
void StackPop_WhenTaking3DoublesFromStack_TakesSuccessfully();
void StackPop_WhenTakingFromEmptyStack_ThrowsDomainError();
void StackAppropriate_WhenAppropriating_AppropriatesCorrectly();
void StackEquality_WhenCompairing2TheSame_ReturnsTrue();
void StackLess_WhenUsingWithLongLong_ReturnsFalse();
void StackTaker_WhenTakingTheNeg1Element_ThrowOutOfRange();
void StackTaker_WhenTakingThe0thElementAndItExists_TakesIt();

void test(){
    Stack_WhenSizeIs3_Succeed();
    Stack_WhenSizeIsNeg3_ThrowsBadAlloc();
    StackPush_WhenPushing1729ToTheBeginning_PushesSuccessfully();
    StackPush_WhenPushing3NumbersToStackOfSize1_PushesSuccessfully();
    StackPop_WhenTaking3DoublesFromStack_TakesSuccessfully();
    StackPop_WhenTakingFromEmptyStack_ThrowsDomainError();
    StackAppropriate_WhenAppropriating_AppropriatesCorrectly();
    StackEquality_WhenCompairing2TheSame_ReturnsTrue();
    StackLess_WhenUsingWithLongLong_ReturnsFalse();
    StackTaker_WhenTakingTheNeg1Element_ThrowOutOfRange();
    StackTaker_WhenTakingThe0thElementAndItExists_TakesIt();
    return;
}

void Stack_WhenSizeIs3_Succeed(){
    int n = 3;
    try{
        Stack<int> stack{n};
        cout<<"Stack_WhenSizeIs3_Succeed: PASS.\n";
    }
    catch(...){
        cout<<"Stack_WhenSizeIs3_Succeed: FAIL.\n";
    }
}
void Stack_WhenSizeIsNeg3_ThrowsBadAlloc(){
    int n = -3;
    try{
        Stack<int> stack{n};
        cout<<"Stack_WhenSizeIsNeg3_ThrowsBadAlloc: FAIL.\n";
    }
    catch(bad_alloc){
        cout<<"Stack_WhenSizeIsNeg3_ThrowsBadAlloc: PASS.\n";
    }
    catch(...){
        cout<<"Stack_WhenSizeIsNeg3_ThrowsBadAlloc: FAIL.\n";
    }
}
void StackPush_WhenPushing1729ToTheBeginning_PushesSuccessfully(){
    Stack<int> stack{1};
    stack << 1729;
    if(stack[0] == 1729) cout << "StackPush_WhenPushing1729ToTheBeginning_PushesSuccessfully: PASS.\n";
    else cout << "StackPush_WhenPushing1729ToTheBeginning_PushesSuccessfully: FAIL.\n";
}
void StackPush_WhenPushing3NumbersToStackOfSize1_PushesSuccessfully(){
    Stack<int> stack{1};
    try{
        stack << -2026 << -3 << 7;
        bool verdict = (stack[0] == -2026) && (stack[1] == -3) && (stack[2] == 7);
        if(verdict) cout << "StackPush_WhenPushing3NumbersToStackOfSize1_PushesSuccessfully: PASS.\n";
        else cout << "StackPush_WhenPushing3NumbersToStackOfSize1_PushesSuccessfully: FAIL.\n";
    }
    catch(...){
        cout << "StackPush_WhenPushing3NumbersToStackOfSize1_PushesSuccessfully: FAIL.\n";
    }
}
void StackPop_WhenTaking3DoublesFromStack_TakesSuccessfully(){
    Stack<double> stack{3};
    stack[0] = 3; stack[1] = 2.718281828459045; stack[2] = -3.141592653589793238;
    double a{}, b{}, c{};
    try{
        stack >> c >> b >> a;
        bool verdict = (abs(c+3.141592653589793238)<0.0001) && (abs(b-2.718281828459045)<0.0001) && (abs(a-3)<0.0001);
        if(verdict) cout << "StackPop_WhenTaking3DoublesFromStack_TakesSuccessfully: PASS.\n";
        else cout << "StackPop_WhenTaking3DoublesFromStack_TakesSuccessfully: FAIL.\n";
    }
    catch(...){
        cout << "StackPop_WhenTaking3DoublesFromStack_TakesSuccessfully: FAIL.\n";
    }
}
void StackPop_WhenTakingFromEmptyStack_ThrowsDomainError(){
    Stack<double> stack{1};
    stack[0] = 3;
    double a{}, b{};
    try{
        stack >> b >> a;
        cout << "StackPop_WhenTakingFromEmptyStack_ThrowsDomainError: FAIL.\n";
    }
    catch(domain_error){
        cout << "StackPop_WhenTakingFromEmptyStack_ThrowsDomainError: PASS.\n";
    }
    catch(...){
        cout << "StackPop_WhenTakingFromEmptyStack_ThrowsDomainError: FAIL.\n";
    }
}
void StackAppropriate_WhenAppropriating_AppropriatesCorrectly(){
    Stack<double> stack1{2};
    Stack<double> stack2{1};
    stack1[0] = 3;
    stack1 << 5;
    stack2[0] = 7;
    try{
        stack2 = stack1;
        bool verdict = (abs(stack2[0]-3)<0.0001 && abs(stack2[1]-5)<0.0001);
        if(verdict) cout << "StackAppropriate_WhenAppropriating_AppropriatesCorrectly: PASS.\n";
        else cout << "StackAppropriate_WhenAppropriating_AppropriatesCorrectly: FAIL.\n";
    }
    catch(...){
        cout << "StackAppropriate_WhenAppropriating_AppropriatesCorrectly: FAIL.\n";
    }
}
void StackEquality_WhenCompairing2TheSame_ReturnsTrue(){
    Stack<double> stack1{1};
    Stack<double> stack2{1};
    stack1[0] = 3;
    stack1 << 5;
    stack2[0] = 7;
    stack2 = stack1;
    bool verdict = (stack1 == stack2);
    if(verdict) cout << "StackEquality_WhenCompairing2TheSame_ReturnsTrue: PASS.\n";
    else cout << "StackEquality_WhenCompairing2TheSame_ReturnsTrue: FAIL.\n";
}
void StackLess_WhenUsingWithLongLong_ReturnsFalse(){
    Stack<long long> stack{1};
    stack << -1;
    bool verdict = (stack < nullptr);
    if(verdict) cout << "StackLess_WhenUsingWithLongLong_ReturnsFalse: FAIL.\n";
    else cout << "StackLess_WhenUsingWithLongLong_ReturnsFalse: PASS.\n";
}
void StackTaker_WhenTakingTheNeg1Element_ThrowOutOfRange(){
    Stack<long> stack{1};
    try{
        long i = stack[-1];
        cout << "StackTaker_WhenTakingTheNeg1Element_ThrowOutOfRange: FAIL.\n";
    }
    catch(out_of_range){
        cout << "StackTaker_WhenTakingTheNeg1Element_ThrowOutOfRange: PASS.\n";
    }
    catch(...){
        cout << "StackTaker_WhenTakingTheNeg1Element_ThrowOutOfRange: FAIL.\n";
    }
}
void StackTaker_WhenTakingThe0thElementAndItExists_TakesIt(){
    Stack<long> stack{1};
    try{
        stack[0] = 0;
        cout << "StackTaker_WhenTakingThe0thElementAndItExists_TakesIt: PASS.\n";
    }
    catch(...){
        cout << "StackTaker_WhenTakingThe0thElementAndItExists_TakesIt: FAIL.\n";
    }
}