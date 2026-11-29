#include <iostream>
#include "TStack.hpp"
#include "TQueue.hpp"

using namespace std;

int main() {
    cout << "TStack\n" << endl;

    TStack<int> s1(5);

    cout << "s1(5): isEmpty = " << s1.isEmpty() << ", isFull = " << s1.isFull() << endl;

    s1.push(1); s1.push(2); s1.push(3);
    cout << "s1 после push(1), push(2), push(3): " << s1 << endl;
    cout << "s1: isEmpty = " << s1.isEmpty() << ", isFull = " << s1.isFull() << endl;

    cout << "pop: " << s1.pop() << endl;
    cout << "s1 после pop: " << s1 << endl;

    s1.push(4);
    cout << "s1 после s1.push(4): " << s1 << endl;

    cout << "\nTQueue\n" << endl;

    TQueue<int> q1(4), q2;

    cout << "q1(4): isEmpty = " << q1.isEmpty() << ", isFull = " << q1.isFull() << endl;

    q1.push(1); q1.push(2); q1.push(3);
    cout << "q1 после push(1), push(2), push(3): " << q1 << endl;

    cout << "pop: " << q1.pop() << endl;
    cout << "q1 после pop: " << q1 << endl;

    q1.push(4);
    cout << "q1 после push(4) (закольцовывание): " << q1 << endl;

    q1.push(5);
    cout << "q1 после push(5): " << q1 << endl;
    cout << "q1: isEmpty = " << q1.isEmpty() << ", isFull = " << q1.isFull() << endl;
    cout << "q1.getTop(): " << q1.getTop() << endl;

    TQueue<int> q3 = q1;
    cout << "q3 (копия q1): " << q3 << endl;

    q2 = q1;
    cout << "q2 = q1: " << q2 << endl;

    q1.pop();
    cout << "q1 после pop: " << q1 << endl;
    cout << "q3 не изменился: " << q3 << endl;
    cout << "q2 не изменился: " << q2 << endl;

    return 0;
}
