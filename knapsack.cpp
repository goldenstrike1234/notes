#include<iostream>
#include<vector>
using namespace std;

struct Node{
    int profit;
    int count;
};

Node better(Node a, Node b){
    if(a.profit > b.profit) return a;
    if(a.profit < b.profit) return b;
    return (a.count < b.count) ? a : b;
}

vector<vector<Node>> dp;


Node solve(int i, int w, vector<int>& profit, vector<int>& weight){
    if(i == 0 || w == 0) return {0,0};

    if(dp[i][w].profit!=-1) return dp[i][w];

    Node notTake = solve(i-1, w, profit, weight);

    Node take = {0,0};
    if(weight[i-1] <= w){
        Node prev = solve(i-1, w - weight[i-1], profit, weight);
        take.profit = profit[i-1] + prev.profit;
        take.count = 1 + prev.count;
    }

    dp[i][w] = better(notTake, take);
    

    return dp[i][w];
}

void printItems(int i, int w, vector<int>& profit, vector<int>& weight){
    cout << "\nItems selected:\n";
    while(i > 0 && w > 0){
        Node curr = solve(i, w, profit, weight);
        Node prev = solve(i-1, w, profit, weight);

        if(curr.profit != prev.profit || curr.count != prev.count){
            cout << "Item " << i << " FULL\n";
            w -= weight[i-1];
        }
        i--;
    }
}

int getValidInteger(string message){
    string input;
    int num;

    while(true){
        cout << message;
        getline(cin, input);

        if(input.empty()){
            cout << "Invalid input. Empty string.\n";
            continue;
        }

        int i = 0;
        if(input[0] == '-'){
            if(input.size() == 1){
                cout << "Invalid input.\n";
                continue;
            }
            i = 1;
        }

        bool valid = true;
        for(; i < input.size(); i++){
            if(input[i] < '0' || input[i] > '9'){
                valid = false;
                break;
            }
        }

        if(valid){
            num = stoi(input);
            return num;
        } else {
            cout << "Invalid input. Enter integer only.\n";
        }
    }
}

int main(){
    

    int n;
    while(true){
        n = getValidInteger("Enter number of items: ");
        if(n <= 0) cout << "Number of items must be > 0\n";
        else break;
    }

    vector<int> profit(n), weight(n);

    cout << "\nEnter profits:\n";
    for(int i = 0; i < n; i++){
        profit[i] = getValidInteger("Profit of item " + to_string(i+1) + ": ");
    }

    cout << "\nEnter weights:\n";
    for(int i = 0; i < n; i++){
        while(true){
            weight[i] = getValidInteger("Weight of item " + to_string(i+1) + ": ");
            if(weight[i] <= 0) cout << "Weight must be > 0\n";
            else break;
        }
    }

    int W;
    while(true){
        W = getValidInteger("\nEnter knapsack capacity: ");
        if(W <= 0) cout << "Capacity must be > 0\n";
        else break;
    }

    dp.assign(n+1, vector<Node>(W+1, {-1,-1}));

    Node ans = solve(n, W, profit, weight);

    printItems(n, W, profit, weight);

    cout << "\n===== RESULT =====\n";
    cout << "Maximum Profit = " << ans.profit << endl;
    cout << "Minimum Items Used = " << ans.count << endl;

    return 0;
}