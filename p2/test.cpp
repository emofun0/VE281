#include "hashtable.hpp"
#include <iostream>

using namespace std;

void showTable(HashTable<string, int> &table) {
    cout << "----Table----" << endl;
    cout << "Actual Size: " << table.size() << endl;
    cout << "Total Size: " << table.bucketSize() << endl;
    for (const auto& i : table) {
        cout << i.first << "  " << i.second << endl;
    }
    cout << "----end----" << endl << endl;
}

int main() {
    HashTable<string, int> table;
    table.insert("aaa", 1);
    table.insert(table.find("bbb"), "bbb", 2);
    table.insert("ccc", 3);
    showTable(table);
    table.insert(table.find("aaa"), "aaa", 5);
    showTable(table);
    table.erase("bbb");
    cout << table.contains("bbb") << endl;
    table.insert("aaa", 3);
    table.insert("ccc", 1);
    showTable(table);

    HashTable<string, int> table1 = table;
    table1.insert("ddd", 4);
    table1.insert("eee", 5);
    table1.insert("fff", 6);
    table1.insert("ggg", 7);
    table1.insert("hhh", 8);
    showTable(table1);
    table1.insert( table1.find("ggg"),"ggg", 114514);
    table1.erase("aaa");
    table1.erase(table1.find("ccc"));
    showTable(table1);
    showTable(table);
    return 0;
}
