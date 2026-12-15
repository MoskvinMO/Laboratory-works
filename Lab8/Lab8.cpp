#include <iostream>
#include <exception>
#include <string>
#include <cctype>
#include <vector>
#include <sstream>

using namespace std;

template<typename T>
class Stack {
public:
    // Constructors:
    Stack(int num) {
        // WARNING: pushing and other methods work with the end of stack;
        // so there might be uninitialized values in the beginning.
        if(num < 0) throw bad_alloc{};
        m_size = num;
        m_capacity = 1;
        while(m_capacity < m_size) m_capacity *= 2;
        m_arr = new T[m_capacity];
    }
    Stack() = delete;                       // MAKE IT AVAILABLE?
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
        m_arr[m_size-1] = element;
        ++m_size;
        return *this;
    }
    Stack& operator>>(T& variable) { // pop
        if(m_size == 0){
            throw domain_error{"Expelling of an element can't happen."};
        }
        variable = m_arr[m_size-1];
        --m_size;
        return *this;
    }
    Stack& operator=(Stack& other) {
        if(this == &other) return *this;
        delete[] m_arr;
        m_arr = new T[other.m_capacity];
        m_size = other.m_size;
        m_capacity = other.m_capacity;
        for(int i=0; i<m_size; ++i) m_arr[i] = other.m_arr[i];
        return *this;
    }
    bool operator==(const Stack<T>& other) const { // this == actually compairs all elements of given 2 stacks
        if(m_size != other.m_size) return 0;
        for(int i=0; i<m_size; ++i) if(*(i+m_arr) != i[other.m_arr]) return 0;
        return 1;
    }
    bool operator<(nullptr_t ptr) { // we can make any realisation here
        if(1) return 0;                               // May be we can use smth to check whether T is int.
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

class Calculator {
public:
    // Constructors:
    Calculator(string expression): m_expression{expression} {}
    Calculator(): m_expression{""} {}

    // Method for obtaining an expression:
    void obtainExpression(string expression) {
        m_expression = expression;
        return;
    }

    // Method of deciding whether an expression is correct; might contain bugs.
    bool isCorrect() {
        if(m_expression == "") return 0;
        // May be we should use this strategy:
        // Make an array of available characters at the moment and a bracketsDifference.
        // And range for the expression; return 0 iff bracketsDifference != 0 or there is inavailable character.
        // '0', '1', '2', '3', '4', '5', '6', '7', '8', '9', '+', '-', '*', '/', '(', ')', total - 16
        int bracketsDifference{-1}; // difference between amount of '(' and amount of ')'
        // We want to modify available so vector is more convenient than array here.
        // vector<char> available = {'0', '1', '2', '3', '4', '5', '6', '7', '8', '9', '+', '-', '*', '/', '(', ')', 0};
        vector<char> available = {'(', 0};   // see string expr
        bool began{};
        string expr = "(" + m_expression + ")";   // so we will carefully decide
        // ( ( ) ) ( )
        // ( smth )
        int counter{};
        for(char c : expr) {
            ++counter;
            for(int i = 0; available[i]; ++i) {
                if(c == available[i]) goto exit;
            }
            return 0;
            exit:;
            // change available[] according to c
            if(isdigit(c) && !(c == '0' && !began)) {
                available = {'0', '1', '2', '3', '4', '5', '6', '7', '8', '9', '+', '-', '*', '/', ')', 0}; // no '('
            }
            if(c == '0' && !began) {
                available = {'+', '-', '*', '/', ')', 0};
            }
            if(c == '+' || c == '-' || c == '*' || c == '/') {
                available = {'0', '1', '2', '3', '4', '5', '6', '7', '8', '9', '(', ')', 0};
            }
            if(c == '(') {
                ++bracketsDifference;
                available = {'0', '1', '2', '3', '4', '5', '6', '7', '8', '9', '-', '(', 0};
            }
            if(c == ')') {
                --bracketsDifference;
                available = {'+', '-', '*', '/', ')', 0};
            }
            began = isdigit(c);
            if(bracketsDifference < 0 && counter != expr.size()) return 0;
        }
        return (bracketsDifference == -1);
    //     Stack<char> subExpressions(0);
    //     Stack<char> symbols{1};
    //     int bracketsDifference{}; // difference between amount of ( and amount of )
    //     // We have a correct expression iff:
    //     // 1) bracketsDifference >= 0 everywhere;
    //     // 2) bracketsDifference == 0 in the end;
    //     // 3) string ended on a number;
    //     // 4) string is composed only of numbers, +, -, *, /, (, );
    //     // 5) we don't have 2 numbers or 2 symbols in neighbourhood;
    //     // 6) there aren't 1(2+3) and similar things;
    //     // 7) every subexpression is correct.
    //     // Also, spaces are ignored.
    //     char symbol;
    //     string helper;
    //     for(int i=0; i<m_expression.size(); ++i){
    //         if(m_expression[i] == '('){
    //             do {
    //                 if(m_expression[i]=='(') ++bracketsDifference;
    //                 if(m_expression[i]==')') --bracketsDifference;
    //                 helper += m_expression[i];
    //                 i++;
    //             } while(i<m_expression.size() && bracketsDifference);
    //             if(bracketsDifference) return 0;
    //             subExpressions << helper;
    //             helper = "";
    //             i--;
    //             continue;
    //         }
    //         if(!(isdigit(char(m_expression[i])))) { //||m_expression[i]=='+'||m_expression[i]=='-'||m_expression[i]=='*'||m_expression[i]=='/'
    //             return 0;
    //         }
    //         // m_expression[i] is a digit
    //         while(isdigit(char(m_expression[i])) && i<m_expression.size()){
    //         //    helper += m_expression[i];
    //             i++;
    //         }
    //         //subExpressions << helper;
    //         //helper = "";
    //         if(i==m_expression.size()) break;
    //         if(!(m_expression[i]=='+'||m_expression[i]=='-'||m_expression[i]=='*'||m_expression[i]=='/')){
    //             return 0;
    //         }
    //     }
    //     bool verdict = 1;
    //     for(int i=0; i<subExpressions.getSize(); i++) {
    //         verdict &= Calculator(subExpressions[i]).isCorrect();
    //     }
    //    // return verdict;
    //    // we forget about -...
    //     return 0;
    }

    // bool isCorrect() {
    //     if(m_expression == "") return 0;
    //     Stack<string> subExpressions(0);
    //     Stack<char> symbols{1};
    //     int bracketsDifference{}; // difference between amount of ( and amount of )
    //     // We have a correct expression iff:
    //     // 1) bracketsDifference >= 0 everywhere;
    //     // 2) bracketsDifference == 0 in the end;
    //     // 3) string ended on a number;
    //     // 4) string is composed only of numbers, +, -, *, /, (, );
    //     // 5) we don't have 2 numbers or 2 symbols in neighbourhood;
    //     // 6) there aren't 1(2+3) and similar things;
    //     // 7) every subexpression is correct.
    //     // Also, spaces are ignored.
    //     char symbol;
    //     string helper;
    //     for(int i=0; i<m_expression.size(); ++i){
    //         if(m_expression[i] == '('){
    //             do {
    //                 if(m_expression[i]=='(') ++bracketsDifference;
    //                 if(m_expression[i]==')') --bracketsDifference;
    //                 helper += m_expression[i];
    //                 i++;
    //             } while(i<m_expression.size() && bracketsDifference);
    //             if(bracketsDifference) return 0;
    //             subExpressions << helper;
    //             helper = "";
    //             i--;
    //             continue;
    //         }
    //         if(!(isdigit(char(m_expression[i])))) { //||m_expression[i]=='+'||m_expression[i]=='-'||m_expression[i]=='*'||m_expression[i]=='/'
    //             return 0;
    //         }
    //         // m_expression[i] is a digit
    //         while(isdigit(char(m_expression[i])) && i<m_expression.size()){
    //         //    helper += m_expression[i];
    //             i++;
    //         }
    //         //subExpressions << helper;
    //         //helper = "";
    //         if(i==m_expression.size()) break;
    //         if(!(m_expression[i]=='+'||m_expression[i]=='-'||m_expression[i]=='*'||m_expression[i]=='/')){
    //             return 0;
    //         }
    //     }
    //     bool verdict = 1;
    //     for(int i=0; i<subExpressions.getSize(); i++) {
    //         verdict &= Calculator(subExpressions[i]).isCorrect();
    //     }
    //     return verdict;
    //     // we forget about -...
    // }

    // Evaluate method. It is unfinished.
    int evaluate() {
        if(!(this->isCorrect())) throw "Incorrect expression";
        // We will use a recursion as in isCorrect()?
/*
    Plan:
    1) parse m_expression into values without brackets, making Stack superNumbers;
    2) if there are smth that was a bracket (collect this info in vector<bool>), evaluate() it (recursion);
    3) also make Stack<char> of operations between superNumbers;
    4) final evaluation shouldn't be difficult...
*/
        Stack<int> superNumbers{0};
        Stack<char> symbols{0};
        stringstream expr(m_expression);
        int n{};
        char c{};
        while(1) {
            if(isdigit(expr.peek())) {
                expr >> n;
                superNumbers << n;
            }
            else {
                if(expr >> c) {
                    if(c == '+' || c == '-' || c == '*' || c == '/') {
                        symbols << c;
                        continue;
                    }
                    // c is '(' or ')'
                    // In a correct expression, we find ( first.
                    string subExpr;
                    int bracketDifference{1};
                    expr >> c;
                    while(bracketDifference != 0) {
                        subExpr += c;
                        expr >> c;
                        bracketDifference += (c == '(') - (c == ')');
                    }
                    superNumbers << Calculator{subExpr}.evaluate();
                }
                else {
                    break;
                }
            }
        }
        vector<int> vnumbers;
        vector<char> vsymbols;
        while(superNumbers.getSize()) {
            superNumbers >> n;
            vnumbers.push_back(n);
        }
        while(symbols.getSize()) {
            symbols >> c;
            vsymbols.push_back(c);
        }
        for(int i=0; i<vnumbers.size()/2; ++i) {
            swap(vnumbers[i], vnumbers[vnumbers.size()-1-i]);
        }
        for(int i=0; i<vsymbols.size()/2; ++i) {
            swap(vsymbols[i], vsymbols[vsymbols.size()-1-i]);
        }
        // vsymbols.size() == vnumbers.size()-1
        for(int i=0; i<vsymbols.size(); ++i) {
            if(vsymbols[i] = '*') {
                for(int j=i; j<vsymbols.size()-1; j++) {
                    vsymbols[j] = vsymbols[j+1];
                }
                vsymbols.pop_back();
                vnumbers[i] = vnumbers[i] * vnumbers[i+1];
                for(int j=i+1; j<vnumbers.size()-1; j++) {
                    vnumbers[j] = vnumbers[j+1];
                }
                vnumbers.pop_back();
                --i;
            }
            if(vsymbols[i] = '/') {
                for(int j=i; j<vsymbols.size()-1; j++) {
                    vsymbols[j] = vsymbols[j+1];
                }
                vsymbols.pop_back();
                vnumbers[i] = vnumbers[i] / vnumbers[i+1];
                for(int j = i + 1; j < vnumbers.size() - 1; j++) {
                    vnumbers[j] = vnumbers[j+1];
                }
                vnumbers.pop_back();
                --i;
            }
        }
        int eval = vnumbers[0];
        for(int i = 0; i < vsymbols.size(); ++i) {
            if(vsymbols[i] = '+') {
                eval += vnumbers[i + 1];
            }
            else {
                eval -= vnumbers[i + 1];
            }
        }
        return 0;
    }
private:
    string m_expression;
};

void test(); // Function for running unit-tests.

int main() {
    cout << "\nPlease, write an expression.\n";
    string expression;
    cin >> expression;
    Calculator calc;
    calc.obtainExpression(expression);
    if(calc.isCorrect()) {
        cout << "Congratulations! This is correct expression!\nIts value is ";
        int eval = calc.evaluate();
        cout << eval << "\n\n";
    } else {
        cout << "Oh no! We think this expression is incorrect!\n";
    }
    // make a 10 seconds waiting here?
    test();
    // cerr << Calculator{"1+2*3"}.isCorrect() << '\n';
    // Calculator c{"1+2*3"};
    // bool b = c.isCorrect();
    // cout << b << '\n';
    // try {
    //     bool b = c.isCorrect();
    //     cout << b;
    // } catch(...) {
    //     cout << "Error!\n";
    // }
    return 0;
}

// Unit tests:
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
void CalculatorIsCorrect_WhenExpressionIsTwoPlusThree_ReturnsTrue();
void CalculatorIsCorrect_WhenExpressionIsMinus3Times1PlusLeft2Minus9RightDivideLeft5Divide9Right_ReturnsTrue();
void CalculatorIsCorrect_WhenExpressionContainsStarAndMinusNear_ReturnsFalse();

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
    CalculatorIsCorrect_WhenExpressionIsTwoPlusThree_ReturnsTrue();
    CalculatorIsCorrect_WhenExpressionIsMinus3Times1PlusLeft2Minus9RightDivideLeft5Divide9Right_ReturnsTrue();
    CalculatorIsCorrect_WhenExpressionContainsStarAndMinusNear_ReturnsFalse();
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
void CalculatorIsCorrect_WhenExpressionIsTwoPlusThree_ReturnsTrue(){
    Calculator calc{"2+3"};
    if(calc.isCorrect()) cout << "CalculatorIsCorrect_WhenExpressionIsTwoPlusThree_ReturnsTrue: PASS.\n";
    else cout << "CalculatorIsCorrect_WhenExpressionIsTwoPlusThree_ReturnsTrue: FAIL.\n";
}
void CalculatorIsCorrect_WhenExpressionIsMinus3Times1PlusLeft2Minus9RightDivideLeft5Divide9Right_ReturnsTrue(){
    Calculator calc{"-3*1+(2-9)/(5/8)"};
    if(calc.isCorrect()) cout << "CalculatorIsCorrect_WhenExpressionIsMinus3Times1PlusLeft2Minus9RightDivideLeft5Divide9Right_ReturnsTrue: PASS.\n";
    else cout << "CalculatorIsCorrect_WhenExpressionIsMinus3Times1PlusLeft2Minus9RightDivideLeft5Divide9Right_ReturnsTrue: FAIL.\n";
}
void CalculatorIsCorrect_WhenExpressionContainsStarAndMinusNear_ReturnsFalse(){
    Calculator calc{"0/0+0-(0*-0)"};
    if(!calc.isCorrect()) cout << "CalculatorIsCorrect_WhenExpressionContainsStarAndMinusNear_ReturnsFalse: PASS.\n";
    else cout << "CalculatorIsCorrect_WhenExpressionContainsStarAndMinusNear_ReturnsFalse: FAIL.\n";
}