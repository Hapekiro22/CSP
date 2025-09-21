#include <iostream>
#include <vector>
#include <stack>

using namespace std;

int main() {

    int n;
    cin >> n;

    vector<long long> A(n, 0);
    for(int i = 0; i < n; ++i) {
        cin >> A[i];
    }

    vector<long long> B(n, 0);

    int count_min = 0;
    long long op_num_min = 1e9;

    for(int i = 0; i < n; i++) {
        long long baseline = A[i];

        long long mark = 0;
        long long op_num = 0;
        mark += abs(A[0] - baseline);

        stack<long long> mark_stack;
        mark_stack.push(mark);
        op_num++;

        for(int k = 1; k < n; k++) {
            if(abs(A[k] - baseline) > mark_stack.top()) {
                op_num += abs(A[k] - baseline) - mark_stack.top();
                mark_stack.push(abs(A[k] - baseline));
            }
            else {
                while(!mark_stack.empty() && abs(A[k] - baseline) < mark_stack.top()) {
                    mark_stack.pop();
                }
                if(mark_stack.empty() || abs(A[k] - baseline) > mark_stack.top()) {
                    mark_stack.push(abs(A[k] - baseline));
                    op_num += abs(A[k] - baseline) - (mark_stack.empty() ? 0 : mark_stack.top());
                }
            }
        }

        if(op_num < op_num_min) {
            op_num_min = op_num;
            count_min = 1;
        }
        else if(op_num == op_num_min) {
            count_min++;
        }
    }

    cout << op_num_min << endl << count_min << endl;
}