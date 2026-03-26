
#include "tree.h"       // Include the header for Tree class and Node structure
#include <fstream>       // Include fstream for file operations (like reading and writing files)

using namespace std;    // Use the standard namespace to avoid needing to prefix standard library components with 'std::'


// Constructor to initialize the Tree with a root Node (Library)
#include "tree.h"

// Definition of the single‑arg Node constructor:
// Node constructor initializes the name, book count, and parent pointer.
// Children and books are default-constructed as empty vectors.
Node::Node(string name)
  : name(name),        // Initialize name
    bookCount(0),      // Initialize book count to 0
    parent(nullptr)    // Set parent to null (no parent initially)
{
    // children and books are automatically initialized as empty vectors
}

// Tree constructor initializes the root node with the given name.
Tree::Tree(string rootName)
{
    this->root = new Node(rootName);  // Create the root node with the provided name
}

// Destructor for the Tree class. Deletes the root and its children recursively.
Tree::~Tree() {
    delete this->root;  // Node's destructor will handle recursive deletion of all child nodes.
}

// Method to get the root node of the tree
Node* Tree::getRoot() {
    return root;  // Returns the root of the tree
}

// Public method to print the tree structure, starting from the root
void Tree::print() {
    print_helper("", "", root);  // Calls the private helper function to print the tree structure
}

// Recursive helper function to print the tree structure
// - padding: string for spacing before node name to format tree-like output
// - pointer: string for the branch marker ("├──" or "└──")
// - node: the current node to print
void Tree::print_helper(string padding, string pointer, Node* node) {
    if (node != nullptr) {
        // Print the current node's name and its book count in parentheses
        cout << padding << pointer << node->name << "(" << node->bookCount << ")" << endl;

        // If the node is not the root, adjust padding for the next level
        if (node != root) {
            padding += isLastChild(node) ? "   " : "│  ";  // Use different padding for last child vs others
        }

        // Recurse into child nodes and print them with updated padding and branch markers
        for (int i = 0; i < node->children.size(); ++i) {
            string marker = isLastChild(node->children[i]) ? "└──" : "├──";  // Decide the branch marker
            print_helper(padding, marker, node->children[i]);  // Recurse for each child node
        }
    }
}




// Checks if the given node is the last child of its parent
bool Tree::isLastChild(Node *ptr)
{
    // Ensure the node is not the root and is the last child in the parent's list
    if (ptr != root && ptr == ptr->parent->children[ptr->parent->children.size() - 1])
        return true;  // The node is the last child
    return false;  // The node is not the last child
}

// Inserts a child node under a given parent node
void Tree::insert(Node* node, string child_name) 
{
    if (node == nullptr)  // If the parent node is null, do nothing
        return;

    // Create a new child node using the provided name
    Node* newChild = new Node(child_name);
    newChild->parent = node;                // Link the new node to the parent node
    node->children.push_back(newChild);     // Add the new child to the parent's children list
}

// Removes a child node from the given parent node
void Tree::removeChild(Node* node, string child_name) 
{
    if (node == nullptr)  // If the parent node is null, do nothing
        return;

    // Iterate through the parent's children to find the child by name
    for (int i = 0; i < node->children.size(); ++i) {
        if (node->children[i]->name == child_name) {
            // If the child is found, detach and delete the subtree
            Node* toRemove = node->children[i];  // Get the child to remove
            node->children.erase(i);             // Remove the child from the parent's list
            delete toRemove;                     // Delete the child node and its subtree
            return;
        }
    }

    // If the child node was not found, output a message
    cout << "Child node '" << child_name << "' not found." << endl;
}

// Checks if the given node is the root node
bool Tree::isRoot(Node* node) 
{
    return this->root == node;  // Returns true if the node is the root
}



