class Solution {
public:
    vector<int> toggleLightBulbs(vector<int>& bulbs) {
        vector<bool> on(101, false);  //0-indexed unused, though for using 100th bulb to get on[100] which won't be possible if we use on(100, false) as this goes through 0 till 99. 
        for(int b : bulbs){
            on[b]= !on[b];    //for every encounter, toggle the flag as true/false..
        }

        vector<int> result;
        for(int i=1; i<=100; ++i){          // 1-indexed bulbs array will be given. And will pass the ith buld sorted .
            if(on[i]){
                result.push_back(i);
            }

        }
        return result;
    }
};