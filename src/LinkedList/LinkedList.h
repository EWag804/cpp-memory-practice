#pragma once
#include "../utils.cpp"
#include <iostream>
#include <initializer_list>
#include <sstream>
#include <format>
#include <stdexcept>

template <typename T>
class LinkedList {
private:

    struct Node {
    private:
        T val_{};
        Node* next;
        Node* previous;

    public:
        Node();
        Node( const T val );
        Node( const Node& other );
        Node( Node&& other ) noexcept;
        Node& operator=( const Node& other );
        Node& operator=( Node&& other );
        ~Node();

        const T& operator*() const;

        friend class LinkedList<T>;
    };

    void removeNode( Node& node );

    std::size_t size_;
    Node* head;
    Node* tail;

public:
    LinkedList();
    LinkedList( const T& val );
    LinkedList( const std::initializer_list<T>& values );
    LinkedList( const LinkedList& other );
    LinkedList( LinkedList&& other ) noexcept;
    LinkedList& operator=( const LinkedList& other );
    LinkedList& operator=( LinkedList&& other ) noexcept;
    ~LinkedList();

    void append(T item);
    void prepend(T item);
    void put( T item, std::size_t index );
    T pop();
    T popFront();
    T popAt( std::size_t index );

    const T& at( std::size_t index ) const;

    const std::size_t size() const;
    std::string toString() const;
    bool isEmpty() const;
    explicit operator bool() const;

    struct Iterator {
    private:
        Node* m_ptr = nullptr;

    public:

        // Iterator Traits
        using iterator_category = std::bidirectional_iterator_tag;
        using difference_type   = std::ptrdiff_t;
        using value_type        = Node;
        using pointer           = Node*;
        using reference         = Node&;

        Iterator() = default;
        explicit Iterator(Node* ptr) : m_ptr(ptr){}

        reference operator*() const { return *m_ptr; }
        pointer operator->() const { return m_ptr; }

        Iterator& operator++();
        Iterator operator++(int);
        Iterator& operator--();
        Iterator operator--(int);

        bool operator==(const Iterator& other) const { return m_ptr == other.m_ptr; }
        bool operator!=(const Iterator& other) const { return m_ptr != other.m_ptr; }
        bool operator<(const Iterator& other) const  { return m_ptr < other.m_ptr;  }
        bool operator>(const Iterator& other) const  { return m_ptr > other.m_ptr;  }
        bool operator<=(const Iterator& other) const { return m_ptr <= other.m_ptr; }
        bool operator>=(const Iterator& other) const { return m_ptr >= other.m_ptr; }
        
    };

    Iterator begin();
    Iterator rbegin();
    Iterator end();
    Iterator rend();
};

#include "LinkedList.tpp"