// Method to retrieve a node based on a given path
Node* Tree::getNode(string path) {
    // If the path contains '/', use path logic to navigate through the tree
    if (path.find('/') != string::npos) {
        MyVector<string> tokens;
        string temp;

        // Split the path string into tokens by '/'
        for (int k = 0; k < (int)path.size(); ++k) {
            char ch = path[k];
            if (ch == '/') {
                if (!temp.empty()) {
                    tokens.push_back(temp); // Add the token to the vector
                    temp.clear();  // Clear temporary string for the next token
                }
            } else {
                temp.push_back(ch); // Accumulate characters for the token
            }
        }

        // Add the last token if any
        if (!temp.empty()) {
            tokens.push_back(temp); // Add remaining token if any
        }

        // If no tokens are found, return nullptr (invalid path)
        if (tokens.size() == 0)
            return nullptr; // Path is empty, return null

        // First token must match the root’s name
        if (tokens[0] != root->name)
            return nullptr; // Root doesn't match, invalid path

        Node* curr = root;  // Start from the root node
        // Traverse down the tree according to the tokens
        for (int i = 1; i < tokens.size(); ++i) {
            curr = getChild(curr, tokens[i]);  // Get the child node by name
            if (!curr)  // If a child is not found, return nullptr
                return nullptr; // Child node not found, invalid path
        }
        return curr;  // Return the node found by the path, if all tokens are valid
    }

    // If no '/' in the path, search recursively by node name
    return findNodeByName(root, path);  // Perform search by name instead
}

// Recursive search for a node by its name in the entire tree
Node* Tree::findNodeByName(Node* node, const string& name) {
    if (!node) return nullptr;  // If the node is null, return nullptr (end of path)
    if (node->name == name) return node;  // If the node's name matches, return it

    // Recursively search in the children of the current node
    for (int i = 0; i < node->children.size(); ++i) {
        Node* result = findNodeByName(node->children[i], name);  // Search each child recursively
        if (result) return result;  // If the node is found, return it
    }

    return nullptr;  // Return nullptr if the node is not found in this subtree
}



// Method to create a new Node based on a given path string
Node* Tree::createNode(string path) {
    // Split the path into individual tokens based on '/' separator
    MyVector<string> tokens;
    string temp;
    
    // Loop through each character in the path string
    for (int k = 0; k < (int)path.size(); ++k) {
        char ch = path[k];
        
        // If a '/' is encountered, push the accumulated token to the tokens vector
        if (ch == '/') {
            if (!temp.empty()) {
                tokens.push_back(temp);
                temp.clear();
            }
        } else {
            temp.push_back(ch); // Accumulate the characters into temp string
        }
    }

    // Push the last token if any
    if (!temp.empty()) {
        tokens.push_back(temp);
    }

    // If no tokens are found, return nullptr (invalid path)
    if (tokens.size() == 0)
        return nullptr;

    // The first token must match the root's name
    if (tokens[0] != root->name)
        return nullptr;

    // Start from the root and traverse through or create missing children
    Node* curr = root;
    for (int i = 1; i < tokens.size(); ++i) {
        const string& name = tokens[i];
        Node* child = getChild(curr, name);  // Try to find the child with the name

        // If the child doesn't exist, create a new one
        if (!child) {
            insert(curr, name);  // Insert the new child under the current node
            child = getChild(curr, name); // Re-fetch the child after insertion
        }

        curr = child;  // Move to the next node in the path
    }

    return curr;  // Return the final node created or found
}

// Method to get a child Node by its name from a parent node
Node* Tree::getChild(Node* ptr, string childname) {
    // If the parent node is null, return nullptr
    if (ptr == nullptr) return nullptr;

    // Loop through all the children of the current node
    for (int i = 0; i < ptr->children.size(); i++) {
        // If a child with the matching name is found, return it
        if (ptr->children[i]->name == childname) {
            return ptr->children[i]; // Child found
        }
    }

    return nullptr; // No matching child found
}




// A recursive method to update the book count in a Node and all its parent Nodes
void Tree::updateBookCount(Node* ptr, int offset) {
    // Base case: if the pointer is null, return (no update)
    if (ptr == nullptr) return;

    ptr->bookCount += offset; // Update this node's book count (increment or decrement)

    // Recursively call the method on the parent node to update the count upwards
    updateBookCount(ptr->parent, offset);
}

