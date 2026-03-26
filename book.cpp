#include "book.h"
#include <iostream>
using namespace std;

// Constructor definition
Book::Book(string title, string author, string isbn, int publication_year) 
{
    this->title = title;
    this->author = author;
    this->isbn = isbn;
    this->publication_year = publication_year;
}

// print() function definition
void Book::print() 
{
    cout << "Title: " << title << endl;
    cout << "Author(s): " << author << endl;
    cout << "ISBN: " << isbn << endl;
    cout << "Year: " << publication_year << endl;
}