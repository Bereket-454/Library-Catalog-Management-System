#include <iostream>  // Provides input and output stream functionalities (e.g., cout, cin)
#include <fstream>   // Provides file stream functionalities (e.g., ifstream, ofstream for file handling)
#include "lcms.h"    // Includes the LCMS class definition, which presumably handles library operations
#include "tree.h"    // Includes the tree class definition, which likely deals with tree structure for the library
using namespace std;  // This allows you to use standard library objects without needing to prefix them with "std::"


// Constructor: Initializes LCMS with a root category name.
// This creates a new Tree with the provided name.
LCMS::LCMS(string name)
{
    // Dynamically allocate a new Tree and assign it to libTree.
    libTree = new Tree(name);
}

// Destructor: Clean up resources by deleting the Tree object.
LCMS::~LCMS() {
    delete libTree;
}

// Function to import data from a CSV file into the library system
int LCMS::import(string path) {
    if (path.empty()) {  // Check if the path is empty
        cout << "Enter CSV file path to import: ";  // Prompt for the file path if not provided
        getline(cin, path);  // Read the file path from the user
    }

    std::ifstream file(path);  // Try to open the file
    if (!file.is_open()) {  // Check if the file could not be opened
        cerr << "Error: Unable to open import file '" << path << "'" << endl;  // Error message
        return -1;  // Return -1 to indicate failure
    }

    string line;  // To hold each line read from the file
    int importedCount = 0;  // To count successfully imported records
    const string rootName = libTree->getRoot()->name;  // Get the root category name

    // Read the file line by line
    while (getline(file, line)) {
        if (line.empty()) continue;  // Skip empty lines

        // Skip the header row if present
        if (line.find("Title") != std::string::npos) continue;  // Skip header with "Title" field

        // Manual CSV parsing (quote-aware)
        vector<string> fields;  // To hold the fields from the CSV line
        string field;  // Temporary string to hold each field value
        bool insideQuotes = false;  // Flag to handle quoted fields

        // Loop through each character in the line for CSV parsing
        for (char ch : line) {
            if (ch == '"') {  // Toggle insideQuotes when encountering quote character
                insideQuotes = !insideQuotes;
            } else if (ch == ',' && !insideQuotes) {  // Split fields at commas, unless inside quotes
                fields.push_back(field);
                field.clear();  // Clear field for next value
            } else {
                field += ch;  // Add character to current field
            }
        }
        fields.push_back(field); // Add last field (after the loop)

        if (fields.size() != 5) {  // If there are not exactly 5 fields, it's an invalid line
            cout << "Warning: Invalid CSV line: " << line << endl;  // Print a warning for invalid line
            continue;  // Skip this line
        }

        // Extract field values from the CSV line
        string title = fields[0];
        string author = fields[1];
        string isbn = fields[2];
        string yearStr = fields[3];
        string categoryPath = fields[4];

        // Construct the full category path
        string fullPath = rootName + "/" + categoryPath;
        Node* node = libTree->createNode(fullPath);  // Create a new node for the category path
        if (!node) {  // Check if node creation failed
            cerr << "Warning: createNode(\"" << fullPath << "\") failed—skipping line.\n";  // Print warning
            continue;  // Skip this line if node creation fails
        }

        // Try to convert year string to an integer
        try {
            int year = std::stoi(yearStr);  // Convert the publication year to an integer
            Book* book = new Book(title, author, isbn, year);  // Create a new book object
            node->books.push_back(book);  // Add the book to the node's books list
            libTree->updateBookCount(node, +1);  // Update book count for the node
            ++importedCount;  // Increment the imported count
        } catch (const std::invalid_argument&) {  // Catch invalid year format
            cout << "Warning: invalid year string '" << yearStr << "' for book: " << title << endl;
            continue;  // Skip this line if the year is invalid
        }
    }

    file.close();  // Close the file after reading

    // Print the success message with the number of records imported
    cout << importedCount << " record" << (importedCount == 1 ? "" : "s") << " have been imported." << endl;
    return importedCount;  // Return the number of imported records
}


