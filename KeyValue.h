#pragma once
#include <cassert>

template <typename K, typename V>
class KeyValuePair {
public:
    K key;
    V value;

  
    KeyValuePair() : key(K()), value(V()) {}
    KeyValuePair(const K& k, const V& v) : key(k), value(v) {}

    
    V& operator[](K k) {
        if (k == this->key) return value;
        assert(!"Key mismatch in pair!");
        return value;
    }
};