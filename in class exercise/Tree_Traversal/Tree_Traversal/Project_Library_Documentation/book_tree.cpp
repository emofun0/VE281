#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <map>

using namespace std;

struct Book {
    std::string asin;
    std::string filename;
    std::string imageUrl;
    std::string title;
    std::string author;
    std::string categoryId;
    std::string category;
};

// Function to parse a CSV line into a Book structure
Book parseCSVLine(const std::string& line) {
    Book book;
    std::istringstream ss(line);
    std::string token;

    // Read each comma-separated value into the corresponding member of the Book structure
    std::getline(ss, token, ',');
    book.asin = token;

    std::getline(ss, token, ',');
    book.filename = token;

    std::getline(ss, token, ',');
    book.imageUrl = token;

    std::getline(ss, token, ',');
    book.title = token;

    std::getline(ss, token, ',');
    book.author = token;

    std::getline(ss, token, ',');
    book.categoryId = token;

    std::getline(ss, token, ',');
    book.category = token;

    return book;
}

class Category {
public:
    string name;
    vector<Category*> subcategories; // List of subcategories
    vector<Book> books;

    Category(string n) : name(n) {}

    // Create a subcategory and add it to the list
    Category* createSubcategory(const string& subcategoryName) {
        Category* subcategory = new Category(subcategoryName);
        subcategories.push_back(subcategory);
        return subcategory;
    }
};

int main() {
    map<int, Category*> groups;

    // Open the CSV file
    std::ifstream file("./book32-listing.csv");
    if (!file.is_open()) {
        std::cerr << "Error: Unable to open CSV file." << std::endl;
        return 1;
    }

    // Read and parse the first 1000 lines of the CSV file
    std::string line;
    int lineCount = 0;
    while (std::getline(file, line) && lineCount < 1000) {
        // Skip the header line (assuming the first line is a header)
        if (line.find("AMAZON INDEX (ASIN)") != std::string::npos) {
            continue;
        }

        Book book = parseCSVLine(line);

        // Check if the group exists in the dictionary, if not, create it*********************not completed
        if (groups.find(groupId) == groups.end()) {
            groups[groupId] = new Category(groupName);
        }

        // Find the group and create a subcategory within it
        Category* group = groups[groupId];
        Category* subcategory = group->createSubcategory(categoryName);

        //add books
        for (auto group : groups) {
            for (auto category : group.second->subcategories) {
                if (category->name == book.category) {
                    category->books.push_back(book);
                }
            }
        }

        lineCount++;
    }

    // Close the file
    file.close();

    //display books
    for (auto group : groups) {
        cout << "-" << group.second->name << endl;
        for (auto category : group.second->subcategories) {
             cout << "-----" << category->name << endl;
             for (auto book : category->books) {
                 cout << "---------" << book.title << " ---- " << book.author << endl;
             }
        }
    }

    // Clean up memory by deleting dynamically allocated objects
    for (const auto& groupEntry : groups) {
        delete groupEntry.second;
    }
    return 0;
}
