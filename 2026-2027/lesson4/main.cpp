#include <iostream>
#include <string>
#include "TRevPol.hpp"

using namespace std;

int main() {
    TRevPol<double> calc;
    string expr, postfix;

    cout << "Введите выражение: ";
    cin >> expr;

    if (!calc.checkBrackets(expr)) {
        return 1;
    }

    postfix = calc.toPostfix(expr);

    cout << "Постфиксная форма: " << postfix << endl;

    calc.evaluate(postfix);

    return 0;
}
