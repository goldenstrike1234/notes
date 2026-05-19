#include <vector>
#include <algorithm>
#include <iostream>
using namespace std;

void dfs(vector<int>& nums, int index, int target, vector<int>& curr, vector<vector<int>>& result) {

    if (target == 0) {
        result.push_back(curr);
        return; // 
    }

    for (int i = index; i < nums.size(); i++) {

        if (nums[i] > target) break; 

        if (i > index && nums[i] == nums[i - 1]) continue; // avoid dupliactes

        curr.push_back(nums[i]);
        dfs(nums, i + 1, target - nums[i], curr, result);
        curr.pop_back();
    }
}

vector<vector<int>> subsetSum(vector<int>& nums, int target) {
    vector<vector<int>> result;
    vector<int> curr;

    sort(nums.begin(), nums.end());
    dfs(nums, 0, target, curr, result);

    return result;
}

int getValidInteger(string message) {
    string input;

    while (true) {
        cout << message;
        getline(cin, input);

        // Remove leading & trailing spaces
        input.erase(0, input.find_first_not_of(" \t"));
        input.erase(input.find_last_not_of(" \t") + 1);

        // Empty or only spaces
        if (input.empty()) {
            cout << "Invalid input. Empty or spaces only.\n";
            continue;
        }

        int i = 0;


        // Reject negative numbers
        if (input[0] == '-' ) {
            cout << "Negative numbers and zero  not allowed.\n";
            continue;
        }

        //  Allow optional +
        if (input[0] == '+') {
            if (input.size() == 1) {
                cout << "Invalid input.\n";
                continue;
            }
            i = 1;
        }

        bool valid = true;

        // Check all remaining characters are digits
        for (; i < input.size(); i++) {
            if (!isdigit(input[i])) {
                valid = false;
                break;
            }
        }

  if (valid) {
    int num = stoi(input);

    if (num <= 0) {
        cout << "Only values greater than 0 allowed.\n";
        continue;
    }

    return num;
}
        cout << "Invalid input. Enter integer only.\n";
    }
}

int main() {
    int n;

    while (true) {
        n = getValidInteger("Enter array size: ");
        if (n <= 0 || n > 200) {
            cout << "Size must be between 1 and 200.\n";
        } else {
            break;
        }
    }

    vector<int> arr;
    cout << "Enter " << n << " elements:\n";
    for (int i = 0; i < n; i++) {
        arr.push_back(getValidInteger("Element " + to_string(i) + ": "));
    }

    int target = getValidInteger("Enter target sum: ");

    vector<vector<int>> ans = subsetSum(arr, target);

    cout << "\nSubsets with sum = " << target << ":\n";

    if (ans.empty()) {
        cout << "No subset found.\n";
    } else {
        for (auto &vec : ans) {
            cout << "[ ";
            for (int x : vec) cout << x << " ";
            cout << "]\n";
        }
    }

    return 0;
}