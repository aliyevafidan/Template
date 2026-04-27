#pragma once
#include "keyValue.h"
#include <cassert>

template <typename TKey, typename TValue>
class Dictionary {
private:
    KeyValuePair<TKey, TValue>* _data = nullptr;
    size_t _size = 0;
    size_t _max_cap = 5;

    void resize() {
        _max_cap *= 2;
        KeyValuePair<TKey, TValue>* temp = new KeyValuePair<TKey, TValue>[_max_cap];
        for (size_t i = 0; i < _size; i++) {
            temp[i] = _data[i];
        }
        delete[] _data;
        _data = temp;
    }

public:
  
    Dictionary() {
        _data = new KeyValuePair<TKey, TValue>[_max_cap];
    }

    ~Dictionary() {
        if (_data) {
            delete[] _data;
            _data = nullptr;
        }
    }

  
    Dictionary(const Dictionary& other) {
        _size = other._size;
        _max_cap = other._max_cap;
        _data = new KeyValuePair<TKey, TValue>[_max_cap];
        for (size_t i = 0; i < _size; i++) _data[i] = other._data[i];
    }

    Dictionary& operator=(const Dictionary& other) {
        if (this != &other) {
            delete[] _data;
            _size = other._size;
            _max_cap = other._max_cap;
            _data = new KeyValuePair<TKey, TValue>[_max_cap];
            for (size_t i = 0; i < _size; i++) _data[i] = other._data[i];
        }
        return *this;
    }

 
    size_t count() const { return _size; }
    size_t capacity() const { return _max_cap; }
    void clear() { _size = 0; }

    bool containsKey(const TKey key) const {
        for (size_t i = 0; i < _size; i++)
            if (_data[i].key == key) return true;
        return false;
    }

    bool containsValue(const TValue val) const {
        for (size_t i = 0; i < _size; i++)
            if (_data[i].value == val) return true;
        return false;
    }

    
    TValue& item(const TKey key) {
        for (size_t i = 0; i < _size; i++)
            if (_data[i].key == key) return _data[i].value;
        assert(!"Error: Key not found");
    }

    TValue& operator[](const TKey key) {
        for (size_t i = 0; i < _size; i++) {
            if (_data[i].key == key) return _data[i].value;
        }
        this->add(key, TValue());
        return _data[_size - 1].value;
    }

    bool remove(const TKey key) {
        for (size_t i = 0; i < _size; i++) {
            if (_data[i].key == key) {
                for (size_t j = i; j < _size - 1; j++)
                    _data[j] = _data[j + 1];
                _size--;
                return true;
            }
        }
        return false;
    }

   
    void add(const TKey key, const TValue value) {
        if (containsKey(key)) assert(!"Duplicate key!");
        if (_size >= _max_cap) resize();
        _data[_size++] = { key, value };
    }

    void add(const KeyValuePair<TKey, TValue> pair) {
        this->add(pair.key, pair.value);
    }

   
    const TKey* keys() const {
        TKey* k_arr = new TKey[_size];
        for (size_t i = 0; i < _size; i++) k_arr[i] = _data[i].key;
        return k_arr;
    }

    const TValue* values() const {
        TValue* v_arr = new TValue[_size];
        for (size_t i = 0; i < _size; i++) v_arr[i] = _data[i].value;
        return v_arr;
    }

    KeyValuePair<TKey, TValue>* items() { return _data; }
};