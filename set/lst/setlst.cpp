
namespace lasd {

/* ************************************************************************** */

template <typename Data>
SetLst<Data>::SetLst(const TraversableContainer<Data> & container) {
    container.Traverse(
        [this] (const Data & element) {
            Insert(element);
        }
    );
}

template <typename Data>
SetLst<Data>::SetLst(MappableContainer<Data> && container) noexcept {
    container.Map(
        [this] (Data & element) {
            Insert(std::move(element));
        }
    );
}

/* ************************************************************************** */

template <typename Data>
SetLst<Data> & SetLst<Data>::operator = (const SetLst & setList) {
    List<Data>::operator = (setList);

    return *this;
}

template <typename Data>
SetLst<Data> & SetLst<Data>::operator = (SetLst && setList) noexcept {
    List<Data>::operator = (std::move(setList));

    return *this;
}

/* ************************************************************************** */

template <typename Data>
const Data & SetLst<Data>::Predecessor(const Data & element) const {
    if (this -> Empty())
        throw std::length_error("Predecessor not Found");

    Node ** predecessor = SearchPredecessor(element);

    return (*predecessor) -> element;
}

template <typename Data>
Data SetLst<Data>::PredecessorNRemove(const Data & element) {
    if (this -> Empty())
        throw std::length_error("Predecessor not Found");

    Node ** predecessor = SearchPredecessor(element);
    
    Data data = (*predecessor) -> element;

    Remove(predecessor);
    
    return data;
}

template <typename Data>
void SetLst<Data>::RemovePredecessor(const Data & element) {
    if (this -> Empty())
        throw std::length_error("Predecessor not Found");

    Node ** predecessor = SearchPredecessor(element);
    
    Remove(predecessor);
}

template <typename Data>
const Data & SetLst<Data>::Successor(const Data & element) const {
    if (this -> Empty())
        throw std::length_error("Successor not Found");

    Node ** node = SearchNode(element);

    if ( (*node) == nullptr )
        throw std::length_error("Successor not Found");

    if ( (*node) -> element == element && (*node) -> next == nullptr )
        throw std::length_error("Successor not Found");

    return ( (*node) -> element == element ) ? (*node) -> next -> element : (*node) -> element;
}

template <typename Data>
Data SetLst<Data>::SuccessorNRemove(const Data & element) {
    if (this -> Empty())
        throw std::length_error("Successor not Found");

    Node ** node = SearchNode(element);

    if ( (*node) == nullptr )
        throw std::length_error("Successor not Found");

    if ( (*node) -> element == element && (*node) -> next == nullptr )
        throw std::length_error("Successor not Found");
    

    if ( (*node) -> element == element ) {
        data = (*node) -> next -> element;

        Remove( &( (*node) -> next ) );
    }
    else {
        data = (*node) -> element;

        Remove(node);
    }

    return data;
}

template <typename Data>
void SetLst<Data>::RemoveSuccessor(const Data & element) {
    if (this -> Empty())
        throw std::length_error("Successor not Found");

    Node ** node = SearchNode(element);

    if ( (*node) == nullptr )
        throw std::length_error("Successor not Found");

    if ( (*node) -> element == element && (*node) -> next == nullptr )
        throw std::length_error("Successor not Found");

    if ( (*node) -> element == element )
        Remove( &( (*node) -> next ) );
    
        else
        Remove(node);
}

/* ************************************************************************** */

template <typename Data>
bool SetLst<Data>::Insert(const Data & element) {
    Node ** node = SearchNode(element);

    if ( (*node) == nullptr )
        List<Data>::InsertAtBack(element);

    else if ( (*node) -> element == element )
        return false;

    else if ( (*node) == head )
        List<Data>::InsertAtFront(element);

    else
        Insert(node, element);

    return true;
}

template <typename Data>
bool SetLst<Data>::Insert(Data && element) {
    Node ** node = SearchNode(element);

    if ( (*node) == nullptr )
        List<Data>::InsertAtBack(std::move(element));

    else if ( (*node) -> element == element )
        return false;

    else if ( (*node) == head )
        List<Data>::InsertAtFront(std::move(element));

    else
        Insert(node, std::move(element));

    return true;
}

template <typename Data>
bool SetLst<Data>::Remove(const Data & element) noexcept {
    if (this -> Empty())
        return false;
    
    Node ** node = SearchNode(element);

    if ( (*node) == nullptr )
        return false;

    if ( (*node) -> element != element )
        return false;

    if ( (*node) == head )
        List<Data>::RemoveFromFront();

    else if ( (*node) == tail )
        List<Data>::RemoveFromBack();

    else
        Remove(node);

    return true;
}

/* ************************************************************************** */

template <typename Data>
bool SetLst<Data>::Exists(const Data & element) const noexcept {
    if (this -> Empty())
        return false;

   Node ** node = SearchNode(element);

    if ( (*node) == nullptr )
        return false;

    if ( (*node) -> element != element )
        return false;

    return true;
}

/* ************************************************************************** */

template <typename Data>
inline void SetLst<Data>::Insert(Node ** node, const Data & element) {
    Node * temp = new Node(element);

    temp -> next = (*node);
    (*node) = temp;

    size++;
}

template <typename Data>
inline void SetLst<Data>::Insert(Node ** node, Data && element) {
    Node * temp = new Node(std::move(element));

    temp -> next = (*node);
    (*node) = temp;
    
    size++;
}

template <typename Data>
inline void SetLst<Data>::Remove(Node ** node) {
    Node * temp = (*node);

    (*node) = temp -> next;
    temp -> next = nullptr;

    delete temp;

    size--;
}

/* ************************************************************************** */

template <typename Data>
List<Data>::Node * const * SetLst<Data>::Reach(Node * const * start, const unsigned long steps) const noexcept {
    if ( (*node) == nullptr )
        return start;

    for (unsigned long i = 0; i < steps; i++)
        start = &( (*start) -> next );

    return start;
}

template <typename Data>
List<Data>::Node * const * SetLst<Data>::SearchNodeRecursive(Node * const * start, unsigned long size, const Data & element) const noexcept {
    if (size == 0)
        return start;

    Node * const * mid = Reach(start, size / 2);

    if ( (*mid) == nullptr )
        return mid;

    if ( (*mid) -> element == element )
        return mid;

    if ( (*mid) -> element < element )
        return SearchNodeRecursive(&( *(mid) -> next ), size - size / 2 - 1, element);

    return SearchNodeRecursive(start, size / 2, element)
}

/* ************************************************************************** */

template <typename Data>
List<Data>::Node * const * SetLst<Data>::SearchPredecessor(const Data & element) const {
    Node * const * node = SearchNode(element);

    if ( (*node) == head )
        throw std::length_error("Predecessore non trovato");

    Node * const * predecessor = &head;

    while ( &( (*predecessor) -> next ) != node )
        predecessor = &( (*predecessor) -> next );

    return predecessor;
}

/* ************************************************************************** */

}