// Function to export data from the library to a specified file
void LCMS::exportData(string path) {
    std::ofstream file(path);  // Open the file for writing
    if (!file.is_open()) {  // Check if the file could not be opened
        std::cerr << "Error: Unable to open export file '" << path << "'\n";  // Error message
        return;
    }

    // Call exportData method from libTree to export records to the file
    int exportedCount = libTree->exportData(libTree->getRoot(), file);  // Export data and get count of records exported
    file.close();  // Close the file after exporting

    // Print the success message with the number of records exported
    std::cout << exportedCount << " record" 
              << (exportedCount == 1 ? "" : "s")  // Handle plural form of "record"
              << " have been successfully exported to " << path << "." << std::endl;  // Success message
}




// Function to find categories and books based on a keyword
void LCMS::find(string keyword)
{
    MyVector<Node*> categoriesFound;  // Vector to store categories that match the keyword
    MyVector<Book*> booksFound;  // Vector to store books that match the keyword

    // Perform the search, populating categoriesFound and booksFound
    libTree->find(libTree->getRoot(), keyword, categoriesFound, booksFound);

    // Print the number of categories and books found
    cout << "\n  " << categoriesFound.size() << " Categories/sub-categories found." << endl;  // Categories count
    cout << "  " << booksFound.size() << " Book" << (booksFound.size() != 1 ? "s" : "") << " found." << endl;  // Books count
    cout << "  ------------------------------------------------------------" << endl;
    cout << "  List of Categories containing <" << keyword << ">:" << endl;

    // Loop through and print all found categories
    for (int i = 0; i < categoriesFound.size(); i++) {  // Loop through categories
        cout << "  " << i + 1 << ": " << categoriesFound[i]->name << endl;  // Print category name
    }

    // Separator
    cout << "  ============================================================" << endl;

    // Print the list of books found
    cout << "  List of Books containing <" << keyword << ">:" << endl;

    // Loop through and print all found books
    for (int i = 0; i < booksFound.size(); i++) {  // Loop through books
        booksFound[i]->print();  // Print book details
        cout << "------------------------------------------------------------" << endl;  // Separator
    }
}


// Function to find and display all books under a specific category and its subcategories
void LCMS::findAll(string category)
{
    // 1) Search for all category nodes whose name contains the keyword (partial match)
    MyVector<Node*> categoriesFound;  // Vector to store categories found during the search
    MyVector<Book*> dummy;  // Dummy vector, not used here, required for find function signature
    libTree->find(libTree->getRoot(), category, categoriesFound, dummy);  // Perform the search

    // 2) From the matches, select the one that exactly matches the input category name
    Node* target = nullptr;  // Pointer to store the exact match of the category
    for (int i = 0; i < categoriesFound.size(); i++) {  // Loop through all found categories
        if (categoriesFound[i]->name == category) {  // Check for exact match
            target = categoriesFound[i];  // Store the matched category
            break;  // Exit loop once the match is found
        }
    }

    // If exact match not found, print error and exit
    if (!target) {  // If no exact match found
        cout << "Category \"" << category << "\" not found." << endl;  // Print error message
        return;  // Exit the function
    }

    // 3) Use DFS to explore the target category and all its subcategories
    MyVector<Node*> stack;  // Stack to keep track of categories to explore
    stack.push_back(target);  // Start with the target category

    int count = 0;  // Counter to track the number of books found
    for (int i = 0; i < stack.size(); i++) {  // Process each category in the stack
        Node* curr = stack[i];  // Current category being processed

        // Print all books in the current category
        for (int j = 0; j < curr->books.size(); j++) {  // Loop through books in the category
            curr->books[j]->print();  // Print book details
            cout << "------------------------------------------------------------" << endl;  // Separator
            count++;  // Increment the book counter
        }

        // Add subcategories to the stack to process them later
        for (int j = 0; j < curr->children.size(); j++) {  // Loop through children (subcategories)
            stack.push_back(curr->children[j]);  // Add subcategory to stack
        }
    }

    // 4) Display the total number of books found
    cout << count << " records found" << endl;  // Print the total number of books found
}





// Function to list all categories in the library in a hierarchical structure
void LCMS::list() {
    if (libTree->isEmpty()) {  // Check if the library is empty
        cout << "Library is empty." << endl;
        return;
    }

    // Print the category tree using the library's print helper method
    libTree->print();
}


