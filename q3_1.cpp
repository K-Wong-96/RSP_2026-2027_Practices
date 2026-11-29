#include <iostream>
#include <string>
#include <stack>
using namespace std;

bool isBalanced(string expression) {
    // store the position of opening brackets in a stack
    stack<int> s;

    for (int i = 0; i < expression.length(); i++) {
        // if encounter "(", push into stack
        if (expression[i] == '(') {
            s.push(i);
        } else if (expression[i] == ')') {
            // if stack is empty, invalid bracket
            if (s.empty()) {
                cout << "Invalid ')' syntax at position" << i << endl;
                return false;
            }

            // if stack not empty, pop the latest '(' stored in the stack
            s.pop();
        }
    }

    // if stack is not empty, invalid, brackets are not closed properly 
    if (!s.empty()) {
        cout << "Invalid '(' syntax at position " << s.top() << endl;
        return false;
    }

    return true;
}

int main() {
    string str = "()()())";

    if (isBalanced(str)) {
        cout << "Balanced" << endl;
    } else {
        cout << "Not balanced" << endl;
    }
}