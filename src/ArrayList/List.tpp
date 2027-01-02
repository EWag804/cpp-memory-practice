#include "List.h"

//
//  Constructors
//
template<typename T>
List<T>::List() : 
    size_(0), 
    capacity_(8) 
{
    dat_ = malloc_.allocate( capacity_ );
};

template<typename T>
List<T>::List( std::size_t initc ) : 
    size_(0), 
    capacity_(initc) 
{
    dat_ = capacity_ ? malloc_.allocate( capacity_ ) : nullptr;
}

template<typename T>
List<T>::List( const std::initializer_list<T>& list ) : 
    size_( list.size() ), 
    capacity_( list.size() << 1 )
{
    dat_ = malloc_.allocate( capacity_ );

    auto listIter = list.begin();
    for( std::size_t i = 0; i < size_; i++ ){ 
        std::allocator_traits<std::allocator<T>>::construct(
            malloc_, dat_ + i, *listIter
        );
        listIter++;
    }
}

template<typename T>
List<T>::List( const List& other) :
    size_( other.size_ ),
    capacity_(other.capacity_)
{   
    dat_ = malloc_.allocate( capacity_ );
    for( int i = 0; i < other.size_; i++ ){
        std::allocator_traits<std::allocator<T>>::construct(
            malloc_, dat_ + i, other[i]
        );
    }
}

template <typename T>
List<T>::List(List&& other) noexcept :
    size_( other.size_ ),
    capacity_( other.capacity_ ),
    dat_( other.dat_ )
{
    other.dat_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
}

template<typename T>
List<T>& List<T>::operator=( const List& other ){
    if( other != this ){
        // destroying current data
        for( int i = 0; i < size_; i++ ){
            std::allocator_traits<std::allocator<T>>::destroy(
                malloc_, dat_ + i
            );
        }
        malloc_.deallocate( dat_, capacity_ ); 

        // copying resources
        size_ = other.size_;
        capacity_ = other.capacity_;
        dat_ = malloc_.allocate( capacity_ );
        for( int i = 0; i < size_; i++ ){
            std::allocator_traits<std::allocator<T>>::construct(
                malloc_, dat_ + i, other[i] 
            );
        }
    }
    return *this;
}

template <typename T>
List<T>& List<T>::operator=( List&& other ) noexcept {
    if( other != this ){
        // destroying current data
        for( int i = 0; i < size_; i++ ){
            std::allocator_traits<std::allocator<T>>::destroy(
                malloc_, dat_ + i
            );
        }
        malloc_.deallocate( dat_, capacity_ ); 

        // stealing other data
        dat_ = other.dat_;
        size_ = other.size_;
        capacity_ = other.capacity_;

        // clearing other data
        other.dat_ = nullptr;
        other.size_ = 0;
        other.capacity_ = 0;
    }
    return *this;
}

template<typename T>
List<T>::~List(){ 
    for( int i = 0; i < size_; i++ ){
        std::allocator_traits<std::allocator<T>>::destroy(
            malloc_, dat_ + i
        );
    }
    malloc_.deallocate( dat_, capacity_ ); 
}

//
// Methods
//

template<typename T>
void List<T>::resize(){
    
    // case of no  capacity
    if( capacity_ == 0 ){
        capacity_ = 8;
        dat_ = malloc_.allocate( capacity_ );
        return;
    }

    T* newArr = malloc_.allocate( capacity_ << 1 );
    for( int i = 0; i < size_; i++ ){
        std::allocator_traits<std::allocator<T>>::construct(
            malloc_, newArr + i, std::move(dat_[i])
        );
        std::allocator_traits<std::allocator<T>>::destroy(
            malloc_, dat_ + i
        );
    }
    malloc_.deallocate( dat_, capacity_ );
    dat_ = newArr;
    capacity_ <<= 1;
}

template<typename T>
void List<T>::append(T item){
    if( size_ == capacity_ ) resize();
    std::allocator_traits<std::allocator<T>>::construct(
        malloc_, dat_ + size_, item
    );
    ++size_;
}

template<typename T>
void List<T>::preprend(T item){
    if( size_ == capacity_ ) resize();
    
    if( isEmpty() ){
        std::allocator_traits<std::allocator<T>>::construct(
            malloc_, dat_, item
        );
        ++size_;
        return;
    }

    std::allocator_traits<std::allocator<T>>::construct(
        malloc_, dat_ + size_, std::move(dat_[size_ - 1])
    );
    for( std::size_t i = size_ - 1; i > 0; --i){
        dat_[i] = std::move(dat_[i-1]);
    }
    *dat_ = item;
    ++size_;
}