// Function to search for a book by its title and display its details if found
void LCMS::findBook(string bookTitle)
{
    if (libTree->isEmpty()) {  // If the library is empty, notify the user and exit
        cout << "Library is empty." << endl;
        return;
    }

    MyVector<Node*> stack;  // Initialize a stack for iterative depth-first search
    stack.push_back(libTree->getRoot());  // Start the search from the root of the tree

    // Traverse the stack until all nodes are checked or the book is found
    for (int i = 0; i < stack.size(); i++) {
        Node* current = stack[i];  // Get the current node from the stack

        // Loop through all books in the current category
        for (int j = 0; j < current->books.size(); j++) {
            if (current->books[j]->title == bookTitle) {  // Check for a title match
                // If a match is found, print the book's details
                cout << "Book found in the library: " << endl;
                cout << "----------------------------------------------------------------" << endl << endl;
                current->books[j]->print();  // Use the book's print method for details
                cout << "----------------------------------------------------------------" << endl << endl;
                return;  // Exit after finding and printing the book
            }
        }

        // If the book isn't found in current node, add its children to the stack
        for (int j = 0; j < current->children.size(); j++) {
            stack.push_back(current->children[j]);  // Continue search in child nodes
        }
    }

    // If the loop completes with no match, inform the user that the book wasn't found
    cout << "Book not found: " << bookTitle << endl;
}



// Function to add a new book to a specific category in the library
void LCMS::addBook()
{
    if (libTree->isEmpty()) {  // Check if the library is empty
        cout << "Library is empty. Please add a category first." << endl;
        return;
    }

    string title, authors, isbn, categoryPath;  // Variables to store book info
    int    year;

    cout << "Enter Title: ";  // Prompt user for book title
    getline(cin, title);

    cout << "Enter author(s): ";  // Prompt user for author(s)
    getline(cin, authors);

    cout << "Enter ISBN: ";  // Prompt user for ISBN
    getline(cin, isbn);

    cout << "Enter Publication Year: ";  // Prompt user for publication year
    cin >> year;
    cin.ignore();  // clear newline

    cout << "Enter Category: ";  // Prompt user for category name
    getline(cin, categoryPath);

    // 1) Try exact path lookup
    Node* categoryNode = libTree->getNode(categoryPath);  // Try to find the category directly

    // 2) Fallback: find anywhere by exact name
    if (!categoryNode) {  // If direct lookup failed, search all nodes by name
        MyVector<Node*> catsFound;
        MyVector<Book*> dummy;
        libTree->find(libTree->getRoot(), categoryPath, catsFound, dummy);  // Recursively find nodes
        for (int i = 0; i < catsFound.size(); ++i) {
            if (catsFound[i]->name == categoryPath) {  // Match name
                categoryNode = catsFound[i];
                break;
            }
        }
    }

    // 3) Still not found?
    if (!categoryNode) {  // If no matching category was found
        cout << "Category \"" << categoryPath << "\" not found!" << endl;
        return;
    }

    // 4) Insert the new book
    Book* newBook = new Book(title, authors, isbn, year);  // Create new book object
    categoryNode->books.push_back(newBook);  // Add book to category
    libTree->updateBookCount(categoryNode, +1);  // Update book count in category tree

    // 5) Success message (matching your screenshot)
    cout << title
         << " has been successfully added into the Catalog."
         << endl;
}


