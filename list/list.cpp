
namespace lasd {

/* ************************************************************************** */

template <typename Data>
List<Data>::Node::Node(const Data & data) {
    element = data;
}

template <typename Data>
List<Data>::Node::Node(Data && data) noexcept {
    std::swap(element, data);
}

/* ********************************************************************** */

template <typename Data>
List<Data>::Node::Node(const List<Data>::Node & node) {
    element = node.element;
}

template <typename Data>
List<Data>::Node::Node(List<Data>::Node && node) noexcept {
    std::swap(element, node.element);
    std::swap(next, node.next);
};

/* ********************************************************************** */

template <typename Data>
bool List<Data>::Node::operator == (const List<Data>::Node & node) const noexcept {
    if (element != node.element)
        return false;

    if (next != nullptr && node.next != nullptr)
        return *(next) == *(node.next);

    return next == node.next;
}

/* ************************************************************************** */

template <typename Data>
List<Data>::List(const TraversableContainer<Data> & container) {
    container.Traverse(
        [this] (const Data & data) {
            InsertAtBack(data);
        }
    );
}

template <typename Data>
List<Data>::List(MappableContainer<Data> && container) noexcept {
    container.Map(
        [this] (Data & data) {
            InsertAtBack(std::move(data));
        }
    );
}

/* ********************************************************************** */

template <typename Data>
List<Data>::List(const List<Data> & list) {
    list.PreOrderTraverse(
        [this] (const Data & data) {
            InsertAtBack(data);
        }
    );
}

template <typename Data>
List<Data>::List(List<Data> && list) noexcept {
    std::swap(size, list.size);
    std::swap(head, list.head);
    std::swap(tail, list.tail);
}

/* ********************************************************************** */

template <typename Data>
List<Data> & List<Data>::operator = (const List<Data> & list) {
    if (this == &list)
        return *this;

    if (list.Empty()) {
        Clear();

        return *this;
    }

    Node *node = head;
    Node *listNode = list.head;

    while (node != nullptr && listNode != nullptr) {
        node -> element = listNode -> element;

        node = node -> next;
        listNode = listNode -> next;
    }

    while (size < list.size) {
        InsertAtBack(listNode -> element);

        listNode = listNode -> next;
    }

    while (size > list.size) {
        RemoveFromBack();
    }

    return *this;
}

template <typename Data>
List<Data> & List<Data>::operator = (List<Data> && list) noexcept {
    if (this == &list)
        return *this;

    std::swap(size, list.size);
    std::swap(head, list.head);
    std::swap(tail, list.tail);

    return *this;
}

/* ********************************************************************** */

template <typename Data>
inline bool List<Data>::operator == (const List<Data> & list) const noexcept {
    if (size != list.size)
        return false;

    if (head != nullptr && list.head != nullptr)
        return *(head) == *(list.head);

    return head == list.head;
}

/* ********************************************************************** */

template <typename Data>
void List<Data>::InsertAtFront(const Data & data) {
    Node * node = new Node(data);

    node -> next = head;
    head = node;

    if (this -> Empty())
        tail = node;
    
    size++;
}

template <typename Data>
void List<Data>::InsertAtFront(Data && data) {
    Node * node = new Node(std::move(data));

    node -> next = head;
    head = node;

    if (this -> Empty())
        tail = node;
    
    size++;
}

template <typename Data>
void List<Data>::RemoveFromFront() {
    if (this -> Empty())
        throw std::length_error("Empty Data Structure");

    Node *node = head;

    if (size == 1)
        head = tail = nullptr;
    else
        head = head -> next;
    
    size--;

    node -> next = nullptr;
    delete node;
}

template <typename Data>
Data List<Data>::FrontNRemove() {
    if (this -> Empty())
        throw std::length_error("Empty Data Structure");

    Data data = std::move(head -> element);

    RemoveFromFront();

    return data;
}

/* ********************************************************************** */

template <typename Data>
void List<Data>::InsertAtBack(const Data & data) {
    Node * node = new Node(data);

    if (this -> Empty())
        head = node;
    else
        tail -> next = node;
    
    tail = node;
    
    size++;
}

template <typename Data>
void List<Data>::InsertAtBack(Data && data) {
    Node * node = new Node(std::move(data));

    if (this -> Empty())
        head = node;
    else
        tail -> next = node;
    
    tail = node;
    
    size++;
}

template <typename Data>
void List<Data>::RemoveFromBack() {
    if (this -> Empty())
        throw std::length_error("Empty Data Structure");

    Node *node = tail;

    if (size == 1)
        head = tail = nullptr;
    else {
        tail = head;

        while (tail -> next != node)
            tail = tail -> next;

        tail -> next = nullptr;
    }
    
    size--;

    delete node;
}

template <typename Data>
Data List<Data>::BackNRemove() {
    if (this -> Empty())
        throw std::length_error("Empty Data Structure");

    Data data = std::move(tail -> element);

    RemoveFromBack();

    return data;
}

/* ********************************************************************** */

template <typename Data>
Data & List<Data>::operator[](const unsigned long index) {
    if (index >= size)
        throw std::out_of_range("Invalid Index");

    Node *node = head;

    for (unsigned long j = 0; j < index; j++)
        node = node -> next;

    return node -> element;
}

template <typename Data>
inline Data & List<Data>::Front() {
    if (this -> Empty())
        throw std::length_error("Empty Data Structure");

    return head -> element;
}

template <typename Data>
inline Data & List<Data>::Back() {
    if (this -> Empty())
        throw std::length_error("Empty Data Structure");

    return tail -> element;
}

/* ********************************************************************** */

template <typename Data>
const Data & List<Data>::operator[](const unsigned long index) const {
    if (index >= size)
        throw std::out_of_range("Invalid Index");

    Node *node = head;

    for (unsigned long j = 0; j < index; j++)
        node = node -> next;

    return node -> element;
}

template <typename Data>
inline const Data & List<Data>::Front() const {
    if (this -> Empty())
        throw std::length_error("Empty Data Structure");

    return head -> element;
}

template <typename Data>
inline const Data & List<Data>::Back() const {
    if (this -> Empty())
        throw std::length_error("Empty Data Structure");

    return tail -> element;
}

/* ********************************************************************** */

template <typename Data>
inline void List<Data>::PreOrderMap(MapFun mapFunction) {
    Node *node = head;

    while (node != nullptr) {
        mapFunction(node -> element);

        node = node -> next;
    }
}

template <typename Data>
void List<Data>::PostOrderMapRecursive(MapFun mapFunction, List<Data>::Node * node) {
    if (node == nullptr)
        return;

    PostOrderMap(mapFunction, node -> next);
    mapFunction(node -> element);
}

/* ********************************************************************** */

template <typename Data>
inline void List<Data>::PreOrderTraverse(TraverseFun traverseFunction) const {
    Node *node = head;

    while (node != nullptr) {
        traverseFunction(node -> element);

        node = node -> next;
    }
}

template <typename Data>
void List<Data>::PostOrderTraverseRecursive(TraverseFun traverseFunction, const List<Data>::Node * node) const {
    if (node == nullptr)
        return;

    PostOrderTraverse(traverseFunction, node -> next);
    traverseFunction(node -> element);
}

/* ********************************************************************** */

template <typename Data>
inline void List<Data>::Clear() {
    delete head;
    head = tail = nullptr;
    size = 0;
}

/* ********************************************************************** */

}
