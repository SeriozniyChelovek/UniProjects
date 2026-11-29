#ifndef __TREVPOL__HPP__
#define __TREVPOL__HPP__

#include <iostream>
#include <string>
#include "../lesson3/TStack.hpp"

using namespace std;

template <typename T>
class TRevPol {
    bool isOp(char c) const {
        return c == '+' || c == '-' || c == '*' || c == '/';
    };
    int getPriority(char op) const {
        return (op == '+' || op == '-') ? 1 : (op == '*' || op == '/') ? 2 : 0;
    };

    public:
        bool checkBrackets(const string& expr) const {
            TStack<int> st(expr.length() + 1);
            int* match = new int[expr.length() + 1]();
            bool hasErrors = false;
            bool hasBrackets = false;
            int bracketCounter = 0;

            for (size_t i = 0; i < expr.length(); i++) {
                if (expr[i] == '(') {
                    hasBrackets = true;
                    bracketCounter++;
                    st.push(static_cast<int>(i));
                }
                else if (expr[i] == ')') {
                    hasBrackets = true;
                    bracketCounter++;

                    if (st.isEmpty()) {
                        cout << "Ошибка: " << bracketCounter << "-й скобке нет открывающей!" << endl;
                        hasErrors = true;
                    }
                    else {
                        int openPos = st.pop();
                        int closePos = static_cast<int>(i);

                        match[openPos] = closePos;
                        match[closePos] = openPos;
                    }
                }
            }

            while (!st.isEmpty()) {
                int openPos = st.pop();
                cout << "Ошибка: скобке [" << (openPos + 1) << "] нет закрывающей!" << endl;
                hasErrors = true;
            }

            if (hasBrackets) {
                cout << "\nСоответствие скобок:" << endl;
                int currentBracket = 0;
                for (size_t i = 0; i < expr.length(); i++) {
                    if (expr[i] == '(' || expr[i] == ')') {
                        currentBracket++;
                        if (expr[i] == '(') {
                            int closePos = match[i];
                            if (closePos != 0) {
                                int pairBracketNum = 0;
                                int tempCounter = 0;
                                for (size_t j = 0; j <= closePos; j++) {
                                    if (expr[j] == '(' || expr[j] == ')') tempCounter++;
                                }
                                pairBracketNum = tempCounter;

                                cout << currentBracket << " скобке [" << (i + 1) << "] соответствует " << pairBracketNum << " [" << (closePos + 1) << "]" << endl;
                            }
                            else {
                                cout << currentBracket << " скобке [" << (i + 1) << "] нет пары." << endl;
                            }
                        }
                    }
                }
            }
            else {
                cout << "В выражении нет скобок." << endl;
            }

            delete[] match;
            return !hasErrors;
        };

        bool toPostfix(const string& expr, string& result, bool& hasLetters) const {
            TStack<char> st(expr.length() + 1);
            result = "";
            hasLetters = false;
            bool isPrevOp = true;

            for (size_t i = 0; i < expr.length(); i++) {
                char c = expr[i];
                if (c == ' ') continue;

                if ((c >= '0' && c <= '9') || c == '.' || c == ',' || (c >= 'a' && c <= 'z')) {
                    if (c >= 'a' && c <= 'z') hasLetters = true;

                    while (i < expr.length() && ((expr[i] >= '0' && expr[i] <= '9') || expr[i] == '.' || expr[i] == ',' || (expr[i] >= 'a' && expr[i] <= 'z'))) {
                        if (expr[i] >= 'a' && expr[i] <= 'z') hasLetters = true;
                        result += (expr[i] == ',') ? '.' : expr[i];
                        i++;
                    }
                    result += ' ';
                    i--;
                    isPrevOp = false;
                }
                else if (c == '(') {
                    st.push(c);
                    isPrevOp = true;
                }
                else if (c == ')') {
                    while (!st.isEmpty() && st.getTop() != '(') {
                        result += st.pop();
                        result += ' ';
                    }
                    st.pop();
                    isPrevOp = false;
                }
                else if (isOp(c)) {
                    if (c == '-' && isPrevOp) result += "0 ";
                    while (!st.isEmpty() && getPriority(st.getTop()) >= getPriority(c)) {
                        result += st.pop();
                        result += ' ';
                    }
                    st.push(c);
                    isPrevOp = true;
                }
                else {
                    cout << "Ошибка: недопустимый символ '" << c << "'!" << endl;
                    return false;
                }
            }

            while (!st.isEmpty()) {
                result += st.pop();
                result += ' ';
            }
            return true;
        };

        bool evaluate(const string& postfix, T& res) const {
            TStack<T> st(postfix.length() + 1);

            for (size_t i = 0; i < postfix.length(); i++) {
                char c = postfix[i];
                if (c == ' ') continue;

                if ((c >= '0' && c <= '9') || c == '.') {
                    T num = 0, frac = 0, divisor = 1;
                    bool isFrac = false;
                    while (i < postfix.length() && ((postfix[i] >= '0' && postfix[i] <= '9') || postfix[i] == '.')) {
                        if (postfix[i] == '.') isFrac = true;
                        else if (!isFrac) num = num * 10 + (postfix[i] - '0');
                        else {
                            frac = frac * 10 + (postfix[i] - '0');
                            divisor *= 10;
                        }
                        i++;
                    }
                    i--;
                    st.push(num + frac / divisor);
                }
                else if (isOp(c)) {
                    if (st.size() < 2) {
                        cout << "Ошибка: не хватает операндов!" << endl;
                        return false;
                    }
                    T b = st.pop(), a = st.pop();
                    if (c == '+') st.push(a + b);
                    if (c == '-') st.push(a - b);
                    if (c == '*') st.push(a * b);
                    if (c == '/') {
                        if (b == 0) {
                            cout << "Ошибка: деление на ноль!" << endl;
                            return false;
                        }
                        st.push(a / b);
                    }
                }
            }

            if (st.size() != 1) {
                cout << "Ошибка: некорректное выражение!" << endl;
                return false;
            }
            res = st.pop();
            return true;
        };
};

#endif