// This function allows interactive editing of a book's details (title, author, ISBN, year) by searching through the library.
void LCMS::editBook(string bookTitle)
{

    // 1) Empty‐check
    if (libTree->isEmpty()) {  // Check if the library is empty
        cout << "Library is empty." << endl;  // Notify the user
        return;  // Exit early if there are no books
    }

    // 2) Locate the book (index‐driven DFS; no pop_back)
    MyVector<Node*> stack;  // Stack for DFS traversal
    stack.push_back(libTree->getRoot());  // Start DFS from the root
    Book* foundBook = nullptr;  // Pointer to hold the found book

    for (int i = 0; i < stack.size() && !foundBook; ++i) {  // Loop until the book is found or stack ends
        Node* curr = stack[i];  // Get current node
        for (int j = 0; j < curr->books.size(); ++j) {  // Loop through all books in the current node
            if (curr->books[j]->title == bookTitle) {  // Check if the title matches
                foundBook = curr->books[j];  // Store the found book
                break;  // Exit loop after finding
            }
        }
        if (!foundBook) {  // If not found in current node, explore children
            for (int k = 0; k < curr->children.size(); ++k)  // Push children into stack
                stack.push_back(curr->children[k]);
        }
    }

    // 3) Not found?
    if (!foundBook) {  // After search, if not found
        cout << "Book \"" << bookTitle << "\" not found." << endl;  // Notify user
        return;  // Exit function
    }

    // 4) Display exactly like your example
    cout << "Book found in the library:" << endl;  // Success message
    cout << "----------------------------------------------------------------" << endl;  // Divider line
    cout << "Title: "      << endl << foundBook->title              << endl;  // Print title
    cout << "Author(s): "  << endl << foundBook->author             << endl;  // Print author
    cout << "ISBN: "       << endl << foundBook->isbn               << endl;  // Print ISBN
    cout << "Year: "       << endl << foundBook->publication_year   << endl;  // Print publication year
    cout << "----------------------------------------------------------------" << endl << endl;  // End divider

    // 5) Interactive edit menu
    int choice = 0;  // Variable to hold menu choice
    do {
        cout << "1:    Title"             << endl;  // Edit title
        cout << "2:    Author"            << endl;  // Edit author
        cout << "3:    ISBN"              << endl;  // Edit ISBN
        cout << "4:    Publication_year"  << endl;  // Edit publication year
        cout << "5:    exit"              << endl;  // Exit edit menu
        cout << "choose the filed that you want to edit: ";  // Prompt user
        cin >> choice;  // Get choice
        cin.ignore();  // clear newline

        switch (choice) {  // Handle each menu option
            case 1: {
                string in; 
                cout << "Enter Title: ";  // Prompt new title
                getline(cin, in);  // Read input
                if (!in.empty()) foundBook->title = in;  // Update title if not empty
                break;
            }
            case 2: {
                string in; 
                cout << "Enter Author: ";  // Prompt new author
                getline(cin, in);  // Read input
                if (!in.empty()) foundBook->author = in;  // Update author if not empty
                break;
            }
            case 3: {
                string in; 
                cout << "Enter ISBN: ";  // Prompt new ISBN
                getline(cin, in);  // Read input
                if (!in.empty()) foundBook->isbn = in;  // Update ISBN if not empty
                break;
            }
            case 4: {
                int yr;
                cout << "Enter Publication Year: ";  // Prompt new year
                cin >> yr;  // Read year
                cin.ignore();  // Clear newline
                if (yr != 0) foundBook->publication_year = yr;  // Update if valid year
                break;
            }
            case 5:
                // exit without message
                break;
            default:
                break;  // Invalid input fallback
        }
    } while (choice != 5);  // Repeat until user exits
}




// This method removes a book from the library after confirming its existence and deletion.
void LCMS::removeBook(string bookTitle)
{
    // 1) Empty‑check
    if (libTree->isEmpty()) {  // If the library is empty
        cout << "Library is empty." << endl;  // Output that the library is empty
        return;  // Exit the function if the library is empty
    }

    // 2) Locate the book (index‑based DFS; no pop_back)
    MyVector<Node*> stack;  // Create a stack to perform depth-first search
    stack.push_back(libTree->getRoot());  // Push the root node onto the stack to start the search
    Node*  foundNode    = nullptr;  // Variable to hold the node where the book is found
    Book*  foundBook    = nullptr;  // Variable to hold the found book
    int    foundBookIdx = -1;  // Index of the found book within the node's books

    for (int i = 0; i < stack.size() && !foundBook; ++i) {  // Iterate through the stack as long as the book is not found
        Node* curr = stack[i];  // Get the current node from the stack
        for (int j = 0; j < curr->books.size(); ++j) {  // Check each book in the current node
            if (curr->books[j]->title == bookTitle) {  // If the book title matches
                foundNode    = curr;  // Set the found node
                foundBook    = curr->books[j];  // Set the found book
                foundBookIdx = j;  // Store the index of the found book
                break;  // Exit the loop once the book is found
            }
        }
        if (!foundBook) {  // If the book is not found in the current node
            for (int k = 0; k < curr->children.size(); ++k)  // Add all children of the current node to the stack
                stack.push_back(curr->children[k]);
        }
    }

    // 3) Not found?
    if (!foundBook) {  // If the book was not found after searching
        cout << "Book \"" << bookTitle << "\" not found." << endl;  // Output that the book was not found
        return;  // Exit the function
    }

    // 4) Display exactly like your example, but using print()
    cout << "Book found in the library:" << endl;  // Output header
    cout << "----------------------------------------------------------------" << endl << endl;  // Divider for output
    foundBook->print();  // Print the details of the found book
    cout << "-------------------------------------------------------------" << endl << endl;  // Divider after book details

    // 5) Confirmation prompt
    cout << "Are you sure you want to delete the book "
         << bookTitle << " (yes/no): ";  // Prompt the user for confirmation
    string response;  // Variable to store the user's response
    getline(cin, response);  // Get the response from the user

    // 6) Delete if yes
    if (response == "yes") {  // If the user confirms deletion
        delete foundBook;  // Delete the book from memory
        foundNode->books.erase(foundBookIdx);  // Remove the book from the node's books list
        libTree->updateBookCount(foundNode, -1);  // Decrement the book count for the parent node

        cout << "Book \"" << bookTitle
             << "\" has been deleted from the library"  // Output success message
             << endl;
    } else {  // If the user cancels the deletion
        cout << "Deletion cancelled." << endl;  // Output cancellation message
    }
}




