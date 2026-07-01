#include <iostream>
#include <string>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    string s;

    if (!(cin >> n >> s)) return 0;

    int min_open = 0;
    int max_open = 0;

    for (int i = 0; i < n; i++) {
        if (s[i] == '(') {
            min_open++;
            max_open++;
        } 
        else if (s[i] == ')') {
            min_open--;
            max_open--;
        } 
        else if (s[i] == '?') {
            min_open--;
            max_open++;
        }

        if (max_open < 0) {
            cout << "No\n";
            return 0;
        }

        // 수정된 부분 : 0이 아니라 parity에 맞는 최솟값으로 클램핑
        if (min_open < 0) {
            min_open = (i + 1) % 2;
        }
    }

    if (min_open == 0) {
        cout << "Yes\n";
    } else {
        cout << "No\n";
    }

    return 0;
}