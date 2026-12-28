// Transpose + reverse the Rows : Clockwise(90 degree Rotation)
// Transpose + Swap the Rows vertically from the extremes to the central in n/2 itertions : Anti-Clockwise(90 degree Rotation)

class Solution{
public:
    void rotate(vector<vector<int>>& matrix){
        int n= static_cast<int> (matrix.size());
        for(int i=0; i<n; ++i ){
            for(int j =i+1; j<n; ++j){
                swap(matrix[i][j] , matrix[j][i]);
            }
        }
        for(int i=0; i<n; ++i){
            reverse(matrix[i].begin(), matrix[i].end());
        }

        // // Step 2: Reverse column order (swap rows from top and bottom)
        // for (int i = 0; i < n / 2; ++i) {
        //     swap(matrix[i], matrix[n - 1 - i]);
        // }

    }
};

// Just Playing on Coordinates.

// class Solution {
// public:
//     void rotate(vector<vector<int>>& matrix) {
//         int rows=matrix.size();
//         int cols=rows; // n x n matrix 2D.
//         vector<int> tempColumn(rows,0);
//         // tempColumn=matrix[rows-1];
//         for(int i=0; i<rows; ++i){
//             tempColumn[i]=matrix[i][0];
//             matrix[i][0] = matrix[rows-1][i];
//         }
//         int tempVar =0;
//         for(int i=rows-1, j=0; i>=0 && j< rows; --i, ++j){
//             tempVar= tempColumn[i];
//             tempColumn[i]= matrix[0][j];
//             matrix[0][j] = tempVar;
//         }

//     }
// };