// This method finds and displays details about a category, including its books and subcategories.
void LCMS::findCategory(string category)
{

    // 1. Check if library is empty
    if (libTree->isEmpty()) {  // If the library is empty
        cout << "Library is empty." << endl;  // Output that the library is empty
        return;  // Exit the function if the library is empty
    }

    // 2. Try to find the node
    Node* catNode = libTree->getNode(category);  // Attempt to find the category node in the library
    if (catNode == nullptr) {  // If the category node is not found
        cout << "No such category/sub-category found in the Catalog" << endl;  // Output error message
        return;  // Exit the function if the category is not found
    }

    // 3. Success message
    cout << "Category \"" << catNode->name << "\" was found in the Catalog" << endl;  // Output the category name found in the catalog

    // 4. List books
    if (!catNode->books.empty()) {  // If the category has books
        cout << "Books:" << endl;  // Output header for book list
        for (int i = 0; i < catNode->books.size(); ++i) {  // Loop through each book in the category
            Book* b = catNode->books[i];  // Get the book pointer
            cout << "  - " << b->title << " by " << b->author << ", " << b->publication_year << endl;  // Output book details
        }
    }

    // 5. List subcategories
    if (!catNode->children.empty()) {  // If the category has subcategories
        cout << "Subcategories:" << endl;  // Output header for subcategory list
        for (int i = 0; i < catNode->children.size(); ++i) {  // Loop through each subcategory
            cout << "  - " << catNode->children[i]->name << endl;  // Output subcategory name
        }
    }
}



// This method adds a new category to the library system, optionally under a parent category.
void LCMS::addCategory(string category)
{
    if (libTree->isEmpty()) {  // Check if the library is empty
        cout << "Library is empty. Cannot add category." << endl;  // Print error message if library is empty
        return;  // Exit the function if the library is empty
    }

    Node* existingCategory = libTree->getNode(category);  // Check if the category already exists
    if (existingCategory != NULL) {  // If the category already exists
        cout << "Category already exists." << endl;  // Print error message if category exists
        return;  // Exit the function if the category already exists
    }

    Node* newCategory = new Node(category);  // Create a new category node

    cout << "Enter the parent category (leave empty for root): ";  // Prompt for the parent category
    string parentCategory;  // Declare a variable to store the parent category name
    getline(cin, parentCategory);  // Get the parent category input from user

    Node* parentNode;  // Declare a variable for the parent node
    if (parentCategory.empty()) {  // If the user didn't provide a parent category
        parentNode = libTree->getRoot();  // Set the root as the parent node
    } else {  // If the user provided a parent category
        parentNode = libTree->getNode(parentCategory);  // Find the parent category node
        if (parentNode == NULL) {  // If the parent category doesn't exist
            cout << "Parent category not found." << endl;  // Print error message
            delete newCategory;  // Clean up the newly created category node
            return;  // Exit the function if parent category is not found
        }
    }

    parentNode->children.push_back(newCategory);  // Add the new category to the parent's children list
    newCategory->parent = parentNode;  // Set the parent node for the new category

    libTree->updateBookCount(parentNode, +1);  // Update the parent's book count

    newCategory->bookCount = 1;  // Initialize the book count for the new category to 1 (since it was just added)

    cout << "Category '" << category << "' added successfully!" << endl;  // Print success message
}




