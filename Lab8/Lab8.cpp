#include <iostream>
#include <string>
#include <thread>
#include <chrono>
// #include "Stack.h"
#include "Calculator.h"
#include "test.h"

using namespace std;

int main() {
    cout << "\nPlease, write an expression.\n";
    string expression;
    cin >> expression;
    Calculator calc;
    calc.obtainExpression(expression);
    if(calc.isCorrect()) {
        cout << "Congratulations! This is correct expression!\nIts value is ";
        int eval = calc.evaluate();
        cout << eval << ".\n\n";
    } else {
        cout << "Oh no! We think this expression is incorrect!\n";
    }
    /*
        The following code gives user time to read messages.
        It looks wonderful when is seen in console/terminal.
        It is based on properties of char(8).
        Might not working on some platforms. Expected to see a ticking timer for 10 second.
        We should say that it only looks so for a human; computers will see just some bytes withou dinamicity.
    */
    cout << "Tests will run in: 10.";
    this_thread::sleep_for(chrono::seconds(1));
    cout << "\b\b\b\b 9. \b";
    this_thread::sleep_for(chrono::seconds(1));
    cout << "\b\b8.";
    this_thread::sleep_for(chrono::seconds(1));
    cout << "\b\b7.";
    this_thread::sleep_for(chrono::seconds(1));
    cout << "\b\b6.";
    this_thread::sleep_for(chrono::seconds(1));
    cout << "\b\b5.";
    this_thread::sleep_for(chrono::seconds(1));
    cout << "\b\b4.";
    this_thread::sleep_for(chrono::seconds(1));
    cout << "\b\b3.";
    this_thread::sleep_for(chrono::seconds(1));
    cout << "\b\b2.";
    this_thread::sleep_for(chrono::seconds(1));
    cout << "\b\b1.";
    this_thread::sleep_for(chrono::seconds(1));
    cout << "\b\bnow.\n\n";
    test();
}