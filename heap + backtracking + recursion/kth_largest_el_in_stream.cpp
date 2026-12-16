
#include <bits/stdc++.h>
using namespace std;

int main() {
    int k = 3;

    vector<int> nums = {4, 5, 8, 2};

    priority_queue<int, vector<int>, greater<int>> pq;

    // Insert initial elements
    for (int num : nums) {
        pq.push(num);

        if (pq.size() > k) {
            pq.pop();
        }
    }

    // Add new elements to the stream
    vector<int> stream = {3, 5, 10, 9, 4};

    for (int val : stream) {
        pq.push(val);

        if (pq.size() > k) {
            pq.pop();
        }

        cout << pq.top() << endl;
    }

    return 0;
}
