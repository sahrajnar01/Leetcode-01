// 2. Follow-Up Code 2: Streaming Input (Bits Arriving One at a Time)
// Maintains only two integer counters (currentStreak and maxStreak) without storing the entire stream in memory (O(1) space).

class MaxConsecutiveOnesStream {
private:
    int currentStreak = 0;
    int maxStreak = 0;

public:
    void nextBit(int bit) {
        if (bit == 1) {
            ++currentStreak;
            if (maxStreak < currentStreak) {
                maxStreak = currentStreak;
            }
        } else {
            currentStreak = 0;
        }
    }

    int getMaxConsecutiveOnes() const {
        return maxStreak;
    }
};
