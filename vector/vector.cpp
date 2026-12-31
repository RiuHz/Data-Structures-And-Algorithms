
namespace lasd {

/* ************************************************************************** */

template <typename Data>
Vector<Data>::Vector(const unsigned long & newSize) {
    size = newSize;
    Elements = new Data[size] {};
}

template <typename Data>
Vector<Data>::Vector(const TraversableContainer<Data> & container) : Vector<Data>(container.Size()) {
    unsigned long index = 0;

    container.Traverse(
        [this, &index] (const Data & data) {
            Elements[index++] = data;
        }
    );
}

template <typename Data>
Vector<Data>::Vector(MappableContainer<Data> && container) : Vector<Data>(container.Size()) {
    unsigned long index = 0;

    container.Map(
        [this, &index] (Data & data) {
            Elements[index++] = std::move(data);
        }
    );
}

/* ************************************************************************** */

template <typename Data>
Vector<Data>::Vector(const Vector<Data> & vector) {
    size = vector.size;
    Elements = new Data[size] {};
    std::copy(vector.Elements, vector.Elements + size, Elements);
}

template <typename Data>
Vector<Data>::Vector(Vector<Data> && vector) noexcept {
    std::swap(size, vector.size);
    std::swap(Elements, vector.Elements);
}

/* ************************************************************************** */

template <typename Data>
Vector<Data> & Vector<Data>::operator = (const Vector<Data> & vector) {
    Vector<Data> temp(vector);
    std::swap(*this, temp);

    return *this;
}

template <typename Data>
Vector<Data> & Vector<Data>::operator = (Vector<Data> && vector) noexcept {
    std::swap(size, vector.size);
    std::swap(Elements, vector.Elements);
    
    return *this;
}

/* ************************************************************************** */

template <typename Data>
bool Vector<Data>::operator == (const Vector<Data> & vector) const noexcept {
    if (size != vector.size)
        return false;

    for (unsigned long index = 0; index < size; index++)
        if (Elements[index] != vector.Elements[index])
            return false;

    return true;
}

/* ************************************************************************** */

template <typename Data>
inline Data & Vector<Data>::operator[](const unsigned long index) {
    if (index >= size)
        throw std::out_of_range("Invalid Index");

    return Elements[index];
}

template <typename Data>
inline Data & Vector<Data>::Front() {
    if (this -> Empty())
        throw std::length_error("Empty Data Structure");

    return Elements[0];
}

template <typename Data>
inline Data & Vector<Data>::Back() {
    if (this -> Empty())
        throw std::length_error("Empty Data Structure");

    return Elements[size - 1];
}

/* ************************************************************************** */

template <typename Data>
inline const Data & Vector<Data>::operator[](const unsigned long index) const {
    if (index >= size)
        throw std::out_of_range("Invalid Index");

    return Elements[index];
}

template <typename Data>
inline const Data & Vector<Data>::Front() const {
    if (this -> Empty())
        throw std::length_error("Empty Data Structure");

    return Elements[0];
}

template <typename Data>
inline const Data & Vector<Data>::Back() const {
    if (this -> Empty())
        throw std::length_error("Empty Data Structure");

    return Elements[size - 1];
}

/* ************************************************************************** */

template <typename Data>
void Vector<Data>::Resize(const unsigned long size) {
    if (size == 0) {
        Clear();

        return;
    }
    
    if (this -> size == size)
        return;
    
    Vector<Data> temp(size);

    unsigned long minSize = std::min(this -> size, size);

    for (unsigned long index = 0; index < minSize; index++)
        temp[index] = std::move(Elements[index]);

    std::swap(*this, temp);
}

template <typename Data>
inline void Vector<Data>::Clear() {
    size = 0;
    delete[] Elements;
    Elements = nullptr;
}

/* ************************************************************************** */

template <typename Data>
SortableVector<Data> & SortableVector<Data>::operator = (const SortableVector & vector) {
    Vector<Data>::operator = (vector);

    return *this;
}

template <typename Data>
SortableVector<Data> & SortableVector<Data>::operator = (SortableVector && vector) noexcept {
    Vector<Data>::operator = (std::move(vector));

    return *this;
}

/* ************************************************************************** */

}
