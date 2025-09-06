#include <iostream>
#include "sort.hpp"
#include <algorithm>
#include <cmath>
#define FLOAT_COMPARE_THRESHOlD 0.001
#define OVERFLOW_THRESHOLD (-10000000000)

using namespace std;

typedef struct Coordinate{
    long long x;
    long long y;
} Coord;

void readCoord(istream &is, Coordinate &p) {
    is >> p.x >> p.y;
}

void printCoord(ostream &os, Coordinate &p) {
    os << p.x << " " << p.y << endl;
}

long long ccw(const Coordinate p1, const Coordinate p2, const Coordinate p3) {
    return (p2.x - p1.x)*(p3.y - p1.y) - (p2.y - p1.y)*(p3.x - p1.x);
}

int compY(const Coordinate p1, const Coordinate p2) {
    if (p1.y == p2.y) {
        return p1.x < p2.x;
    } else {
        return p1.y < p2.y;
    }
}

long double angle(const Coordinate p1, const Coordinate p2) {
    return atan2((p2.y - p1.y), (p2.x - p1.x));
}

void sortP0(vector<Coordinate> &v) {
    vector<Coordinate> empty;
    Coordinate p0 = v[0];
    for (auto item : v) {
        //cout << "new" << endl;
        if (item.x == p0.x and item.y == p0.y) { continue; }
        if (empty.empty()) { empty.push_back(item); } else {
            for (auto added = empty.begin(); added != empty.end(); added++) {
                //cout << "Comparing: " << endl;
                //printCoord(cout, item);
                //printCoord(cout, *added);
                long double angle_item = angle(p0, item);
                long double angle_added = angle(p0, *added);
                //cout << "item: " << angle_item << endl;
                //cout << "added: " << angle_added << endl;
                if (angle_item > angle_added) {
                    if (added + 1 == empty.end()) {
                        empty.push_back(item);
                        break;
                    }
                    continue;
                } else if (abs(angle_item - angle_added) < FLOAT_COMPARE_THRESHOlD) {
                    //cout << endl << "equal! deleting..." << endl;
                    *added = item;
                    break;
                } else {
                    //cout << endl << "larger! inserting..." << endl;
                    empty.insert(added, item);
                    break;
                }
            }
        }
    }
    v.swap(empty);
    v.insert(v.begin(), p0);
}

void Graham(vector<Coordinate> &vin, vector<Coordinate> &vout) {
    sort(vin.begin(), vin.end(), compY);
    sortP0(vin);
    /*cout << endl;
    for (auto item : vin) {
        printCoord(cout, item);
    }*/

    for (auto p : vin) {
        while (vout.size() > 1 and ccw(*(vout.end() - 2), *(vout.end() - 1), p) <= 0) {
            /*cout << endl << "calculate: " << endl;
            cout << "old coordinate 1: "; printCoord(cout, *(vout.end() - 2));
            cout << "old coordinate 2: "; printCoord(cout, *(vout.end() - 1));
            cout << "new coordinate: "; printCoord(cout, p);
            cout << "result is: " << ccw(*(vout.end() - 2), *(vout.end() - 1), p) << endl;*/
            vout.pop_back();
        }
        vout.push_back(p);
    }
    if (vout.size() > 2 and ccw(*(vout.end() - 2), *(vout.end() - 1), *vout.begin()) <= 0\
        and ccw(*(vout.end() - 2), *(vout.end() - 1), *vout.begin()) > OVERFLOW_THRESHOLD) {
        vout.pop_back();
    }
}

int main() {
    int N;
    cin >> N;
    if (N == 0) { return 0; }
    vector<Coordinate> original(N);
    for (int i = 0; i < N; i++) {
        readCoord(cin, original[i]);
    }
    vector<Coordinate> picked;

    Graham(original, picked);

    //cout << endl;
    for (auto item : picked) {
        printCoord(cout, item);
    }
    return 0;
}
