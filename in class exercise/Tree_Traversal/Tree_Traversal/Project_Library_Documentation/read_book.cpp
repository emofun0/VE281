#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>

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

int main() {
    // Open the CSV file
    std::ifstream file("./book32-listing.csv");
    if (!file.is_open()) {
        std::cerr << "Error: Unable to open CSV file." << std::endl;
        return 1;
    }

    std::vector<Book> books; // Vector to store the parsed books

    // Read and parse the first 1000 lines of the CSV file
    std::string line;
    int lineCount = 0;
    while (std::getline(file, line) && lineCount < 1000) {
        // Skip the header line (assuming the first line is a header)
        if (line.find("AMAZON INDEX (ASIN)") != std::string::npos) {
            continue;
        }

        Book book = parseCSVLine(line);
        books.push_back(book);
        lineCount++;
    }

    // Close the file
    file.close();

    // Print the parsed books
    for (size_t i = 0; i < books.size(); ++i) {
        const Book& book = books[i];
        std::cout << "ASIN: " << book.asin << std::endl;
        std::cout << "Filename: " << book.filename << std::endl;
        std::cout << "Image URL: " << book.imageUrl << std::endl;
        std::cout << "Title: " << book.title << std::endl;
        std::cout << "Author: " << book.author << std::endl;
        std::cout << "Category ID: " << book.categoryId << std::endl;
        std::cout << "Category: " << book.category << std::endl;
        std::cout << "-----------------------------------" << std::endl;
    }

    std::cout << books.size() << std::endl;
    return 0;
}
