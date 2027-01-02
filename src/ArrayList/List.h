#pragma once
#include <cstddef>
#include <memory>
#include <string>
#include <sstream>
#include <iterator>
#include <stdexcept>
#include <format>

template<typename T>
class List {
private:
    std::allocator<T> malloc_;
    std::size_t size_;
    std::size_t capacity_;
    T* dat_;

    void resize();
public:
    List();
    List( std::size_t initc );
    List( const std::initializer_list<T>& list );

    List( const List&  other );
    List( List&& other ) noexcept;
    List& operator=( const List& other );
    List& operator=( List&& other ) noexcept;

    ~List(); 

    void append(T item);
    void preprend(T item);
    void put( T item, std::size_t index );
    T pop();
    T pop( std::size_t index );

    T& operator[](std::size_t index);
    const T& operator[](std::size_t index) const;
    const T& at(std::size_t index) const;

    List subArray(size_t start, size_t end);
    List subArray(T* start, T* end);

    std::size_t size() const;
    std::string toString() const;
    bool isEmpty() const;
    explicit operator bool() const;

    struct Iterator {
    private:
        T* m_ptr = nullptr;
        
    public:

        // Iterator Traits
        using iterator_category = std::contiguous_iterator_tag;
        using difference_type   = std::ptrdiff_t;
        using value_type        = T;
        using pointer           = T*;
        using reference         = T&;

        Iterator() = default;
        explicit Iterator(T* ptr) : m_ptr(ptr){}

        reference operator*() const { return *m_ptr; }
        pointer operator->() const { return m_ptr; }
        reference operator[]( difference_type n ) const { return m_ptr[n]; }

        Iterator& operator++();
        Iterator operator++(int);
        Iterator& operator--();
        Iterator operator--(int);

        Iterator& operator+=( difference_type n );
        Iterator& operator-=( difference_type n );
        Iterator operator+( difference_type n ) const { return Iterator(m_ptr + n); }
        Iterator operator-( difference_type n ) const { return Iterator(m_ptr - n); }
        difference_type operator-( const Iterator& other ) const { return m_ptr - other.m_ptr; }

        friend Iterator operator+( difference_type n, const Iterator &it ) { return it.m_ptr + n; }

        bool operator==(const Iterator& other) const { return m_ptr == other.m_ptr; }
        bool operator!=(const Iterator& other) const { return m_ptr != other.m_ptr; }
        bool operator<(const Iterator& other) const  { return m_ptr < other.m_ptr; }
        bool operator>(const Iterator& other) const  { return m_ptr > other.m_ptr; }
        bool operator<=(const Iterator& other) const { return m_ptr <= other.m_ptr; }
        bool operator>=(const Iterator& other) const { return m_ptr >= other.m_ptr; }

    };

    List subArray(Iterator start, Iterator end);
    Iterator begin();
    Iterator end();
    
};

#include "List.tpp"