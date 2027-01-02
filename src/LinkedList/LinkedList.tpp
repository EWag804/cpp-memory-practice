#include "LinkedList.h"

//        //
//  Node  //
//        //


template<typename T>
LinkedList<T>::Node::Node() : 
    val_(), 
    next(nullptr), 
    previous(nullptr) 
{}

template<typename T>
LinkedList<T>::Node::Node( const T val ) : 
    val_(val), 
    next(nullptr), 
    previous(nullptr) 
{}

template<typename T>
LinkedList<T>::Node::Node( const Node& other ) :
    val_(other.val_),
    next(nullptr),
    previous(nullptr)
{}

template<typename T>
LinkedList<T>::Node::Node( Node&& other) noexcept :
    val_( std::move(other.val_) ),
    next( other.next ),
    previous( other.previous )
{
    other.val_ = T{};
    other.next = nullptr;
    other.previous = nullptr;
}

template<typename T> LinkedList<T>::Node& 
LinkedList<T>::Node::operator=( const Node& other )
{   
    if( other != this ){
        val_ = other.val_;
        next = other.next;
        previous = other.previous;
    }
    return *this;
}

template<typename T> LinkedList<T>::Node&
LinkedList<T>::Node::operator=( Node&& other )
{
    if( other != this ){
        val_ = std::move(other.val_);
        next = other.next;
        previous = other.previous;

        other.val_ = T{};
        other.next = nullptr;
        other.previous = nullptr;
    }
    return *this;
}

template<typename T>
LinkedList<T>::Node::~Node()
{   
    if( previous ){ previous->next = next; }
    if( next ){ next->previous = previous; }
}

template<typename T>
const T& LinkedList<T>::Node::operator*() const 
{
    return val_;
}


//              //
//  LinkedList  //
//              //

template<typename T>
LinkedList<T>::LinkedList() :
    size_(0),
    head(nullptr),
    tail(nullptr)
{}

template<typename T>
LinkedList<T>::LinkedList( const T& val ) :
    size_(1),
    head( Node{ val } ),
    tail( head )
{}

template<typename T>
LinkedList<T>::LinkedList( const std::initializer_list<T>& values ) :
    size_( values.size() )
{
    auto val = values.begin();
    Node* curNode = new Node {*val};
    head = curNode;

    while( ++val != values.end() ){
        curNode->next = new Node{ *val };
        curNode->next->previous = curNode;
        curNode = curNode->next;
    }

    tail = curNode;
}

template<typename T>
LinkedList<T>::LinkedList( const LinkedList& other ) :
    size_( other.size_ )
{   
    Node* ogNode = other.head;
    Node* curNode = new Node(*ogNode);
    head = curNode;
    
    while( ogNode->next != nullptr ){
        ogNode = ogNode->next;
        curNode->next = new Node(*ogNode);
        curNode->next->previous = curNode;
        curNode = curNode->next;
    }

    tail = curNode;
}

template<typename T>
LinkedList<T>::LinkedList( LinkedList&& other ) noexcept :
    size_( other.size_ ),
    head( other.head ),
    tail( other.tail )
{
    other.size_ = 0;
    other.head = nullptr;
    other.tail = nullptr;
}

template<typename T> LinkedList<T>&
LinkedList<T>::operator=( const LinkedList& other )
{
    if( &other != this ){
        size_ = other.size_;
        Node* ogNode = other.head;
        Node* curNode = new Node(*ogNode);
        head = curNode;
        
        while( ogNode->next ){
            ogNode = ogNode->next;
            curNode->next = new Node(*ogNode);
            curNode->next->previous = curNode;
            curNode = curNode->next;
        }

        tail = curNode;
    }
    return *this;
}

template<typename T> LinkedList<T>&
LinkedList<T>::operator=( LinkedList&& other ) noexcept
{
    if( other != this ){
        size_ = other.size_;
        other.size_ = 0;

        head = other.head;
        other.head = nullptr;

        tail = other.tail;
        other.tail = nullptr;
    }
    return *this;
}

template<typename T>
LinkedList<T>::~LinkedList()
{
    Node* curNode = head;

    while (curNode != nullptr) {
        Node* next = curNode->next;
        curNode->next = nullptr;
        curNode->previous = nullptr;

        delete curNode;
        curNode = next;
    }

    head = nullptr;
    tail = nullptr;
    size_ = 0;
}



template<typename T>
void LinkedList<T>::append(T item){
    if( tail != nullptr ){
        tail->next = new Node(item);
        tail->next->previous = tail;
        tail = tail->next;
    } 
    else {
        head = new Node(item);
        tail = head;
    }
    ++size_;
}

