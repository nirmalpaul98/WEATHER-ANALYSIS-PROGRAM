#ifndef MAP_H_INCLUDED
#define MAP_H_INCLUDED

//---------------------------------------------------------------------------------

#include <map>

//---------------------------------------------------------------------------------

    /**
     * @class Map
     * @brief Templated map class
     *
     * Encapsulate std::map in templated class
     *
     * @author Nirmal Paul
     * @version 1.0
     * @date 14/11/2025
     *
     * @author Nirmal Paul
     * @version 2.0
     * @date 16/11/2025
     * Remove unnecessary methods and keep methods lesser than
     * or equal to 4
     *
     * @todo None
     * @bug None known at this time
     */

template <class K, class V>
class Map
{
public:
    /**
     * @brief Constructs an empty Map.
     */
    Map();

    /**
     * @brief Accesses or inserts the value associated with a given key.
     *
     * If the key does not exist in the map, a new entry is created with a default value.
     *
     * @param key The key for which to access or insert the value.
     * @return A reference to the value associated with the specified key.
     */
    V &operator[](const K &key);

    /**
     * @brief Retrieves the value associated with a specified key.
     *
     * Searches the map for the specified key and, if found, stores the associated
     * value in the provided variable.
     *
     * @param key The key to search in the map.
     * @param value The variable to store the found value if the key exists.
     * @return `true` if the key exists in the map, otherwise `false`.
     */
    bool Get(const K &key, V &value) const;
private:

    std::map<K, V> m_map;
};

//---------------------------------------------------------------------------------
// Methods implementations

// Default constructor, initialise std::map
template <class K, class V>Map<K, V>::Map() : m_map() {}

//---------------------------------------------------------------------------------
// Use std::map operator[] to insert and access
template <class K, class V>
V &Map<K, V>::operator[](const K &key)
{
    return m_map[key];
}

//---------------------------------------------------------------------------------
// Use std::map find to get the value link to the key
template <class K, class V>
bool Map<K, V>::Get(const K &key, V &value) const
{
    typename std::map<K, V>::const_iterator it = m_map.find(key);
    if (it != m_map.end())
    {
        value = it->second;
        return true;
    }
    return false;
}

#endif // MAP_H_INCLUDED
