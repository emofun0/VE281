#include <iostream>
#include <string>
#include <list>

const int TABLE_SIZE = 101;      // Use a prime number to reduce collisions
const int PRIME = 31;            // Commonly used prime for polynomial hashing

class HashMap {
private:
    struct HashEntry {
        std::string key;
        std::string value;
    };

    std::list<HashEntry> table[TABLE_SIZE];

    int hashFunction(const std::string& key) {
        int hashValue = 0;
        int p_power = 1;

        for (char c : key) {
            hashValue = (hashValue + (c - 'a' + 1) * p_power) % TABLE_SIZE;
            p_power = (p_power * PRIME) % TABLE_SIZE;
        }

        return hashValue;
    }

public:
    void insert(const std::string& key, const std::string& value) {
        int index = hashFunction(key);
        for (auto& entry : table[index]) {  // using auto for type inference
            if (entry.key == key) {
                // Key already exists, update its value
                entry.value = value;
                return;
            }
        }
        table[index].push_back({key, value});
    }

    bool find(const std::string& key, std::string& value) {
        int index = hashFunction(key);
        for (const auto& entry : table[index]) {  // using auto for type inference
            if (entry.key == key) {
                value = entry.value;
                return true;
            }
        }
        return false;
    }

    void remove(const std::string& key) {
        int index = hashFunction(key);
        table[index].remove_if([&key](const HashEntry& entry) { return entry.key == key; });
    }
};

int main() {
    HashMap map;

    // Using initializer list
    std::initializer_list<std::pair<std::string, std::string>> entries = {
        {"John", "Doe"},
        {"Jane", "Smith"},
        {"James", "Brown"},
        {"Anna", "White"},
        {"Robert", "Red"},
        {"Maria", "Green"},
        {"Chris", "Black"},
        {"Eva", "Gold"},
        {"Sam", "Silver"},
        {"Grace", "Blue"},
        {"Max", "Gray"},
        {"Nina", "Pink"},
        {"Ron", "Yellow"},
        {"Sophie", "Crimson"},
        {"Will", "Magenta"}
    };

    for (const auto & entry: entries) {  // using auto for type inference
        map.insert(entry.first, entry.second);
    }

    std::string value;
    if (map.find("Jane", value)) {
        std::cout << "Value associated with 'Jane': " << value << std::endl;
    } else {
        std::cout << "'Jane' not found." << std::endl;
    }

    if (map.find("Max", value)) {
        std::cout << "Value associated with 'Max': " << value << std::endl;
    } else {
        std::cout << "'Max' not found." << std::endl;
    }

    map.remove("Max");
    if (map.find("Max", value)) {
        std::cout << "Value associated with 'Max' after removal: " << value << std::endl;
    } else {
        std::cout << "'Max' not found after removal." << std::endl;
    }

    return 0;
}
