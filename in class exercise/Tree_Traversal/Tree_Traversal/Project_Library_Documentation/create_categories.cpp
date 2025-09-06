#include <iostream>
#include <vector>
#include <map>
#include <string>

using namespace std;

// Define a class for the Category
class Category {
public:
    string name;
    vector<Category*> subcategories; // List of subcategories

    Category(string n) : name(n) {}

    // Create a subcategory and add it to the list
    Category* createSubcategory(const string& subcategoryName) {
        Category* subcategory = new Category(subcategoryName);
        subcategories.push_back(subcategory);
        return subcategory;
    }
};

int main() {
    // Create a dictionary to store the groups
    map<int, Category*> groups;

    // Read the list of groups, categories
    vector<vector<string> > data = {
        { "1", "Books for Adults", "1", "Biographies & Memoirs" },
        { "1", "Books for Adults", "2", "Business & Money" },
        { "1", "Books for Adults", "6", "Computers & Technology" },
        { "1", "Books for Adults", "7", "Cookbooks, Food & Wine" },
        { "1", "Books for Adults", "8", "Crafts, Hobbies & Home" },
        { "1", "Books for Adults", "9", "Christian Books & Bibles" },
        { "1", "Books for Adults", "11", "Health, Fitness & Dieting" },
        { "1", "Books for Adults", "12", "History" },
        { "1", "Books for Adults", "13", "Humor & Entertainment" },
        { "1", "Books for Adults", "15", "Literature & Fiction" },
        { "1", "Books for Adults", "22", "Romance" },
        { "1", "Books for Adults", "30", "Gay & Lesbian" },
        { "2", "Books for Kids & Teens", "4", "Children's Books" },
        { "2", "Books for Kids & Teens", "5", "Comics & Graphic Novels" },
        { "2", "Books for Kids & Teens", "16", "Medical Books" },
        { "2", "Books for Kids & Teens", "17", "Mystery, Thriller & Suspense" },
        { "2", "Books for Kids & Teens", "26", "Sports & Outdoors" },
        { "2", "Books for Kids & Teens", "29", "Travel" },
        { "3", "Science & Technology Books", "3", "Calendars" },
        { "3", "Science & Technology Books", "10", "Engineering & Transportation" },
        { "3", "Science & Technology Books", "23", "Science & Math" },
        { "3", "Science & Technology Books", "24", "Science Fiction & Fantasy" },
        { "4", "Self-Help & Education Books", "18", "Parenting & Relationships" },
        { "4", "Self-Help & Education Books", "20", "Reference" },
        { "4", "Self-Help & Education Books", "25", "Self-Help" },
        { "4", "Self-Help & Education Books", "28", "Test Preparation" },
        { "4", "Self-Help & Education Books", "31", "Education & Teaching" },
        { "5", "Religion & Spirituality Books", "21", "Religion & Spirituality" }
    };

    for (const auto& row : data) {
        int groupId = stoi(row[0]);
        string groupName = row[1];
        int categoryId = stoi(row[2]);
        string categoryName = row[3];

        // Check if the group exists in the dictionary, if not, create it
        if (groups.find(groupId) == groups.end()) {
            groups[groupId] = new Category(groupName);
        }

        // Find the group and create a subcategory within it
        Category* group = groups[groupId];
        Category* subcategory = group->createSubcategory(categoryName);
    }

    // Print the group hierarchy
    for (const auto& groupEntry : groups) {
        Category* group = groupEntry.second;
        cout << "Group: " << group->name << "\n";

        for (const auto& subcategory : group->subcategories) {
            cout << "  Subcategory: " << subcategory->name << "\n";
        }
    }

    // Clean up memory by deleting dynamically allocated objects
    for (const auto& groupEntry : groups) {
        delete groupEntry.second;
    }

    return 0;
}
