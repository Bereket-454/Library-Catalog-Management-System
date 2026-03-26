#ifndef MYVECTOR_H
#define MYVECTOR_H

//============================================================================
// Name         : myvector.h
// Author       : Khalid Mengal
// Version      : 1.0
// Date Created : 16-03-2019
// Date Modified: 09-02-2025 
// Copyright    : All rights are reserved
// Description  : Vector implementation in C++
//============================================================================

#include <iostream>
#include <cstdlib>
#include <iomanip>
#include <stdexcept>
#include <sstream>

using namespace std;

// Template class for a custom vector implementation
template <typename T>
class MyVector 
{
	private:
	    T *array;                // Pointer to dynamically allocated array to store elements
	    int v_size;             // Current number of elements in the vector
	    int v_capacity;         // Total capacity of the vector (size of the allocated array)

	public:
	    // Constructors and Destructor
	    MyVector();                     // Default constructor (initializes an empty vector)
	    MyVector(int cap);              // Constructor with initial capacity
	    ~MyVector();                    // Destructor (deallocates memory)

	    // Vector Operations
	    void push_back(T element);      // Adds an element to the end of the vector
	    void reserve(int n);            //increase the capacity of the vector so that it can hold at least n elements
        void insert(int index, T element); // Inserts an element at a specific index
	    void erase(int index);          // Removes an element at a specific index
	    T& operator[](int index);       // Overloaded [] operator to access elements by index
	    T& at(int index);               // Access element at a specific index with bounds checking
	    const T& front();               // Returns a reference to the first element
	    const T& back();                // Returns a reference to the last element
	    int size() const;               // Returns the current number of elements in the vector
	    int capacity() const;           // Returns the current capacity of the vector
	    bool empty() const;             // Checks if the vector is empty
	    void shrink_to_fit();           // Reduces the vector's capacity to fit its size
	};

//==================================================================//
template <typename T>
MyVector<T>::MyVector()
  : array(nullptr), v_size(0), v_capacity(0)
{}

template <typename T>
MyVector<T>::MyVector(int cap) : v_size(0), v_capacity(cap) // Constructor initializes size to 0 and capacity to cap
{
    // If no capacity is provided, v_capacity remains 0, and array is set to nullptr.
    if(v_capacity > 0) // Check if capacity is greater than 0
        array = new T[v_capacity]; // Allocate memory for array with given capacity
    else
        array = nullptr; // Set array to nullptr if capacity is 0
}

template <typename T>
MyVector<T>::~MyVector() // Destructor to release allocated memory
{
    delete[] array; // Free allocated memory to prevent memory leaks
}

template <typename T>
void MyVector<T>::reserve(int n) // Function to reserve memory for the vector
{
    if(n > v_capacity) // Only allocate new memory if n is greater than current capacity
    {
        T* newArray = new T[n]; // Allocate new array with new capacity
        for (int i = 0; i < v_size; i++) // Copy existing elements to the new array
            newArray[i] = array[i]; // Copy each element from old array to new array
        delete[] array; // Free old array memory
        array = newArray; // Update array pointer to new memory
        v_capacity = n; // Update capacity to new size
    }
}

template <typename T>
void MyVector<T>::push_back(T element) // Function to add an element at the end of the vector
{
    if(v_size == v_capacity) // Check if resizing is needed
    {
        // If capacity is 0, set new capacity to 1; otherwise, double the capacity.
        int newCapacity = (v_capacity == 0) ? 1 : v_capacity * 2; // Determine new capacity
        reserve(newCapacity); // Allocate more space if needed
    }
    array[v_size++] = element; // Add new element and increment size
}

template <typename T>
void MyVector<T>::insert(int index, T element) // Function to insert element at a specific index
{
    if(index < 0 || index > v_size - 1) // Check if index is within valid range
        throw out_of_range("Index out of range"); // Throw exception if index is invalid

    if(v_size == v_capacity) // Check if resizing is needed
    {
        // If capacity is 0, set new capacity to 1; otherwise, double the capacity.
        int newCapacity = (v_capacity == 0) ? 1 : v_capacity * 2; // Determine new capacity
        reserve(newCapacity); // Allocate more space if needed
    }
    
    // Shift elements to the right starting at the specified index
    for (int i = v_size; i > index; i--) // Shift elements one position to the right
        array[i] = array[i - 1]; // Move element at i-1 to position i

    array[index] = element; // Insert new element at specified index
    ++v_size; // Increase size after insertion
}

template <typename T>
void MyVector<T>::erase(int index) // Function to remove element at a given index
{
    if(index < 0 || index >= v_size) // Check if index is within valid range
        throw out_of_range("Index out of range"); // Throw exception if index is invalid
    
    for (int i = index; i < v_size - 1; i++) // Shift elements left to fill the gap
        array[i] = array[i + 1]; // Move next element to current position
    --v_size; // Decrease size after deletion
}

template <typename T>
T& MyVector<T>::operator[](int index) // Overloaded operator[] to access elements
{
    // No bounds checking as per specification; behavior is undefined for invalid index.
    return array[index]; // Return reference to the element at the given index
}

template <typename T>
T& MyVector<T>::at(int index) // Function to access elements with bounds checking
{
    if(index < 0 || index >= v_size) // Check if index is within bounds
        throw out_of_range("Index out of range"); // Throw exception if index is invalid
    return array[index]; // Return reference to the element at the given index
}

template <typename T>
const T& MyVector<T>::front() // Function to get the first element
{
    if (v_size == 0) // Check if vector is empty
        throw runtime_error("Vector is empty"); // Throw exception if no elements are present
    return array[0]; // Return reference to the first element
}

template <typename T>
const T& MyVector<T>::back() // Function to get the last element
{
    if (v_size == 0) // Check if vector is empty
        throw runtime_error("Vector is empty"); // Throw exception if no elements are present
    return array[v_size - 1]; // Return reference to the last element
}

template <typename T>
int MyVector<T>::size() const // Function to return the current size of the vector
{
    return v_size; // Return size of vector
}

template <typename T>
int MyVector<T>::capacity() const // Function to return the current capacity of the vector
{
    return v_capacity; // Return allocated capacity
}

template <typename T>
bool MyVector<T>::empty() const // Function to check if vector is empty
{
    return (v_size == 0); // Return true if size is 0, false otherwise
}

template <typename T>
void MyVector<T>::shrink_to_fit() // Function to shrink capacity to match the actual size
{
    if(v_capacity != v_size) // Only shrink if capacity is greater than size
    {
        if(v_size > 0) // If there are elements in the vector
        {
            T* newArray = new T[v_size]; // Allocate new array with exact size
            for (int i = 0; i < v_size; i++) // Copy elements to new array
                newArray[i] = array[i]; // Copy each element
            delete[] array; // Free old array memory
            array = newArray; // Update array pointer to new array
        }
        else // If vector is empty
        {
            delete[] array; // Free memory
            array = nullptr; // Set array pointer to null
        }
        v_capacity = v_size; // Update capacity to match size
    }
}

//==================================================================//
#endif