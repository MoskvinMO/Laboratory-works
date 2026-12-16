#ifndef TEST_H
#define TEST_H

#include <iostream>
#include <string>
#include <exception>
#include <thread>
#include <chrono>
#include "Stack.h"
#include "Calculator.h"

using namespace std;

void test(); // Function for running unit-tests.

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
void CalculatorEvaluate_WhenExpressionIfTwoPlusTwoTimesTwo_ReturnsSix();
void CalculatorEvaluate_WhenExpressionIf1MinusLeft22Plus6RightDivideLeft31Minus33Right_Returns15();
void CalculatorEvaluate_WhenExpressionIsIncorrect_ThrowsIncorrectExpression();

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
    CalculatorEvaluate_WhenExpressionIfTwoPlusTwoTimesTwo_ReturnsSix();
    CalculatorEvaluate_WhenExpressionIf1MinusLeft22Plus6RightDivideLeft31Minus33Right_Returns15();
    CalculatorEvaluate_WhenExpressionIsIncorrect_ThrowsIncorrectExpression();
    return;
}

void Stack_WhenSizeIs3_Succeed() {
    int n = 3;
    try {
        Stack<int> stack{n};
        cout<<"Stack_WhenSizeIs3_Succeed: PASS.\n";
    } catch(...) {
        cout<<"Stack_WhenSizeIs3_Succeed: FAIL.\n";
    }
}
void Stack_WhenSizeIsNeg3_ThrowsBadAlloc() {
    int n = -3;
    try{
        Stack<int> stack{n};
        cout<<"Stack_WhenSizeIsNeg3_ThrowsBadAlloc: FAIL: no exception.\n";
    } catch(bad_alloc) {
        cout<<"Stack_WhenSizeIsNeg3_ThrowsBadAlloc: PASS.\n";
    } catch(...) {
        cout<<"Stack_WhenSizeIsNeg3_ThrowsBadAlloc: FAIL with incorrect exception.\n";
    }
}
void StackPush_WhenPushing1729ToTheBeginning_PushesSuccessfully() {
    Stack<int> stack{0};
    stack << 1729;
    if(stack[0] == 1729) cout << "StackPush_WhenPushing1729ToTheBeginning_PushesSuccessfully: PASS.\n";
    else cout << "StackPush_WhenPushing1729ToTheBeginning_PushesSuccessfully: FAIL.\n";
}
void StackPush_WhenPushing3NumbersToStackOfSize1_PushesSuccessfully() {
    Stack<int> stack{0};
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
void StackPop_WhenTaking3DoublesFromStack_TakesSuccessfully() {
    Stack<double> stack{3};
    stack[0] = 3; stack[1] = 2.718281828459045; stack[2] = -3.141592653589793238;
    double a{}, b{}, c{};
    try {
        stack >> c >> b >> a;
        bool verdict = (abs(c+3.141592653589793238)<0.0001) && (abs(b-2.718281828459045)<0.0001) && (abs(a-3)<0.0001);
        if(verdict) cout << "StackPop_WhenTaking3DoublesFromStack_TakesSuccessfully: PASS.\n";
        else cout << "StackPop_WhenTaking3DoublesFromStack_TakesSuccessfully: FAIL.\n";
    } catch(...) {
        cout << "StackPop_WhenTaking3DoublesFromStack_TakesSuccessfully: FAIL.\n";
    }
}
void StackPop_WhenTakingFromEmptyStack_ThrowsDomainError() {
    Stack<double> stack{1};
    stack[0] = 3;
    double a{}, b{};
    try{
        stack >> b >> a;
        cout << "StackPop_WhenTakingFromEmptyStack_ThrowsDomainError: FAIL: no exception.\n";
    } catch(domain_error) {
        cout << "StackPop_WhenTakingFromEmptyStack_ThrowsDomainError: PASS.\n";
    } catch(...) {
        cout << "StackPop_WhenTakingFromEmptyStack_ThrowsDomainError: FAIL with incorrect exception.\n";
    }
}
void StackAppropriate_WhenAppropriating_AppropriatesCorrectly() {
    Stack<double> stack1{1};
    Stack<double> stack2{1};
    stack1[0] = 3;
    stack1 << 5;
    stack2[0] = 7;
    try {
        stack2 = stack1;
        bool verdict = (abs(stack2[0] - 3) < 0.0001 && abs(stack2[1] - 5) < 0.0001);
        if(verdict) cout << "StackAppropriate_WhenAppropriating_AppropriatesCorrectly: PASS.\n";
        else cout << "StackAppropriate_WhenAppropriating_AppropriatesCorrectly: FAIL with incorrect values.\n";
    } catch(...) {
        cout << "StackAppropriate_WhenAppropriating_AppropriatesCorrectly: FAIL with exception.\n";
    }
}
void StackEquality_WhenCompairing2TheSame_ReturnsTrue() {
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
void StackLess_WhenUsingWithLongLong_ReturnsFalse() {
    Stack<long long> stack{1};
    stack << -1;
    bool verdict = (stack < nullptr);
    if(verdict) cout << "StackLess_WhenUsingWithLongLong_ReturnsFalse: FAIL.\n";
    else cout << "StackLess_WhenUsingWithLongLong_ReturnsFalse: PASS.\n";
}
void StackTaker_WhenTakingTheNeg1Element_ThrowOutOfRange() {
    Stack<long> stack{1};
    try{
        long i = stack[-1];
        cout << "StackTaker_WhenTakingTheNeg1Element_ThrowOutOfRange: FAIL: no exception.\n";
    } catch(out_of_range) {
        cout << "StackTaker_WhenTakingTheNeg1Element_ThrowOutOfRange: PASS.\n";
    }
    catch(...){
        cout << "StackTaker_WhenTakingTheNeg1Element_ThrowOutOfRange: FAIL with incorrect exception.\n";
    }
}
void StackTaker_WhenTakingThe0thElementAndItExists_TakesIt() {
    Stack<long> stack{1};
    try{
        stack[0] = 0;
        cout << "StackTaker_WhenTakingThe0thElementAndItExists_TakesIt: PASS.\n";
    } catch(...) {
        cout << "StackTaker_WhenTakingThe0thElementAndItExists_TakesIt: FAIL.\n";
    }
}
void CalculatorIsCorrect_WhenExpressionIsTwoPlusThree_ReturnsTrue() {
    Calculator calc{"2+3"};
    if(calc.isCorrect()) cout << "CalculatorIsCorrect_WhenExpressionIsTwoPlusThree_ReturnsTrue: PASS.\n";
    else cout << "CalculatorIsCorrect_WhenExpressionIsTwoPlusThree_ReturnsTrue: FAIL.\n";
}
void CalculatorIsCorrect_WhenExpressionIsMinus3Times1PlusLeft2Minus9RightDivideLeft5Divide9Right_ReturnsTrue() {
    Calculator calc{"-3*1+(2-9)/(5/8)"};
    if(calc.isCorrect()) cout << "CalculatorIsCorrect_WhenExpressionIsMinus3Times1PlusLeft2Minus9RightDivideLeft5Divide9Right_ReturnsTrue: PASS.\n";
    else cout << "CalculatorIsCorrect_WhenExpressionIsMinus3Times1PlusLeft2Minus9RightDivideLeft5Divide9Right_ReturnsTrue: FAIL.\n";
}
void CalculatorIsCorrect_WhenExpressionContainsStarAndMinusNear_ReturnsFalse() {
    Calculator calc{"0/0+0-(0*-0)"};
    if(!calc.isCorrect()) cout << "CalculatorIsCorrect_WhenExpressionContainsStarAndMinusNear_ReturnsFalse: PASS.\n";
    else cout << "CalculatorIsCorrect_WhenExpressionContainsStarAndMinusNear_ReturnsFalse: FAIL.\n";
}
void CalculatorEvaluate_WhenExpressionIfTwoPlusTwoTimesTwo_ReturnsSix() {
    Calculator calc{"2+2*2"};
    try {
        if(calc.evaluate() == 6) cout << "CalculatorEvaluate_WhenExpressionIfTwoPlusTwoTimesTwo_ReturnsSix: PASS.\n";
        else cout << "CalculatorEvaluate_WhenExpressionIfTwoPlusTwoTimesTwo_ReturnsSix: FAIL with wrong result.\n";
    } catch(...) {
        cout << "CalculatorEvaluate_WhenExpressionIfTwoPlusTwoTimesTwo_ReturnsSix: FAIL with exception.\n";
    }
}
void CalculatorEvaluate_WhenExpressionIf1MinusLeft22Plus6RightDivideLeft31Minus33Right_Returns15() {
    Calculator calc{"1-(22+6)/(31-33)"};
    try {
        if(calc.evaluate() == 15) cout << "CalculatorEvaluate_WhenExpressionIf1MinusLeft22Plus6RightDivideLeft31Minus33Right_Returns15: PASS.\n";
        else cout << "CalculatorEvaluate_WhenExpressionIf1MinusLeft22Plus6RightDivideLeft31Minus33Right_Returns15: FAIL with wrong result.\n";
    } catch(...) {
        cout << "CalculatorEvaluate_WhenExpressionIf1MinusLeft22Plus6RightDivideLeft31Minus33Right_Returns15: FAIL with exception.\n";
    }
}
void CalculatorEvaluate_WhenExpressionIsIncorrect_ThrowsIncorrectExpression() {
    Calculator calc{"(5+7/2"};
    try {
        calc.evaluate();
        cout << "CalculatorEvaluate_WhenExpressionIsIncorrect_ThrowsIncorrectExpression: FAIL: no exception.\n";
    } catch(string error) {
        if(error == "Incorrect expression") cout << "CalculatorEvaluate_WhenExpressionIsIncorrect_ThrowsIncorrectExpression: PASS.\n";
        else cout << "CalculatorEvaluate_WhenExpressionIsIncorrect_ThrowsIncorrectExpression: FAIL: wrong string exception \"" << error << "\".\n";
    } catch(...) {
        cout << "CalculatorEvaluate_WhenExpressionIsIncorrect_ThrowsIncorrectExpression: FAIL: non-string exception.\n";
    }
}

#endif