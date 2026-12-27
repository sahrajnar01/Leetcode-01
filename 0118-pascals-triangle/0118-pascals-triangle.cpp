class Solution {
public:
    vector<vector<int>> generate(int numRows) {
        vector<int> prevRow;
        vector<vector<int>> finalRows;

        // if(numRows == 0){
        //     return NULL;
        // }
        // else
         if(numRows == 1){
            prevRow.push_back(1);
            finalRows.push_back(prevRow);
            return finalRows;
        }
        int i=0;
        while(i < numRows){
            if(i==0){ 
                prevRow.push_back(1);
                finalRows.push_back(prevRow);
            }
            else if(i==1){
                prevRow.push_back(1);
                finalRows.push_back(prevRow);
            }else{
                int prevRowSize = static_cast<int>(prevRow.size()) ;
                vector<int> currentRow( prevRowSize + 1, 0);
                int k=0;
                currentRow[k]=prevRow[0];
                currentRow[prevRowSize]=prevRow[0];
                ++k;
                while(k < i){
                    currentRow[k]=prevRow[k-1]+prevRow[k];
                    ++k;
                }
                prevRow=currentRow;
                finalRows.push_back(currentRow);
            }
            ++i;
        }
        return finalRows;
    }
};