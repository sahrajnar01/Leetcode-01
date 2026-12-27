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


// DP- Classic Solution.[Bottom-Up].
// class Solution {
// public:
//     vector<vector<int>> generate(int numRows) {
//         vector<vector<int>> finalRows;
//         finalRows.reserve(numRows);

//         for (int i = 0; i < numRows; ++i) {
//             vector<int> row(i + 1, 1); // edges are already 1

//             for (int j = 1; j < i; ++j) {
//                 row[j] = finalRows[i - 1][j - 1] + finalRows[i - 1][j];
//             }

//             finalRows.push_back(move(row));
//         }

//         return finalRows;
//     }
// };


// // 2. In-Place / Shifted-Row DP
// // Start each row with 1s (or copy the previous row and add a trailing 1), then update interior indices from right to left—or pad 0s at both ends of a rolling buffer so boundary if/else checks disappear:
// class Solution {
// public:
//     vector<vector<int>> generate(int numRows) {
//         vector<vector<int>> ans;
//         vector<int> row;

//         for (int i = 0; i < numRows; ++i) {
//             row.push_back(1); // new end is 1
//             for (int j = static_cast<int>(row.size()) - 2; j >= 1; --j) {
//                 row[j] += row[j - 1];
//             }
//             ans.push_back(row);
//         }
//         return ans;
//     }
// };
