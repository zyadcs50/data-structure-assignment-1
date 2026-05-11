#include <iostream>
#include <stack>
#include <string>
using namespace std;

class Calculator {
private:
    stack<int> st;
    int result;
    int sign;

public:
    Calculator() {
        result = 0;
        sign = 1;
    }

    int evaluate(string s) {
        result = 0;
        sign = 1;

        for (int i = 0; i < s.length(); i++) {
            char c = s[i];

            if (isdigit(c)) {
                int num = 0;
                while (i < s.length() && isdigit(s[i])) {
                    num = num * 10 + (s[i] - '0');
                    i++;
                }
                result += sign * num;
                i--;

            }
            else if (c == '+') {
                sign = 1;

            }
            else if (c == '-') {
                sign = -1;

            }
            else if (c == '(') {
                st.push(result);
                st.push(sign);
                result = 0;
                sign = 1;

            }
            else if (c == ')') {
                result *= st.top();
                st.pop();

                result += st.top();
                st.pop();
            }
        }

        return result;
    }
};

int main() {
    Calculator calc;
    string s = "(1+(4+5+2)-3)+(6+8)";
    cout << calc.evaluate(s) << endl; // Output: 23
    return 0;
}