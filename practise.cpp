#include <iostream>
#include <string>
#include <algorithm>

using namespace std;

/*
 * Complete the 'lengthOfLastWord' function below.
 */

// ================= CODE AREA START =================
int lengthOfLastWord(string s) {
    // Write your code here
  int a=s.length();
  return a;
    
  
  
  
  
    
}
// ================= CODE AREA END =================

// DO NOT MODIFY THE CODE BELOW
int main() {
    string s;
    if (!getline(cin, s)) return 0;
    // Remove potential carriage return from Windows-style inputs
    if (!s.empty() && s.back() == '\r') s.pop_back();
    
    cout << lengthOfLastWord(s) << endl;
    return 0;
}

