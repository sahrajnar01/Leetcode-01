class Solution {
public:
    int secondHighest(string s) {
        int secondLargest = -1;
        int largest = -1;
        for (char ch : s) {
            if (isdigit(ch)) {
                int digit = ch - '0';
                if (digit > largest) {
                    secondLargest = largest;
                    largest = digit;
                } else if (digit > secondLargest && digit < largest) {
                    secondLargest = digit;
                }
            }
        }

        return secondLargest;
    }
};