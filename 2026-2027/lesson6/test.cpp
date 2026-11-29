#include <iostream>
#include <sstream>
#include <string>
#include "TList.hpp"

using namespace std;

int passed = 0;
int failed = 0;

void check(bool cond, const string& name) {
    if (cond) {
        passed++;
        cout << "[OK]   " << name << endl;
    } else {
        failed++;
        cout << "[FAIL] " << name << endl;
    }
}

template <typename T>
string str(const TList<T>& list) {
    ostringstream out;
    out << list;
    return out.str();
}

int main() {
    cout << "Тестирование TList\n\n";

    TList<int> empty;
    check(empty.isEmpty(), "новый список пустой");
    check(empty.getLength() == 0, "длина нового списка равна 0");
    check(str(empty) == " ", "пустой список не печатает элементов");

    {
        TList<int> temp;
    }
    check(true, "деструктор пустого списка не падает");

    TList<int> a;
    a.add(1);
    a.add(2);
    a.add(3);
    check(a.getLength() == 3, "после 3 add длина равна 3");
    check(str(a) == " 1 2 3 ", "add в конец сохраняет порядок 1 2 3");
    check(a[0] == 1 && a[1] == 2 && a[2] == 3, "operator[] читает элементы");

    a.add(0, 0);
    check(str(a) == " 0 1 2 3 ", "add(el, 0) вставляет в начало");
    a.add(5, a.getLength());
    check(str(a) == " 0 1 2 3 5 ", "add(el, длина) вставляет в конец");
    a.add(9, 2);
    check(str(a) == " 0 1 9 2 3 5 ", "add(el, 2) вставляет в середину");
    check(a.getLength() == 6, "длина после вставок равна 6");
    check(a.add(777) == 777, "add возвращает добавленный элемент");
    a.pop();

    a[2] = 99;
    check(a[2] == 99, "operator[] изменяет элемент");
    a[2] = 9;

    check(a.pop() == 5, "pop() без аргумента удаляет последний элемент");
    check(str(a) == " 0 1 9 2 3 ", "список после pop() последнего");
    check(a.pop(0) == 0, "pop(0) удаляет первый элемент");
    check(str(a) == " 1 9 2 3 ", "список после pop(0)");
    check(a.pop(1) == 9, "pop(1) удаляет элемент из середины");
    check(str(a) == " 1 2 3 ", "список после pop(1)");
    check(a.pop(-1) == 3, "pop(-1) удаляет последний элемент");
    check(a.getLength() == 2, "pop уменьшает длину");

    a.pop();
    a.pop();
    check(a.isEmpty(), "после удаления всех элементов список пуст");
    a.add(7);
    check(str(a) == " 7 ", "add работает после опустошения списка");

    TList<int> b;
    b.add(1);
    b.add(2);
    TList<int> c(b);
    c.add(3);
    c[0] = 100;
    check(str(b) == " 1 2 ", "копия не меняет оригинал");
    check(str(c) == " 100 2 3 ", "копия изменяется независимо от оригинала");
    check(c.getLength() == 3 && b.getLength() == 2, "длины оригинала и копии корректны");

    TList<int> d;
    d.add(42);
    d = b;
    check(str(d) == " 1 2 ", "operator= заменяет старое содержимое");
    d = d;
    check(str(d) == " 1 2 ", "самоприсваивание безопасно");

    ostringstream out;
    out << b;
    check(out.str() == " 1 2 ", "operator<< пишет в переданный поток");

    TList<int> big;
    for (int i = 0; i < 1000; i++)
        big.add(i);
    check(big.getLength() == 1000, "после 1000 add длина равна 1000");

    bool ordered = true;
    for (int i = 0; i < 1000; i++) {
        if (big[i] != i) {
            ordered = false;
            break;
        }
    }
    check(ordered, "1000 элементов читаются по индексам");

    for (int i = 0; i < 1000; i++)
        big.pop();
    check(big.isEmpty(), "после 1000 pop список пуст");

    TList<string> words;
    words.add(string("hello"));
    words.add(string("world"));
    check(str(words) == " hello world ", "TList<string> работает");
    check(words.pop() == "world", "TList<string> pop возвращает строку");

    cout << "\nИтог: " << passed << " успешно, " << failed << " провалено" << endl;

    return failed == 0 ? 0 : 1;
}
