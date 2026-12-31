
namespace lasd {

/* ************************************************************************** */

template <typename Data>
SetVec<Data>::SetVec(const TraversableContainer<Data> & container) : SetVec<Data>() {
    container.Traverse(
        [this] (const Data & element) {
            Insert(element);
        }
    );
}

template <typename Data>
SetVec<Data>::SetVec(MappableContainer<Data> && container) noexcept : SetVec<Data>() {
    container.Map(
        [this] (Data & element) {
            Insert(std::move(element));
        }
    );
}

/* ************************************************************************** */

template <typename Data>
SetVec<Data> & SetVec<Data>::operator = (const SetVec & setVec) {
    if (this == &setVec)
        return *this;

    SetVec<Data> temp(setVec);
    std::swap(*this, temp);

    return *this;
}

template <typename Data>
SetVec<Data> & SetVec<Data>::operator = (SetVec && setVec) noexcept {
    if (this == &setVec)
        return *this;

    std::swap(size, setVec.size);
    std::swap(capacity, setVec.capacity);
    std::swap(Elements, setVec.Elements);
    std::swap(head, setVec.head);

    return *this;
}

/* ************************************************************************** */

template <typename Data>
bool SetVec<Data>::operator == (const SetVec & setVec) const noexcept {
    if (size != setVec.size)
        return false;
    
    for (unsigned long index = 0; index < size; index++)
        if (operator[](index) != setVec.operator[](index))
            return false;
    
    return true;
}

/* ************************************************************************** */

template <typename Data>
inline const Data & SetVec<Data>::Min() const {
    if (this -> Empty())
        throw std::length_error("Empty Data Structure");

    return operator[](0);
}

template <typename Data>
Data SetVec<Data>::MinNRemove() {
    if (this -> Empty())
        throw std::length_error("Empty Data Structure");

    Data element = std::move(Elements[setIndex(0)]);
    
    RemoveMin();

    return element;
}

template <typename Data>
void SetVec<Data>::RemoveMin() {
    if (this -> Empty())
        throw std::length_error("Empty Data Structure");

    incrementHead();
    
    size--;
}

template <typename Data>
inline const Data & SetVec<Data>::Max() const {
    if (this -> Empty())
        throw std::length_error("Empty Data Structure");

    return operator[](size - 1);
}

template <typename Data>
Data SetVec<Data>::MaxNRemove() {
    if (this -> Empty())
        throw std::length_error("Empty Data Structure");

    Data element = std::move(Elements[setIndex(size - 1)]);

    RemoveMax();

    return element;
}

template <typename Data>
void SetVec<Data>::RemoveMax() {
    if (this -> Empty())
        throw std::length_error("Empty Data Structure");

    size--;
}

/* ************************************************************************** */

template <typename Data>
const Data & SetVec<Data>::Predecessor(const Data & element) const {
    if (this -> Empty())
        throw std::length_error("Predecessor not Found");

    const unsigned long index = BinarySearch(element);

    if (index == head)
        throw std::length_error("Predecessor not Found");
    
    return operator[](index - 1);
}

template <typename Data>
Data SetVec<Data>::PredecessorNRemove(const Data & element) {
    if (this -> Empty())
        throw std::length_error("Predecessor not Found");

    const unsigned long index = BinarySearch(element);

    if (index == head)
        throw std::length_error("Predecessor not Found");

    Data predecessor = std::move(Elements[setIndex(index - 1)]);
    
    Remove(index - 1);

    return predecessor;
}

template <typename Data>
void SetVec<Data>::RemovePredecessor(const Data & element) {
    if (this -> Empty())
        throw std::length_error("Predecessor not Found");

    const unsigned long index = BinarySearch(element);

    if (index == head)
        throw std::length_error("Predecessor not Found");

    Remove(index - 1);
}

template <typename Data>
const Data & SetVec<Data>::Successor(const Data & element) const {
    if (this -> Empty())
        throw std::length_error("Successor not Found");

    const unsigned long index = BinarySearch(element);

    if (index == size)
        throw std::length_error("Successor not Found");

    if (index == size - 1 && operator[](index) == element)
        throw std::length_error("Successor not Found");

    return (operator[](index) == element) ? operator[](index + 1) : operator[](index);
}

template <typename Data>
Data SetVec<Data>::SuccessorNRemove(const Data & element) {
    if (this -> Empty())
        throw std::length_error("Successor not Found");

    const unsigned long index = BinarySearch(element);

    if (index == size)
        throw std::length_error("Successor not Found");

    if (index == size - 1 && operator[](index) == element)
        throw std::length_error("Successor not Found");

    const unsigned long successorIndex = (operator[](index) == element) ? index + 1 : index;

    Data successor = std::move(Elements[set(successorIndex)]);

    Remove(successorIndex);

    return successor;
}

template <typename Data>
void SetVec<Data>::RemoveSuccessor(const Data & element) {
    if (this -> Empty())
        throw std::length_error("Successor not Found");

    const unsigned long index = BinarySearch(element);

    if (index == size)
        throw std::length_error("Successor not Found");

    if (index == size - 1 && operator[](index) == element)
        throw std::length_error("Successor not Found");

    const unsigned long successorIndex = (operator[](index) == element) ? index + 1 : index;

    Remove(successorIndex);
}

/* ************************************************************************** */

template<typename Data>
bool SetVec<Data>::Insert(const Data & element){
    unsigned long index = BinarySearch(element);

    if (index == size)
        return false;

    if (operator[](index) == element)
        return false;
    
    if (size == capacity)
        Resize(capacity << 1);

    if (index == 0)
        InsertAtBack(element);

    else if (index == size - 1)
        InsertAtFront(element);

    else
        Insert(index, element);

    size++;
    
    return true;
}

template<typename Data>
bool SetVec<Data>::Insert(Data && element){
    unsigned long index = BinarySearch(element);

    if (index == size)
        return false;

    if (operator[](index) == element)
        return false;
    
    if (size == capacity)
        Resize(capacity << 1);

    if (index == 0)
        InsertAtBack(std::move(element));

    else if (index == size - 1)
        InsertAtFront(std::move(element));

    else
        Insert(index, std::move(element));

    size++;
    
    return true;
}

template <typename Data>
bool SetVec<Data>::Remove(const Data & element) noexcept {
    if (this -> Empty())
        return false;
    
    unsigned long index = BinarySearch(element);

    if (index == size)
        return false;

    if (operator[](index) != element)
        return false;

    Remove(index);

    if (size <= (capacity >> 2) && (capacity >> 1) >= 16)
        Resize(capacity >> 1);

    return true;
}

/* ************************************************************************** */

template <typename Data>
const Data & SetVec<Data>::operator[](const unsigned long index) const {
    if (index >= size)
        throw std::out_of_range("Invalid Index");

    return Elements[setIndex(index)];
}

/* ************************************************************************** */

template<typename Data>
bool SetVec<Data>::Exists(const Data & element) const noexcept{
    unsigned long index = BinarySearch(element);

    return index != size && operator[](index) == element;
}

/* ************************************************************************** */

template <typename Data>
inline void SetVec<Data>::Clear() {
    if (capacity != 16) {
        delete[] Elements;
        capacity = 16;
        Elements = new Data[capacity] {};
    }

    head = size = 0;
}

/* ************************************************************************** */

template <typename Data>
SetVec<Data>::SetVec(const unsigned long capacity) {
    this -> capacity = capacity;
    
    Elements = new Data[this -> capacity] {};
}

/* ************************************************************************** */

template <typename Data>
void SetVec<Data>::Resize(const unsigned long capacity) {
    SetVec<Data> temp(capacity);

    for (unsigned long index = 0; index < size; index++)
        std::swap(Elements[setIndex(index)], temp.Elements[setIndex(index)]);

    std::swap(Elements, temp.Elements);

    this -> capacity = capacity;
}

/* ************************************************************************** */

template <typename Data>
inline void SetVec<Data>::InsertAtBack(const Data & element) noexcept {
    decrementHead();

    Elements[setIndex(0)] = element;
}

template <typename Data>
inline void SetVec<Data>::InsertAtBack(const Data && element) noexcept {
    decrementHead();

    Elements[setIndex(0)] = std::move(element);
}

template <typename Data>
inline void SetVec<Data>::InsertAtFront(const Data & element) noexcept {
    Elements[setIndex(size)] = element;
}

template <typename Data>
inline void SetVec<Data>::InsertAtFront(const Data && element) noexcept {
    Elements[setIndex(size)] = std::move(element);
}

/* ************************************************************************** */

template <typename Data>
inline void SetVec<Data>::Insert(const unsigned long index, const Data & element) noexcept {
    if (index > (size >> 1)) 
        RightShift(index + 1, size - 1);
    
    else {
        decrementHead();

        LeftShift(1, index);    
    }
    
    Elements[setIndex(index)] = element;
}

template <typename Data>
inline void SetVec<Data>::Insert(const unsigned long index, const Data && element) noexcept {
    if (index > (size >> 1)) 
        RightShift(index + 1, size - 1);
    
    else {
        decrementHead();

        LeftShift(1, index);    
    }

    Elements[setIndex(index)] = std::move(element);
}

/* ************************************************************************** */

template <typename Data>
void Remove(const unsigned long index) noexcept {
    if (index == 0)
        incrementHead();

    else if (index > (size >> 1))
        LeftShift(index + 1, size - 1);

    else {
        RightShift(0, index - 1);

        incrementHead();
    }

    size--;
}

/* ************************************************************************** */

template <typename Data>
inline void SetVec<Data>::LeftShift(const unsigned long start, const unsigned long end) noexcept {
    for (unsigned long index = start; index <= end; index++)
        std::swap(Elements[setIndex(index)], Elements[setIndex(index - 1)]);
}

template <typename Data>
inline void SetVec<Data>::RightShift(const unsigned long start, const unsigned long end) noexcept {
    for (unsigned long index = end; index > start; index--)
        std::swap(Elements[setIndex(index)], Elements[setIndex(index - 1)]);
}

/* ************************************************************************** */

template <typename Data>
const unsigned long SetVec<Data>::BinarySearchRecursive(const Data & element, const unsigned long left, const unsigned long right) const noexcept {
   
    if (left > right)
        return left;

    const unsigned long mid = left + (right - left) / 2;

    if (operator[](mid) == element)
        return mid;

    if (operator[](mid) < element)
        return BinarySearchRecursive(element, mid + 1, right);

    if (mid == 0)
        return size;

    return BinarySearchRecursive(element, left, mid - 1);
}

/* ************************************************************************** */

}