// This method allows editing the name of an existing category in the library system.
void LCMS::editCategory(string category)
{
    if (libTree->isEmpty()) {  // Check if the library is empty
        cout << "Library is empty. Cannot edit category." << endl;  // Print message if the library is empty
        return;  // Exit the function if the library is empty
    }

    Node* categoryNode = libTree->getNode(category);  // Find the category node using the provided category name
    if (categoryNode == NULL) {  // Check if the category node was not found
        cout << "Category not found." << endl;  // Print error message if the category does not exist
        return;  // Exit the function if the category was not found
    }

    cout << "Enter the new name for category '" << category << "': ";  // Prompt the user for the new category name
    string newCategoryName;  // Declare a variable to store the new category name
    getline(cin, newCategoryName);  // Get the new category name from user input

    if (newCategoryName.empty()) {  // Ensure the new name is not empty
        cout << "Category name cannot be empty." << endl;  // Print an error if the new name is empty
        return;  // Exit the function if the new name is empty
    }

    Node* existingCategory = libTree->getNode(newCategoryName);  // Check if a category with the new name already exists
    if (existingCategory != NULL) {  // If a category with the new name exists
        cout << "Category with the name '" << newCategoryName << "' already exists." << endl;  // Print error message
        return;  // Exit the function if the category name already exists
    }

    categoryNode->name = newCategoryName;  // Update the name of the category node
    cout << "Category name updated successfully!" << endl;  // Print success message
}

// Method to remove a category (and its subcategories/books) from the library
void LCMS::removeCategory(const string& categoryName) {
    Node* root = libTree->getRoot();  // Get the root node of the tree

    Node* target = findCategoryRecursive(root, categoryName);  // 1) Find the node: search for the category recursively in the tree
    if (!target) {  // Check if the category was not found
        cout << "No such category/sub-category found in the Catalog" << endl;  // Print an error message if the category does not exist
        return;  // Exit the function if category not found
    }

    if (target->parent == nullptr) {  // 2) Check if it's the root: If the target node is the root of the tree
        deleteSubtree(target);  // Delete the entire tree if the root is being removed
        libTree->setRoot(nullptr);  // Set the tree's root to null, effectively emptying the tree
        return;  // Exit the function after deleting the root
    }

    Node* parent = target->parent;  // 3) Normal case: get the parent of the target category
    int idx = -1;  // Initialize the index variable for locating the target category in the parent's children
    for (int i = 0; i < parent->children.size(); ++i) {  // Loop through the parent's children
        if (parent->children[i] == target) {  // Check if the current child matches the target category
            idx = i;  // Set the index if the target is found
            break;  // Exit the loop once the target is found
        }
    }

    if (idx != -1) {  // If the target category was found in the parent's children list
        parent->children.erase(idx);  // Remove the target category from the parent's children list
    }

    deleteSubtree(target);  // 4) Delete the subtree starting from the target category node
}




void LCMS::deleteSubtree(Node* node) {
    MyVector<Node*>  kids  = node->children;  // Take a local copy of the pointers: create temporary vectors 'kids' to hold the children of the node
    MyVector<Book*>  bks   = node->books;     // Take a local copy of the pointers: create temporary vectors 'bks' to hold the books of the node

    node->children = MyVector<Node*>();  // Clear the originals so their destructors see empty vectors: empty the current node's children vector
    node->books = MyVector<Book*>();     // Clear the originals so their destructors see empty vectors: empty the current node's books vector

    for (int i = 0; i < kids.size(); ++i) {  // Recursively delete the subcategories: iterate through the children of the node
        deleteSubtree(kids[i]);  // Recursively call deleteSubtree on each child node
    }

    for (int i = 0; i < bks.size(); ++i) {  // Delete all books: loop through the books vector
        cout << "Book \"" << bks[i]->title << "\" has been deleted from the library" << endl;  // Print a message for each book deleted
        delete bks[i];  // Delete the book from memory
    }

    cout << "Category \"" << node->name << "\" has been deleted from the Library." << endl;  // Print a message indicating the category is being deleted
    delete node;  // Finally delete the category node itself
}



Node* LCMS::findCategoryRecursive(Node* node, const string& categoryName) {
    if (!node) return nullptr;  // Check if the current node is null; if so, return null as no category is found

    if (node->name == categoryName)  // Compare the current node’s name with the target category name
        return node;  // If they match, return the current node (found the category)

    for (int i = 0; i < node->children.size(); ++i) {  // Iterate through the children of the current node
        Node* found = findCategoryRecursive(node->children[i], categoryName);  // Call the recursive function on each child node
        if (found) return found;  // If a match is found, return the found category node
    }

    return nullptr;  // If the category is not found in the children or recursively, return nullptr
}
























