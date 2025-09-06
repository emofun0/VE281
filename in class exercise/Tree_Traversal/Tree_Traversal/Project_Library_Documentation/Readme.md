# Problem Definition: Building a Tree for Book Data

## Input Data
- You are provided with CSV file:
  - A CSV file (book32-listing.csv) containing a list of books with attributes like book title, author, and ISBN
  - format "[AMAZON INDEX (ASIN)}","[FILENAME]","[IMAGE URL]","[TITLE]","[AUTHOR]","[CATEGORY ID]","[CATEGORY]"
  - create_category.cpp containing a map of book groups, where each groups may have subcategories.

## Task
- Your task is to use C++ to build a tree data structure to store all the book data.
- Each node in the tree should represent a category from the category map or a book from the book list.
- The tree should have a hierarchical structure, where categories can have subcategories, and books belong to specific categories.
- The final output should be in alphabet order, for example:
- >>> - Library
- >>> - - Group 1
- >>> - - - Category 1
- >>> - - - - Axxxxxx
- >>> - - - - Bxxxxxx
- >>> - - - Category 2
- >>> - - - - Axxxxxx
- >>> - - - - Bxxxxxx
-  

## Tree Structure
- The tree should be a general tree, not necessarily a binary tree.
- Nodes in the tree can have data associated with them:
  - Categories have names and may contain subcategories or books.
  - Books have attributes like title, author, and ISBN.

## Building the Tree
- Read the CSV files and use the data to construct the tree.
- Create nodes for each category and book and connect them to form the hierarchical structure.
- Ensure that each category node can have child nodes (subcategories or books).

## Traversal Function
- Implement a traversal function that can traverse the entire tree.
- You may choose to implement depth-first traversal (e.g., pre-order or post-order) or breadth-first traversal.
- The traversal function should print or process the data associated with each node (category or book) as it traverses the tree.

## Output
- Display the tree structure along with book details as you traverse it using the traversal function.
- The output should show the hierarchical organization of categories and the books within them.
