#include <iostream>
#include <vector>
#include <stack>
using namespace std;

class NextGreater {
public:
    vector<int> getGreater(vector<int> nums) {
        int n = nums.size();

        vector<int> result; 

        for (int i = 0; i < n; i++) {
            result.push_back(-1); // initial value for the result 
        }

        stack<int> st; 

        for (int i = 0; i < 2 * n; i++) {
            int current = nums[i % n]; // % to be circular 

            while (!st.empty() && nums[st.top()] < current) {
                result[st.top()] = current; // Save to result
                st.pop(); // remove from Stack 
            }

            if (i < n) { // push indices only in first pass to avoid duplicates
                st.push(i); 
            }
        }

        return result;
    }
};

int main() {
    NextGreater ng;

    vector<int> nums = { 1,2,3,4,3 };
    vector<int> result = ng.getGreater(nums);

    for (int x : result) {
        cout << x << " ";
    }

    return 0;
}