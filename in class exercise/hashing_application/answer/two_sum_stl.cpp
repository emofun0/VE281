#include <iostream>
#include <vector>
#include <unordered_map>

std::vector<int> twoSum(std::vector<int>& nums, int target) {
    std::unordered_map<int, int> numToIndex;

    for (int i = 0; i < nums.size(); ++i) {
        int complement = target - nums[i];

        // Check if the complement exists in the map
        if (numToIndex.find(complement) != numToIndex.end()) {
            // Return the indices of the two numbers that add up to the target
            return {numToIndex[complement], i};
        }

        // Add the current number and its index to the map
        numToIndex[nums[i]] = i;
    }

    // If no solution is found, return an empty vector
    return {};
}

int main() {
    std::vector<int> nums = {3, 1, 5, 7, 4, 9, 2};
    int target = 10;

    std::vector<int> result = twoSum(nums, target);

    if (!result.empty()) {
        std::cout << "Indices of the two numbers: " << result[0] << " and " << result[1] << std::endl;
        std::cout << "Numbers: " << nums[result[0]] << " and " << nums[result[1]] << std::endl;
    } else {
        std::cout << "No solution found." << std::endl;
    }

    return 0;
}
