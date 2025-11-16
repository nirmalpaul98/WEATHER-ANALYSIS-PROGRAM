#ifndef VECTOR_H_INCLUDED
#define VECTOR_H_INCLUDED

//---------------------------------------------------------------------------------

#include <vector>

//---------------------------------------------------------------------------------

    /**
     * @class Vector
     * @brief Templated vector class
     *
     * Encapsulate std::vector in templated class
     *
     * @author Nirmal Paul
     * @version 1.0
     * @date 02/10/2025
     *
     * @author Nirmal Paul
     * @version 2.0
     * @date 02/10/2025
     * Encapsulate STL vector and modify methods accordingly
     *
     * @author Nirmal Paul
     * @version 2.1
     * @date 16/11/2025
     * Change implementation from try-catch to manual check
     *
     * @todo None
     * @bug None known at this time
     */

template <class T>
class Vector
{
public:

    /**
     * @brief Constructs an empty Vector.
     */
    Vector();

    /**
     * @brief Destructs the Vector and frees allocated memory.
     */
    ~Vector();

    /**
     * @brief Constructs a Vector by copying from another Vector.
     *
     * @param other The Vector to copy from.
     */
    Vector(const Vector<T> &other);

    /**
     * @brief Assigns the contents of another Vector to the current Vector.
     *
     * @param other The Vector to copy from.
     * @return A reference to the current Vector after assignment.
     */
    Vector<T> &operator=(const Vector<T> &other);

    /**
     * @brief Adds an element to the end of the Vector.
     *
     * Automatically resizes to double capacity if full.
     *
     * @param item The item to add.
     * @return True if added successfully, false otherwise.
     */
    bool Add(const T &item);

    /**
     * @brief Inserts an element at a specified index in the Vector.
     *
     * Elements to the right of the insertion point are shifted.
     *
     * @param index The position to insert the element.
     * @param item The item to insert.
     * @return True if inserted successfully, false otherwise.
     */
    bool Insert(int index, const T &item);

    /**
     * @brief Removes the last element in the Vector.
     *
     * The removed element is stored in the provided reference.
     *
     * @param item Reference to store the removed element.
     * @return True if removed successfully, false if the Vector is empty.
     */
    bool Remove(T &item);

    /**
     * @brief Deletes an element at a specific index in the Vector.
     *
     * Elements to the right of the deletion point are shifted.
     *
     * @param index The position of the element to delete.
     * @return True if deleted successfully, false otherwise.
     */
    bool Delete(int index);

    /**
     * @brief Retrieves the element at a specific index in the Vector.
     *
     * The element is assigned to the provided reference.
     *
     * @param index The position of the element to retrieve.
     * @param item Reference where the retrieved element will be stored.
     * @return True if retrieved successfully, false otherwise.
     */
    bool At(int index, T &item) const;

    /**
     * @brief Modifies the element at a specific index.
     *
     * Sets the element at the specified index to the given value.
     *
     * @param index The position of the element to modify.
     * @param item The new value for the element.
     * @return True if modified successfully, false if the index is out of range.
     */
    bool Modify(int index, const T &item);

    /**
     * @brief Retrieves the current number of elements in the Vector.
     *
     * @return The current size of the Vector.
     */
    int GetSize() const;

private:

    std::vector<T> m_array;
};

//---------------------------------------------------------------------------------
// Methods implementations

// Default constructor, initialize std::vector
template <class T>
Vector<T>::Vector() : m_array() {}

//---------------------------------------------------------------------------------
// Destructor, std::vector manages memory automatically
template <class T>
Vector<T>::~Vector() {}

//---------------------------------------------------------------------------------
// Use std::vector's copy constructor
template <class T>
Vector<T>::Vector(const Vector<T> &other) : m_array(other.m_array) {}

//---------------------------------------------------------------------------------
// Use std::vector's assignment operator
template <class T>
Vector<T>& Vector<T>::operator=(const Vector<T>& other)
{
    if(this != &other)
    {
        m_array = other.m_array;
    }
    return *this;
}

//---------------------------------------------------------------------------------
// Use std::vector's push_back
template <class T>
bool Vector<T>::Add(const T &item)
{
    m_array.push_back(item);
    return true;
}

//---------------------------------------------------------------------------------
// Use std::vector's insert
template <class T>
bool Vector<T>::Insert(int index, const T &item)
{
    if(index >= 0 && index <= m_array.size())
    {
        m_array.insert(m_array.begin() + index, item);
        return true;
    }
    else
    {
        return false;
    }
}

//---------------------------------------------------------------------------------
// Use std::vector's pop_back
template <class T>
bool Vector<T>::Remove(T &item)
{
    if(m_array.empty())
    {
        return false;
    }
    item = m_array.back();
    m_array.pop_back();
    return true;
}

//---------------------------------------------------------------------------------
// Use std::vector's erase
template <class T>
bool Vector<T>::Delete(int index)
{
    if(index >= 0 && index < m_array.size())
    {
        m_array.erase(m_array.begin() + index);
        return true;
    }
    else
    {
        return false;
    }
}

//---------------------------------------------------------------------------------
// Access element using std::vector's at() for bounds checking
template <class T>
bool Vector<T>::At(int index, T &item) const
{
    if(index >= 0 && index < m_array.size())
    {
        item = m_array[index];
        return true;
    }
    else
    {
        return false;
    }
}

//---------------------------------------------------------------------------------
// Modify element using std::vector's at() for bounds checking
template <class T>
bool Vector<T>::Modify(int index, const T &item)
{
    if(index >= 0 && index < m_array.size())
    {
        m_array[index] = item;
        return true;
    }
    else
    {
        return false;
    }
}

//---------------------------------------------------------------------------------
// Use std::vector's size
template <class T>
int Vector<T>::GetSize() const
{
    return m_array.size();
}

#endif // VECTOR_H_INCLUDED
