#ifndef SJTU_VECTOR_HPP
#define SJTU_VECTOR_HPP

#include "exceptions.hpp"

#include <climits>
#include <cstddef>

namespace sjtu
{
/**
 * a data container like std::vector
 * store data in a successive memory and support random access.
 */
template<typename T>
class vector
{
private:
    T *data_;
    size_t size_;
    size_t capacity_;
    
    void reallocate(size_t new_capacity) {
        T *new_data = static_cast<T*>(operator new(new_capacity * sizeof(T)));
        for (size_t i = 0; i < size_; ++i) {
            new (new_data + i) T(std::move(data_[i]));
            data_[i].~T();
        }
        operator delete(data_);
        data_ = new_data;
        capacity_ = new_capacity;
    }
    
    void ensure_capacity(size_t needed) {
        if (needed > capacity_) {
            size_t new_cap = capacity_ == 0 ? 1 : capacity_ * 2;
            while (new_cap < needed) new_cap *= 2;
            reallocate(new_cap);
        }
    }
    
public:
    /**
     * a type for actions of the elements of a vector, and you should write
     *   a class named const_iterator with same interfaces.
     */
    class const_iterator;
    class iterator
    {
    public:
        using difference_type = std::ptrdiff_t;
        using value_type = T;
        using pointer = T*;
        using reference = T&;
        using iterator_category = std::random_access_iterator_tag;

    private:
        T *ptr_;
        const vector *vec_;

    public:
        iterator(T *p = nullptr, const vector *v = nullptr) : ptr_(p), vec_(v) {}
        
        iterator operator+(const int &n) const
        {
            return iterator(ptr_ + n, vec_);
        }
        iterator operator-(const int &n) const
        {
            return iterator(ptr_ - n, vec_);
        }
        int operator-(const iterator &rhs) const
        {
            if (vec_ != rhs.vec_) throw invalid_iterator();
            return ptr_ - rhs.ptr_;
        }
        iterator& operator+=(const int &n)
        {
            ptr_ += n;
            return *this;
        }
        iterator& operator-=(const int &n)
        {
            ptr_ -= n;
            return *this;
        }
        iterator operator++(int)
        {
            iterator tmp = *this;
            ++ptr_;
            return tmp;
        }
        iterator& operator++()
        {
            ++ptr_;
            return *this;
        }
        iterator operator--(int)
        {
            iterator tmp = *this;
            --ptr_;
            return tmp;
        }
        iterator& operator--()
        {
            --ptr_;
            return *this;
        }
        T& operator*() const
        {
            return *ptr_;
        }
        T* operator->() const
        {
            return ptr_;
        }
        bool operator==(const iterator &rhs) const
        {
            return ptr_ == rhs.ptr_;
        }
        bool operator==(const const_iterator &rhs) const;
        bool operator!=(const iterator &rhs) const
        {
            return ptr_ != rhs.ptr_;
        }
        bool operator!=(const const_iterator &rhs) const;
    };
    
    class const_iterator
    {
    public:
        using difference_type = std::ptrdiff_t;
        using value_type = T;
        using pointer = const T*;
        using reference = const T&;
        using iterator_category = std::random_access_iterator_tag;

    private:
        const T *ptr_;
        const vector *vec_;

    public:
        const_iterator(const T *p = nullptr, const vector *v = nullptr) : ptr_(p), vec_(v) {}
        const_iterator(const iterator &it) : ptr_(it.ptr_), vec_(it.vec_) {}
        
        const_iterator operator+(const int &n) const
        {
            return const_iterator(ptr_ + n, vec_);
        }
        const_iterator operator-(const int &n) const
        {
            return const_iterator(ptr_ - n, vec_);
        }
        int operator-(const const_iterator &rhs) const
        {
            if (vec_ != rhs.vec_) throw invalid_iterator();
            return ptr_ - rhs.ptr_;
        }
        const_iterator& operator+=(const int &n)
        {
            ptr_ += n;
            return *this;
        }
        const_iterator& operator-=(const int &n)
        {
            ptr_ -= n;
            return *this;
        }
        const_iterator operator++(int)
        {
            const_iterator tmp = *this;
            ++ptr_;
            return tmp;
        }
        const_iterator& operator++()
        {
            ++ptr_;
            return *this;
        }
        const_iterator operator--(int)
        {
            const_iterator tmp = *this;
            --ptr_;
            return tmp;
        }
        const_iterator& operator--()
        {
            --ptr_;
            return *this;
        }
        const T& operator*() const
        {
            return *ptr_;
        }
        const T* operator->() const
        {
            return ptr_;
        }
        bool operator==(const const_iterator &rhs) const
        {
            return ptr_ == rhs.ptr_;
        }
        bool operator==(const iterator &rhs) const
        {
            return ptr_ == rhs.ptr_;
        }
        bool operator!=(const const_iterator &rhs) const
        {
            return ptr_ != rhs.ptr_;
        }
        bool operator!=(const iterator &rhs) const
        {
            return ptr_ != rhs.ptr_;
        }
        
