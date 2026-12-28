class Solution {
public:
    int minLights(vector<int>& lights) {
        int n= lights.size();
        vector<int> diff(n+1,0);

        for(int i=0; i<n; ++i){
            if(lights[i] >0){
                int L= max(0, i-lights[i]);
                int R =min(n-1, i+lights[i]);
                diff[L]+=1;
                diff[R+1] -=1;
            }
        }
        // Single left-to-right greedy sweep
        int active = 0;         // Running sum of active existing lights
        int coveredUntil =-1;   // Farthest index lit by an added bulb.
        int added =0;

        for (int i = 0; i < n; ++i) {
            active += diff[i];  // Always update so no bookmarks are skipped
            if (active > 0 || i <= coveredUntil) {
                continue;
            }

            // Position i is dark: place a bulb at i + 1 to cover [i, i + 1, i + 2]
            added++;
            coveredUntil = i + 2;
        }

        return added;

    } 
};