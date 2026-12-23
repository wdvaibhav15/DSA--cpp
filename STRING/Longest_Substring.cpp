#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

int lengthOfLongestSubstring(const string& s) {
    vector<int> lastSeen(256, -1); // last index of each ASCII char
    int left = 0;
    int best = 0;

    for (int right = 0; right < static_cast<int>(s.size()); ++right) {
        unsigned char ch = static_cast<unsigned char>(s[right]);
        if (lastSeen[ch] >= left) {
            left = lastSeen[ch] + 1;
        }
        lastSeen[ch] = right;
        best = max(best, right - left + 1);
    }

    return best;
}

int main() {
    cout << lengthOfLongestSubstring("abcabcbb") << "\n"; // 3 ("abc")
    cout << lengthOfLongestSubstring("bbbbb") << "\n";    // 1 ("b")
    cout << lengthOfLongestSubstring("pwwkew") << "\n";   // 3 ("wke")
    return 0;
}