// Method to find a book by its title in a Node
Book* Tree::findBook(Node* node, string bookTitle) {
    // If the node is null, return nullptr (book not found)
    if (node == nullptr) return nullptr;

    // Loop through all books in the current node and check for a matching title
    for (int i = 0; i < node->books.size(); i++) {
        if (node->books[i]->title == bookTitle) {
            return node->books[i]; // Book found, return the pointer to it
        }
    }

    return nullptr; // If no match is found, return nullptr
}

// Method to remove a book by its title from a Node
bool Tree::removeBook(Node* node, string bookTitle) {
    // If the node is null, return false (nothing to remove)
    if (node == nullptr) return false;

    // Loop through all books in the node to find the matching title
    for (int i = 0; i < node->books.size(); i++) {
        if (node->books[i]->title == bookTitle) {
            delete node->books[i]; // Free the memory occupied by the book
            node->books.erase(i);  // Remove the book from the vector
            updateBookCount(node, -1); // Update book count in this node and propagate up
            return true; // Return true to indicate successful removal
        }
    }

    return false; // Return false if the book is not found in this node
}


// A recursive method to print all books in a Node and its children
void Tree::printAll(Node* node) {
    // If the current node is null, there's nothing to print
    if (node == nullptr) return;

    // Print all books in the current node
    for (int i = 0; i < node->books.size(); i++) {
        node->books[i]->print();  // Print book details (assuming Book class has a print() method)
    }

    // Recursively print books in child nodes (subcategories)
    for (int i = 0; i < node->children.size(); i++) {
        printAll(node->children[i]);  // Call printAll on each child node
    }
}

// Recursive method to find nodes and books that match the given keyword
void Tree::find(Node *node, string keyword, MyVector<Node*> &categoriesFound, MyVector<Book*> &booksFound) {
    // If the current node is null, return (no further search)
    if (node == nullptr) return;

    // Check if the node's name contains the keyword and add it to categoriesFound
    if (node->name.find(keyword) != string::npos) {
        categoriesFound.push_back(node);
    }

    // Check if any books in this node contain the keyword in title or author
    for (int i = 0; i < node->books.size(); ++i) {
        Book *book = node->books[i];
        if (book->title.find(keyword) != string::npos || book->author.find(keyword) != string::npos) {
            booksFound.push_back(book);  // Add matching books to booksFound
        }
    }

    // Recurse into all child nodes (subcategories)
    for (int i = 0; i < node->children.size(); ++i) {
        find(node->children[i], keyword, categoriesFound, booksFound);  // Call find recursively on child nodes
    }
}






// This function exports all book data from a given node and its subcategories to a file.
int Tree::exportData(Node* node, std::ofstream& file)
{
    // If the node is null, no data to export, return 0
    if (node == nullptr) return 0;

    int count = 0;  // Keeps track of how many records are exported
    std::string pathSoFar = node->name;  // Initialize the path with the current node's name
    Node* temp = node->parent;  // Traverse up the tree to form the full path

    // Construct the full path by traversing parent nodes
    while (temp != nullptr) {
        pathSoFar = temp->name + "/" + pathSoFar;  // Add parent node name to the path
        temp = temp->parent;  // Move to the parent node
    }

    // Loop through all books in the current node and write their data to the file
    for (int i = 0; i < node->books.size(); ++i) {
        Book* book = node->books[i];
        file << pathSoFar  // Full category path
             << "," << book->title  // Book title
             << "," << book->author  // Book author
             << "," << book->publication_year  // Publication year
             << "\n";  // New line after each book's data
        ++count;  // Increment count for each book exported
    }

    // Recursively export data for all child nodes (subcategories)
    for (int i = 0; i < node->children.size(); ++i) {
        count += exportData(node->children[i], file);  // Add the count of exported records from subcategories
    }

    return count;  // Return total count of exported records
}

// This function checks if the tree is empty by checking if the root is null
// or if it has no children or books
bool Tree::isEmpty()
{
    return root == nullptr || (root->children.size() == 0 && root->books.size() == 0);
}

// Destructor for Node class, deletes all child nodes recursively
Node::~Node() {
    // Loop through all children of the current node and delete them
    for (int i = 0; i < children.size(); ++i) {
        delete children[i];  // Recursively delete child nodes
    }
}
















