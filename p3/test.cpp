#include "kdtree.hpp"

int main() {
    std::vector<std::pair<std::tuple<int, int>, int>> v;
    v = {{{1,1},2},{{3,3},4},{{5,5},6},{{7,7},8},{{9,9},10}};
    KDTree<std::tuple<int, int>, int> tree = KDTree<std::tuple<int, int>, int>(v);
    auto a = std::make_tuple(0,0,0);
    auto b = std::make_tuple(0,-8,4);
    if (a > b) {
        return 0;
    } else {
        return 1;
    }
}
