#include <vector>
#include <utility>
#include <climits>
using namespace std;

class Solution{
private:
    void reverse(vector<int>& nums, int left, int right){
        while(left < right){
            swap(nums[left], nums[right]);
            ++left;
            --right;
        }
    }
public:
    void rotate(vector<int>& nums, int k){
        int n=static_cast<int> (nums.size());
        int Elements_to_reverseBack= k % n;
        reverse(nums, 0, n-1);
        reverse(nums, Elements_to_reverseBack, n-1);
        reverse(nums, 0, Elements_to_reverseBack-1);
    }
}; 






/*  // Time Limit Exceded. Bcz of : 10^5 * 10^5 (i.e, k x n).
class Solution {

public:
    void rotate(vector<int>& nums, int k) {
        int i=0;
        while(i < k){
            int m=nums.size()-1;
            int temp=nums[m];
            while(m >0){
                nums[m]=nums[m-1];
                --m;
            }
            nums[0]=temp;
            ++i;
        }
    }
};
*/