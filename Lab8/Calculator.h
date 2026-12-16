/*
    Class Calculator is defined here.
    Calculator is int only.
*/

#ifndef CALCULATOR_H
#define CALCULATOR_H

#include <iostream>
#include <string>
#include <cctype> // library with isdigit()
#include <vector>
#include <sstream>
#include "Stack.h"

using namespace std;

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
    /*  We use this strategy:
        Make an array of available characters at the moment and a bracketsDifference.
        And range for the expression; return 0 iff bracketsDifference != 0 or there is inavailable character.
        '0', '1', '2', '3', '4', '5', '6', '7', '8', '9', '+', '-', '*', '/', '(', ')', total - 16
    */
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
    }
    // Evaluate method.
    int evaluate() {
        if(!(this->isCorrect())) throw string("Incorrect expression");
/*
    Plan:
    1) parse m_expression into values without brackets, making Stack superNumbers;
    2) if there are smth that was a bracket (collect this info in vector<bool>), evaluate() it (recursion);
    3) also make Stack<char> of operations between superNumbers;
    4) final evaluation shouldn't be difficult.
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
        for(int i = 0; i < vnumbers.size()/2; ++i) {
            swap(vnumbers[i], vnumbers[vnumbers.size()-1-i]);
        }
        for(int i = 0; i < vsymbols.size()/2; ++i) {
            swap(vsymbols[i], vsymbols[vsymbols.size()-1-i]);
        }
        // vsymbols.size() == vnumbers.size()-1
        for(int i = 0; i < vsymbols.size(); ++i) {
            if(vsymbols[i] == '*') {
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
            if(vsymbols[i] == '/') {
                for(int j = i; j < vsymbols.size()-1; j++) {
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
            if(vsymbols[i] == '+') {
                eval += vnumbers[i + 1];
            }
            else {
                eval -= vnumbers[i + 1];
            }
        }
        return eval;
    }
private:
    string m_expression;
};

#endif