template<typename T>
void List<T>::put(T item, std::size_t index){
    if( index > size_ ) return;
    if( size_ == capacity_ ) resize();

    if( isEmpty() ){
        std::allocator_traits<std::allocator<T>>::construct(
            malloc_, dat_, item
        );
        ++size;
        return;
    }

    std::allocator_traits<std::allocator<T>>::construct(
        malloc_, dat_ + size_, std::move(dat_[size_ - 1 ])
    );
    for( std::size_t i = size_ - 1; i > index; --i){
        dat_[i] = std::move(dat_[i - 1]);
    }
    *(dat_ + index) = item;
    ++size_;
}

template<typename T>
T List<T>::pop() {
    if( isEmpty() ) throw new std::out_of_range("Cannot pop an empty list");

    --size_;
    T val = std::move(dat_[size_]);
    std::allocator_traits<std::allocator<T>>::destroy(
        malloc_, dat_ + size_
    );
    return val;
}

template<typename T>
T List<T>::pop(std::size_t index){
    if( isEmpty() ) throw new 
        std::out_of_range("Cannot pop from empty list");
    if( index >= size_ ) throw new 
        std::out_of_range(std::format("Index {} out of range for size {}", index, size_) );

    --size_;
    T val = std::move(dat_[index]);
    for( int i = index; i < size_; ++i ){
        dat_[i] = std::move(dat_[i + 1]);
    }
    std::allocator_traits<std::allocator<T>>::destroy(
        malloc_, dat_ + size_
    );
    return val;
}

template<typename T>
T& List<T>::operator[](std::size_t index){ 
    if( index > size_ ) throw new std::out_of_range(
        std::format("Index {} out of range for size {}", index, size_)
    );
    return *(dat_ + index); 
}


template<typename T>
const T& List<T>::operator[](std::size_t index) const {
    if( index > size_ ) throw new std::out_of_range(
        std::format("Index {} out of range for size {}", index, size_)
    );
    return *(dat_ + index);
}

template<typename T>
const T& List<T>::at(std::size_t index) const { 
    if( index > size_ - 1 ) throw new std::out_of_range(
        std::format("Index {} out of range for size {}", index, size_)
    );
    return *(dat_ + index); 
}

template <typename T>
List<T> List<T>::subArray(size_t start, size_t end) {
    if( end < start ) return List(0);
    if( end == start ) return List();

    return subArray( Iterator{dat_ + start}, Iterator{dat_ + end} );
}

template <typename T>
List<T> List<T>::subArray(T* start, T* end) {
    if( end < start ) return List(0);
    if( end == start ) return List();

    return subArray( Iterator{start}, Iterator{end} );
}

template <typename T>
List<T> List<T>::subArray( Iterator start, Iterator end ) {
    if( end < start ) return List(0);
    if( end == start ) return List();

    List result( end - start );
    while( start < end ){
        result.append( *start );
        start++;
    }

    return result;

}

template<typename T>
std::size_t List<T>::size() const {
    return size_;
}

template<typename T>
std::string List<T>::toString() const {
    if( size_ == 0 ) return capacity_ > 0 ? "Empty" : "No capacity";
    std::ostringstream output;
    output << "[ ";
    output << *dat_;
    for( int i = 1; i < size_; i++){
        output << ", ";
        output << dat_[i];
    }
    output << " ]";
    return output.str();
}

template<typename T>
std::ostream& operator<<(std::ostream& os, const List<T>& L ){
    os << L.toString();
    return os;
}

template<typename T>
bool List<T>::isEmpty() const {
    return size_ == 0;
}

template<typename T>
List<T>::operator bool() const {
    return isEmpty();
}

//
// Iterator
// 

template<typename T>
List<T>::Iterator& List<T>::Iterator::operator++() {
    ++m_ptr;
    return *this;
}

template<typename T>
List<T>::Iterator List<T>::Iterator::operator++(int) {
    Iterator tmp = *this;
    ++m_ptr;
    return tmp;
}

template<typename T>
List<T>::Iterator& List<T>::Iterator::operator--() {
    --m_ptr;
    return *this;
}

template<typename T>
List<T>::Iterator List<T>::Iterator::operator--(int) {
    Iterator tmp = *this;
    --m_ptr;
    return tmp;
}

template<typename T>
List<T>::Iterator& List<T>::Iterator::operator+=( difference_type n ) {
    m_ptr += n; 
    return *this;
}

template<typename T>
List<T>::Iterator& List<T>::Iterator::operator-=( difference_type n ) {
    m_ptr -= n;
    return *this;
}

template<typename T>
List<T>::Iterator List<T>::begin() {
    return List<T>::Iterator{dat_};
}

template<typename T>
List<T>::Iterator List<T>::end() {
    return List<T>::Iterator{dat_ + size_};
}