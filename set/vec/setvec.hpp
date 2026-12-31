
#ifndef SETVEC_HPP
#define SETVEC_HPP

/* ************************************************************************** */

#include "../set.hpp"
#include "../../vector/vector.hpp"

/* ************************************************************************** */

namespace lasd {

/* ************************************************************************** */

template <typename Data>
class SetVec: virtual public Set<Data>, virtual protected Vector<Data> {
    // Must extend Set<Data>,
    //             Vector<Data>

    private:

        // ...

    protected:

        using Container::size;

        unsigned long capacity = 16;
        unsigned long head = 0;

    public:

        // Default constructor
        // SetVec() specifiers;
        SetVec() : SetVec<Data>(16) {}

        /* ************************************************************************ */

        // Specific constructors
        // SetVec(argument) specifiers; // A set obtained from a TraversableContainer
        SetVec(const TraversableContainer<Data> &);
        // SetVec(argument) specifiers; // A set obtained from a MappableContainer
        SetVec(MappableContainer<Data> &&) noexcept;

        /* ************************************************************************ */

        // Copy constructor
        // SetVec(argument) specifiers;
        SetVec(const SetVec & setVec) : Vector<Data>(setVec), capacity(setVec.capacity), head(setVec.head) {};

        // Move constructor
        // SetVec(argument) specifiers;
        SetVec(SetVec && setVec) noexcept : Vector<Data>(std::move(setVec)), capacity(std::move(setVec.capacity)), head(std::move(setVec.head)) {};

        /* ************************************************************************ */

        // Destructor
        // ~SetVec() specifiers;
        virtual ~SetVec() = default;

        /* ************************************************************************ */

        // Copy assignment
        // type operator=(argument) specifiers;
        SetVec & operator = (const SetVec &);

        // Move assignment
        // type operator=(argument) specifiers;
        SetVec & operator = (SetVec &&) noexcept;

        /* ************************************************************************ */

        // Comparison operators
        // type operator==(argument) specifiers;
        // type operator!=(argument) specifiers;
        bool operator == (const SetVec &) const noexcept;
        inline bool operator != (const SetVec & setVec) const noexcept { return !( *(this) == setVec); }

        /* ************************************************************************ */

        // Specific member functions (inherited from OrderedDictionaryContainer)

        // type Min(argument) specifiers; // Override OrderedDictionaryContainer member (concrete function must throw std::length_error when empty)
        inline const Data & Min() const override;
        // type MinNRemove(argument) specifiers; // Override OrderedDictionaryContainer member (concrete function must throw std::length_error when empty)
        Data MinNRemove() override;
        // type RemoveMin(argument) specifiers; // Override OrderedDictionaryContainer member (concrete function must throw std::length_error when empty)
        void RemoveMin() override;

        // type Max(argument) specifiers; // Override OrderedDictionaryContainer member (concrete function must throw std::length_error when empty)
        inline const Data & Max() const override;
        // type MaxNRemove(argument) specifiers; // Override OrderedDictionaryContainer member (concrete function must throw std::length_error when empty)
        Data MaxNRemove() override;
        // type RemoveMax(argument) specifiers; // Override OrderedDictionaryContainer member (concrete function must throw std::length_error when empty)
        void RemoveMax() override;

        // type Predecessor(argument) specifiers; // Override OrderedDictionaryContainer member (concrete function must throw std::length_error when not found)
        const Data & Predecessor(const Data &) const override;
        // type PredecessorNRemove(argument) specifiers; // Override OrderedDictionaryContainer member (concrete function must throw std::length_error when not found)
        Data PredecessorNRemove(const Data &) override;
        // type RemovePredecessor(argument) specifiers; // Override OrderedDictionaryContainer member (concrete function must throw std::length_error when not found)
        void RemovePredecessor(const Data &) override;

        // type Successor(argument) specifiers; // Override OrderedDictionaryContainer member (concrete function must throw std::length_error when not found)
        const Data & Successor(const Data &) const override;
        // type SuccessorNRemove(argument) specifiers; // Override OrderedDictionaryContainer member (concrete function must throw std::length_error when not found)
        Data SuccessorNRemove(const Data &) override;
        // type RemoveSuccessor(argument) specifiers; // Override OrderedDictionaryContainer member (concrete function must throw std::length_error when not found)
        void RemoveSuccessor(const Data &) override;

        /* ************************************************************************ */

        // Specific member functions (inherited from DictionaryContainer)

        // type Insert(argument) specifiers; // Override DictionaryContainer member (copy of the value)
        bool Insert(const Data &) override;
        // type Insert(argument) specifiers; // Override DictionaryContainer member (move of the value)
        bool Insert(Data &&) override;
        // type Remove(argument) specifiers; // Override DictionaryContainer member
        bool Remove(const Data &) noexcept override;

        /* ************************************************************************ */

        // Specific member functions (inherited from LinearContainer)

        // type operator[](argument) specifiers; // Override LinearContainer member (must throw std::out_of_range when out of range)
        const Data & operator[](const unsigned long) const override;

        /* ************************************************************************** */

        // Specific member function (inherited from TestableContainer)

        // type Exists(argument) specifiers; // Override TestableContainer member
        bool Exists(const Data &) const noexcept override;

        /* ************************************************************************ */

        // Specific member function (inherited from ClearableContainer)

        // type Clear() specifiers; // Override ClearableContainer member
        inline void Clear() override;

    protected:

        // Auxiliary functions, if necessary!

        SetVec(const unsigned long);

        /* ************************************************************************ */
        
        void Resize(const unsigned long) override;
        
        /* ************************************************************************ */
        
        inline void InsertAtBack(const Data &) noexcept;
        
        inline void InsertAtBack(const Data &&) noexcept;
        
        inline void InsertAtFront(const Data &&) noexcept;

        inline void InsertAtFront(const Data &) noexcept;

        /* ************************************************************************** */

        inline void Insert(const unsigned long, const Data &) noexcept;
        
        inline void Insert(const unsigned long, const Data &&) noexcept;

        /* ************************************************************************** */

        void Remove(const unsigned long) noexcept;

        /* ************************************************************************** */

        inline void LeftShift(const unsigned long, const unsigned long) noexcept;

        inline void RightShift(const unsigned long, const unsigned long) noexcept;

        /* ************************************************************************ */

        inline const unsigned long BinarySearch(const Data & element) const noexcept { return BinarySearchRecursive(element, 0, size - 1); };

        const unsigned long BinarySearchRecursive(const Data &, const unsigned long, const unsigned long) const noexcept;

        /* ************************************************************************ */
        
        inline const unsigned long setIndex(const unsigned long index) const noexcept { return (head + index) % capacity; }
        
        inline void incrementHead() noexcept { (head == capacity - 1) ? head = 0 : head++; }
        
        inline void decrementHead() noexcept { (head == 0) ? head = capacity - 1 : head--; }    
    
};

/* ************************************************************************** */

}

#include "setvec.cpp"

#endif
