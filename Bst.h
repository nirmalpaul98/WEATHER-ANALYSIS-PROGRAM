#ifndef BST_H_INCLUDED
#define BST_H_INCLUDED

//---------------------------------------------------------------------------------

#include <iostream>

using std::cout;
using std::endl;

//---------------------------------------------------------------------------------

     /**
     * @brief Represents a single node in the binary search tree.
     *
     * @tparam T Type of data stored in the node.
     */
template<class T>
struct Node
{
    T key;           /// Node value
    Node *left;     /// Pointer to left child
    Node *right;   /// Pointer to right child
    int height;   /// Height of the node for balancing

    /**
     * @brief Default constructor for a node.
     */
    Node();

    /**
     * @brief Constructs a node with a specific value.
     * @param keyValue The value to store in the node.
     */
    Node(const T &keyValue);
};

    /**
     * @class Bst
     * @brief Templated bst class
     *
     * A templated binary search tree (BST) with methods
     * for inserting, searching, and traversing the tree in in-order,
     * pre-order, and post-order.
     *
     * @author Nirmal Paul
     * @version 1.0
     * @date 10/11/2025
     *
     * @author Nirmal Paul
     * @version 2.0
     * @date 16/11/2025
     * Added AVL helper method to assist with balancing the tree
     *
     * @todo None
     * @bug None
     */

template<class T>
class Bst
{
public:
    using funcPtr = void(*)(const T&); /// Define function pointer

    /**
     * @brief Default constructor that initializes an empty BST.
     */
    Bst();

    /**
     * @brief Destructor that cleans up the BST's allocated nodes.
     */
    ~Bst();

    /**
     * @brief Copy constructor.
     *
     * Initializes a new BST as a deep copy of another BST.
     * @param other The BST to copy from.
     */
    Bst(const Bst<T> &other);

    /**
     * @brief Assignment operator.
     *
     * Copies all elements from another BST.
     * @param other The BST to copy from.
     * @return Reference to the updated BST.
     */
    Bst<T>& operator=(const Bst<T> &other);

    /**
     * @brief Checks if the BST is empty.
     *
     * @return True if the BST has no elements, otherwise false.
     */
    bool IsEmpty() const;

    /**
     * @brief Inserts a value into the BST, balancing it if needed.
     *
     * @param insertItem The value to insert into the BST.
     */
    void Insert(const T &insertItem);

    /**
     * @brief Searches for a value in the BST.
     *
     * @param searchItem The value to search for.
     * @return True if the value is found, otherwise false.
     */
    bool Search(const T &searchItem) const;

    /**
     * @brief Performs in-order traversal and applies a function to each node.
     *
     * @param f Function to apply to each node during traversal.
     */
    void inOrder(const funcPtr f) const;

    /**
     * @brief Performs pre-order traversal and applies a function to each node.
     *
     * @param f Function to apply to each node during traversal.
     */
    void preOrder(const funcPtr f) const;

    /**
     * @brief Performs post-order traversal and applies a function to each node.
     *
     * @param f Function to apply to each node during traversal.
     */
    void postOrder(const funcPtr f) const;

private:

    Node<T> *m_root;

    /// Recursive traversal methods
    void PrivateInOrder(const Node<T> *currentNode, const funcPtr f) const;
    void PrivatePreOrder(const Node<T> *currentNode, const funcPtr f) const;
    void PrivatePostOrder(const Node<T> *currentNode, const funcPtr f) const;

    /// AVL helper methods
    Node<T> *InsertHelper(Node<T> *node, const T &insertItem);
    int Height(Node<T> *node) const;
    int GetBalance(Node<T> *node) const;
    Node<T> *RightRotate(Node<T> *y);
    Node<T> *LeftRotate(Node<T> *x);

    /// Utility methods
    Node<T> *PrivateCopy(const Node<T> *node);
    void DeleteTree(Node<T> *currentNode);
};

//---------------------------------------------------------------------------------
// Method implementation

// Struct default constructor
template<class T>
Node<T>::Node()
{
    key = T();
    left = nullptr;
    right = nullptr;
}

//---------------------------------------------------------------------------------
// Struct parameterised constructor
template<class T>
Node<T>::Node(const T &keyValue)
{
    key = keyValue;
    left = nullptr;
    right = nullptr;
    height = 1;
}

//---------------------------------------------------------------------------------
// Constructor for Bst (AVL)
template<class T>
Bst<T>::Bst()
{
    m_root = nullptr;
}

//---------------------------------------------------------------------------------
// Destructor for Bst (AVL)
template<class T>
Bst<T>::~Bst()
{
    DeleteTree(m_root);
    m_root = nullptr;
}

//---------------------------------------------------------------------------------
// Copy Constructor
template<class T>
Bst<T>::Bst(const Bst<T> &other)
{
    m_root = PrivateCopy(other.m_root);
}

//---------------------------------------------------------------------------------
// Assignment Operator
template<class T>
Bst<T> &Bst<T>::operator=(const Bst<T> &other)
{
    if (this != &other)
    {
        DeleteTree(m_root);
        m_root = PrivateCopy(other.m_root);
    }
    return *this;
}

//---------------------------------------------------------------------------------
// IsEmpty method to check if Bst is empty
template<class T>
bool Bst<T>::IsEmpty() const
{
    return m_root == nullptr;
}

//---------------------------------------------------------------------------------
// Insert method with AVL balancing
template<class T>
void Bst<T>::Insert(const T &insertItem)
{
    m_root = InsertHelper(m_root, insertItem);
}

