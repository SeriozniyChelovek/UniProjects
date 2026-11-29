#include <iostream>
#include <string>
#include "TRevPol.hpp"

using namespace std;

int main() {
    TRevPol<double> calc;
    string expr, postfix;
    bool hasLetters = false;
    double res = 0;

    cout << "Введите выражение: ";
    getline(cin, expr);

    if (!calc.checkBrackets(expr) || !calc.toPostfix(expr, postfix, hasLetters)) {
        return 1;
    }

    cout << "Постфиксная форма: " << postfix << endl;

    if (!hasLetters && calc.evaluate(postfix, res)) {
        cout << "Результат: " << res << endl;
    }

    return 0;
}
