class Solution {
public:
    string kthDistinct(vector<string>& arr, int k) {
        unordered_map< string, int> freq;
        for(const string& s : arr){
            freq[s] +=1;
        }
        for(const string& s: arr){
            if(freq[s] ==1){
                k-=1;
                if(k==0){
                    return s;
                }
            }
        }
        return "";
    }
};