//---------------------------------------------------------------------------------
// Helper function to insert a node and balance the tree
template<class T>
Node<T> *Bst<T>::InsertHelper(Node<T> *node, const T &insertItem)
{
    if (node == nullptr)
    {
        return new Node<T>(insertItem);
    }

    if (insertItem < node->key)
    {
        node->left = InsertHelper(node->left, insertItem);
    }
    else if (insertItem > node->key)
    {
        node->right = InsertHelper(node->right, insertItem);
    } else
    {
        return node;
    }

    // Update the height of this node
    node->height = 1 + std::max(Height(node->left), Height(node->right));

    // Get the balance factor of this node to check if it is unbalanced
    int balance = GetBalance(node);

    // Left Left Case
    if (balance > 1 && insertItem < node->left->key)
    {
        return RightRotate(node);
    }

    // Right Right Case
    if (balance < -1 && insertItem > node->right->key)
    {
        return LeftRotate(node);
    }

    // Left Right Case
    if (balance > 1 && insertItem > node->left->key)
    {
        node->left = LeftRotate(node->left);
        return RightRotate(node);
    }

    // Right Left Case
    if (balance < -1 && insertItem < node->right->key)
    {
        node->right = RightRotate(node->right);
        return LeftRotate(node);
    }

    return node;
}

//---------------------------------------------------------------------------------
// Search, return true if found
template<class T>
bool Bst<T>::Search(const T &searchItem) const
{
    Node<T> *current = m_root;

    while (current != nullptr)
    {
        if (searchItem == current->key)
        {
            return true;
        }
        else if (searchItem < current->key)
        {
            current = current->left;
        }
        else
        {
            current = current->right;
        }
    }
    return false;
}

//---------------------------------------------------------------------------------
// Traversal methods

// In-order traversal, outputs keys in ascending order
template<class T>
void Bst<T>::inOrder(const funcPtr f) const
{
    PrivateInOrder(m_root, f);
}

//---------------------------------------------------------------------------------
// In-order helper, recursively inserts new key into correct position in the tree
template<class T>
void Bst<T>::PrivateInOrder(const Node<T> *currentNode, const funcPtr f) const
{
    if (currentNode != nullptr)
    {
        PrivateInOrder(currentNode->left, f);
        f(currentNode->key);
        PrivateInOrder(currentNode->right, f);
    }
}

//---------------------------------------------------------------------------------
// Pre-order traversal, outputs root node before child nodes
template<class T>
void Bst<T>::preOrder(const funcPtr f) const
{
    PrivatePreOrder(m_root, f);
}

//---------------------------------------------------------------------------------
// Pre-Order helper, recursively process root, then left and right subtrees
template<class T>
void Bst<T>::PrivatePreOrder(const Node<T> *currentNode, const funcPtr f) const {
    if (currentNode != nullptr)
    {
        f(currentNode->key);
        PrivatePreOrder(currentNode->left, f);
        PrivatePreOrder(currentNode->right, f);
    }
}

//---------------------------------------------------------------------------------
// Post-order traversal, outputs child nodes before root nodes
template<class T>
void Bst<T>::postOrder(const funcPtr f) const
{
    PrivatePostOrder(m_root, f);
}

//---------------------------------------------------------------------------------
// Post-order helper, ,recursively process left and right subtrees, then root
template<class T>
void Bst<T>::PrivatePostOrder(const Node<T> *currentNode, const funcPtr f) const {
    if (currentNode != nullptr)
    {
        PrivatePostOrder(currentNode->left, f);
        PrivatePostOrder(currentNode->right, f);
        f(currentNode->key);
    }
}

//---------------------------------------------------------------------------------
// AVL helper methods

// Height helper, returns height of node, 0 if node is null
template<class T>
int Bst<T>::Height(Node<T> *node) const
{
    if(node == nullptr)
    {
        return 0;
    }
    else
    {
        return node->height;
    }
}

//---------------------------------------------------------------------------------
// GetBalance, returns balance factor of node for AVL balancing
template<class T>
int Bst<T>::GetBalance(Node<T> *node) const
{
    if(node == nullptr)
    {
        return 0;
    }
    else
    {
        return Height(node->left) - Height(node->right);
    }
}

//---------------------------------------------------------------------------------
// RightRotate, rotates subtree right to maintain balance
template<class T>
Node<T> *Bst<T>::RightRotate(Node<T> *y)
{
    Node<T>* x = y->left;
    Node<T>* T2 = x->right;

    x->right = y;
    y->left = T2;

    y->height = std::max(Height(y->left), Height(y->right)) + 1;
    x->height = std::max(Height(x->left), Height(x->right)) + 1;

    return x;
}

//---------------------------------------------------------------------------------
// LeftRotate, rotates subtree left to maintain balance
template<class T>
Node<T> *Bst<T>::LeftRotate(Node<T> *x)
{
    Node<T>* y = x->right;
    Node<T>* T2 = y->left;

    y->left = x;
    x->right = T2;

    x->height = std::max(Height(x->left), Height(x->right)) + 1;
    y->height = std::max(Height(y->left), Height(y->right)) + 1;

    return y;
}

//---------------------------------------------------------------------------------
// Delete utility, recursively deletes all nodes in the tree to free memory
template<class T>
void Bst<T>::DeleteTree(Node<T> *currentNode)
{
    if (currentNode != nullptr)
    {
        DeleteTree(currentNode->left);
        DeleteTree(currentNode->right);
        delete currentNode;
    }
}

//---------------------------------------------------------------------------------
// Copy utility, recursively copy left and right subtree to new node
template<class T>
Node<T> *Bst<T>::PrivateCopy(const Node<T> *node)
{
    if (node == nullptr)
    {
        return nullptr;
    }
    Node<T>* newNode = new Node<T>(node->key);
    newNode->left = PrivateCopy(node->left);
    newNode->right = PrivateCopy(node->right);
    newNode->height = node->height;
    return newNode;
}

#endif // BST_H_INCLUDED
