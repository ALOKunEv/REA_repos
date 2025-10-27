#include <iostream>
#include <vector>
using namespace std;

class Solution {
public:

    vector<int> twoSum(vector<int>& nums, int target) {

        int i = 0;
        vector<int> result;
        bool F = true;

        while (i < nums.size() and F) {

            int Lend = 0;
            int Rend = nums.size() - 1;

            while (Lend <= Rend and F) {
                int midValue = Lend + ((Rend - Lend) / 2);


                if (i == midValue) continue;
                if (nums[i] + nums[midValue] == target) {


                    result.emplace_back(i);
                    result.emplace_back(midValue);
                    F = false;
                }
                else if (nums[i] + nums[midValue] > target) {
                    Rend = midValue - 1;
                }
                else {
                    Lend = midValue + 1;
                }

            }
            i++;
        }
        return result;
    }
};


int main() {
    vector<int> test = {3,3};
    Solution sol;
    vector<int> answer = sol.twoSum(test, 6); 
    for (int i = 0; i < 2; i++) {
        cout << answer[i] << endl;
    }
}