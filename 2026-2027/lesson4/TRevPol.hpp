#ifndef __TREVPOL__HPP__
#define __TREVPOL__HPP__

#include <cstddef>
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
            size_t* match = new size_t[expr.length() + 1]();
            bool hasErrors = false;
            size_t bracketCounter = 0;
            size_t matched = 0;

            for (size_t i = 0; i < expr.length(); i++) {
                if (expr[i] == '(') {
                    st.push(++bracketCounter);
                }
                else if (expr[i] == ')') {
                    bracketCounter++;
                    if (st.isEmpty()) {
                        cout << "Ошибка: " << bracketCounter << "-й скобке нет открывающей!" << endl;
                        hasErrors = true;
                    }
                    else {
                        match[st.pop()] = bracketCounter;
                        matched++;
                    }
                }
            }
            while (!st.isEmpty()) {
                cout << "Ошибка: скобке [" << st.pop() << "] нет закрывающей!" << endl;
                hasErrors = true;
            }

            cout << "Соответствия: \n";
            for (size_t i = 0; i < matched; i++)
                cout << i+1 << " : " << match[i+1] << endl;

            delete[] match;
            return !hasErrors;
        };

        string toPostfix(const string& expr) const {
            TStack<char> st(expr.length() + 1);
            string result = "";
            bool hasLetters = false;
            bool isPrevOp = true;

            for (size_t i = 0; i < expr.length(); i++) {
                char c = expr[i];
                if (c == ' ') continue;

                if ((c >= '0' && c <= '9') || (c >= 'a' && c <= 'z')) {
                    if (c >= 'a' && c <= 'z') hasLetters = true;

                    while (i < expr.length() && ((expr[i] >= '0' && expr[i] <= '9') || (expr[i] >= 'a' && expr[i] <= 'z'))) {
                        if (expr[i] >= 'a' && expr[i] <= 'z') hasLetters = true;
                        result += expr[i];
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
                    return result;
                }
            }

            while (!st.isEmpty()) {
                result += st.pop();
                result += ' ';
            }
            return result;
        };

        int evaluate(const string& postfix) const {
            int res;
            TStack<T> st(postfix.length() + 1);

            for (size_t i = 0; i < postfix.length(); i++) {
                char c = postfix[i];

                if (c == ' ') continue;

                if (c >= '0' && c <= '9') {
                    int num = 0;
                    while (i < postfix.length() && postfix[i] >= '0' && postfix[i] <= '9') {
                        num = num * 10 + (postfix[i] - '0');
                        i++;
                    }
                    i--;
                    st.push(num);
                }
                else if (isOp(c)) {
                    if (st.size() < 2) {
                        cout << "Ошибка: не хватает операндов!" << endl;
                        return 0;
                    }
                    int b = st.pop(), a = st.pop();
                    if (c == '+') st.push(a + b);
                    if (c == '-') st.push(a - b);
                    if (c == '*') st.push(a * b);
                    if (c == '/') {
                        if (b == 0) {
                            cout << "Ошибка: деление на ноль!" << endl;
                            return 0;
                        }
                        st.push(a / b);
                    }
                }
                else {
                    cout << "Недопустимый символ. Вычисление невозможно." << endl;
                    return 0;
                }
            }

            if (st.isEmpty()) {
                cout << "Ошибка: некорректное выражение!" << endl;
                return 0;
            }
            res = st.pop();
            cout << "Результат: " << res << endl;
            return res;
        };
};

#endif
