#include <iostream>
#include <vector>
#include <unordered_map>

std::vector<int> twoSum(std::vector<int>& nums, int target) {
    std::unordered_map<int, int> numToIndex;
    for (auto num : nums) {
        numToIndex.push_back(num);
    }
    for (auto pair : numToIndex) {

    }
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