template<typename T>
void LinkedList<T>::prepend( T item ){
    if( head != nullptr ){
        head->previous = new Node(item);
        head->previous->next = head;
        head = head->previous;
    }
    else {
        head = new Node(item);
        tail = head;
    }
    
    ++size_;
}

template<typename T>
void LinkedList<T>::put( T item, std::size_t index ) {
    if( index == 0 ){ prepend( item ); return; }
    if( index == size_ ){ append( item ); return; }
    if( index > size_ ) throw new std::out_of_range(
        std::format("Index {} out of range for size {}", index, size_)
    );
    Node* curNode = head;
    for(int i = 0; i < index; i++ ){
        curNode = curNode->next;
    }
    Node* newNode = new Node(item);

    newNode->next = curNode;
    newNode->previous = curNode->previous;
    newNode->previous->next = newNode;
    curNode->previous = newNode;

    ++size_;
}

template<typename T>
T LinkedList<T>::pop() {
    if( size_ == 0 ) throw new std::out_of_range("cannot pop from empty list");
    if( size_ == 1 ) head = nullptr;
    
    T val = **tail;

    Node* temp = tail->previous;
    delete tail;
    tail = temp;

    --size_;
    return val;
}

template<typename T>
T LinkedList<T>::popFront() {
    if( size_ == 0 ) throw new std::out_of_range("cannot pop from empty list");
    if( size_ == 1 ) tail = nullptr;
    
    T val = **head;

    Node* temp = head->next;
    delete head;
    head = temp;

    --size_;
    return val;
}

template<typename T>
T LinkedList<T>::popAt( std::size_t index ){
    if( index == 0 ) return popFront();
    if( index == size_ - 1 ) return pop();

    if( size_ == 0 ) throw new std::out_of_range("cannot pop from empty list");
    if( index > size_ - 1 ) throw new std::out_of_range(
        std::format("index {} out of range for size {}", index, size_)
    );
    
    Node* curNode = head;
    for( int i = 0; i < index; i++){ curNode = curNode->next; }

    Node* previous = curNode->previous;
    Node* next = curNode->next;
    T val = **curNode;

    previous->next = next;
    next->previous = previous;

    curNode->next = nullptr;
    curNode->previous = nullptr;

    delete curNode;

    --size_;
    return val;
}

template<typename T>
const T& LinkedList<T>::at( std::size_t index ) const {
    if( index == 0 ){ return **head; }
    if( index == size_ ){ return **tail; }
    if( index > size_ ) throw new std::out_of_range(
        std::format("Index {} out of range for size {}", index, size_)
    );
    Node* curNode = head;
    for( int i = 0; i < index; i++ ){ curNode = curNode->next; }

    return **curNode;
}

template<typename T>
const std::size_t LinkedList<T>::size() const {
    return size_;
}

template<typename T>
std::string LinkedList<T>::toString() const {
    if( size_ == 0 ) return "Empty";

    std::ostringstream output;
    output << "[ ";
    Node* curNode = head;
    output << **curNode;
    while( curNode->next != nullptr ){
        curNode = curNode->next;
        output << " <-> ";
        output << **curNode;
    }
    output << " ]";
    return output.str();
}

template<typename T>
std::ostream& operator<<(std::ostream& os, const LinkedList<T>& LL ){
    os << LL.toString();
    return os;
}

template<typename T>
bool LinkedList<T>::isEmpty() const {
    return size_ == 0;
}

template<typename T>
LinkedList<T>::operator bool() const {
    return isEmpty();
}

//            //
//  Iterator  //
//            //

template<typename T> LinkedList<T>::Iterator&
LinkedList<T>::Iterator::operator++(){
    m_ptr = m_ptr->next;
    return *this;
}

template<typename T> LinkedList<T>::Iterator
LinkedList<T>::Iterator::operator++(int){
    Iterator tmp = *this;
    m_ptr = m_ptr->next;
    return tmp;
}

template<typename T> LinkedList<T>::Iterator&
LinkedList<T>::Iterator::operator--(){
    m_ptr = m_ptr->previous;
    return *this;
}

template<typename T> LinkedList<T>::Iterator
LinkedList<T>::Iterator::operator--(int){
    Iterator tmp = *this;
    m_ptr = m_ptr->previous;
    return tmp;
}

template<typename T>
LinkedList<T>::Iterator LinkedList<T>::begin(){ 
    return Iterator{head}; 
}

template<typename T>
LinkedList<T>::Iterator LinkedList<T>::rbegin(){
    return Iterator{tail};
}

template<typename T>
LinkedList<T>::Iterator LinkedList<T>::end(){ 
    return Iterator{nullptr}; 
}

template<typename T>
LinkedList<T>::Iterator LinkedList<T>::rend(){ 
    return Iterator{nullptr}; 
}