        friend class vector;
    };

    friend class iterator;
    friend class const_iterator;
    
    // Default constructor
    vector() : data_(nullptr), size_(0), capacity_(0) {}
    
    // Copy constructor
    vector(const vector &other) : data_(nullptr), size_(0), capacity_(0) {
        if (other.size_ > 0) {
            data_ = static_cast<T*>(operator new(other.size_ * sizeof(T)));
            capacity_ = other.size_;
            for (size_t i = 0; i < other.size_; ++i) {
                new (data_ + i) T(other.data_[i]);
                ++size_;
            }
        }
    }
    
    // Destructor
    ~vector() {
        clear();
        operator delete(data_);
    }
    
    // Assignment operator
    vector &operator=(const vector &other) {
        if (this == &other) return *this;
        clear();
        operator delete(data_);
        data_ = nullptr;
        size_ = 0;
        capacity_ = 0;
        if (other.size_ > 0) {
            data_ = static_cast<T*>(operator new(other.size_ * sizeof(T)));
            capacity_ = other.size_;
            for (size_t i = 0; i < other.size_; ++i) {
                new (data_ + i) T(other.data_[i]);
                ++size_;
            }
        }
        return *this;
    }
    
    T & at(const size_t &pos) {
        if (pos >= size_) throw index_out_of_bound();
        return data_[pos];
    }
    const T & at(const size_t &pos) const {
        if (pos >= size_) throw index_out_of_bound();
        return data_[pos];
    }
    
    T & operator[](const size_t &pos) {
        if (pos >= size_) throw index_out_of_bound();
        return data_[pos];
    }
    const T & operator[](const size_t &pos) const {
        if (pos >= size_) throw index_out_of_bound();
        return data_[pos];
    }
    
    const T & front() const {
        if (size_ == 0) throw container_is_empty();
        return data_[0];
    }
    
    const T & back() const {
        if (size_ == 0) throw container_is_empty();
        return data_[size_ - 1];
    }
    
    iterator begin() {
        return iterator(data_, this);
    }
    const_iterator begin() const {
        return const_iterator(data_, this);
    }
    const_iterator cbegin() const {
        return const_iterator(data_, this);
    }
    
    iterator end() {
        return iterator(data_ + size_, this);
    }
    const_iterator end() const {
        return const_iterator(data_ + size_, this);
    }
    const_iterator cend() const {
        return const_iterator(data_ + size_, this);
    }
    
    bool empty() const {
        return size_ == 0;
    }
    
    size_t size() const {
        return size_;
    }
    
    void clear() {
        for (size_t i = 0; i < size_; ++i) {
            data_[i].~T();
        }
        size_ = 0;
    }
    
    iterator insert(iterator pos, const T &value) {
        size_t index = pos - begin();
        ensure_capacity(size_ + 1);
        // Move elements to make room
        for (size_t i = size_; i > index; --i) {
            new (data_ + i) T(std::move(data_[i - 1]));
            data_[i - 1].~T();
        }
        new (data_ + index) T(value);
        ++size_;
        return iterator(data_ + index, this);
    }
    
    iterator insert(const size_t &ind, const T &value) {
        if (ind > size_) throw index_out_of_bound();
        ensure_capacity(size_ + 1);
        for (size_t i = size_; i > ind; --i) {
            new (data_ + i) T(std::move(data_[i - 1]));
            data_[i - 1].~T();
        }
        new (data_ + ind) T(value);
        ++size_;
        return iterator(data_ + ind, this);
    }
    
    iterator erase(iterator pos) {
        size_t index = pos - begin();
        data_[index].~T();
        for (size_t i = index; i < size_ - 1; ++i) {
            new (data_ + i) T(std::move(data_[i + 1]));
            data_[i + 1].~T();
        }
        --size_;
        return iterator(data_ + index, this);
    }
    
    iterator erase(const size_t &ind) {
        if (ind >= size_) throw index_out_of_bound();
        data_[ind].~T();
        for (size_t i = ind; i < size_ - 1; ++i) {
            new (data_ + i) T(std::move(data_[i + 1]));
            data_[i + 1].~T();
        }
        --size_;
        return iterator(data_ + ind, this);
    }
    
    void push_back(const T &value) {
        ensure_capacity(size_ + 1);
        new (data_ + size_) T(value);
        ++size_;
    }
    
    void pop_back() {
        if (size_ == 0) throw container_is_empty();
        --size_;
        data_[size_].~T();
    }
};

// Define the friend functions for cross-iterator comparison
template<typename T>
bool vector<T>::iterator::operator==(const const_iterator &rhs) const {
    return ptr_ == rhs.ptr_;
}

template<typename T>
bool vector<T>::iterator::operator!=(const const_iterator &rhs) const {
    return ptr_ != rhs.ptr_;
}

}

#endif
