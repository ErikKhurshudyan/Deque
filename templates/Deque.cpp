#ifndef __DEQUE_CPP__
#define __DEQUE_CPP__

#include "../headers/Deque.hpp"
#include <cassert>

template <typename T>
Deque<T>::Deque()
{}

template <typename T>
Deque<T>::Deque(const size_type newSize, const_reference initialValue)
{
     if (newSize > 0) {
        const size_type frontSize = newSize / 2;
        const size_type backSize = newSize - frontSize;

        front_.reserve(frontSize);
        for (size_type i = 0; i < frontSize; ++i) {
            front_.push_back(initialValue);
        }

        back_.reserve(backSize);
        for (size_type i = 0; i < backSize; ++i) {
            back_.push_back(initialValue);
        }
    }
}

template <typename T>
Deque<T>::Deque(const int newSize, const_reference initialValue)
{
    assert(newSize >= 0);
    if (newSize > 0) {
        const size_type size = static_cast<size_type>(newSize);
        const size_type frontSize = size / 2;
        const size_type backSize = size - frontSize;
        
        front_.reserve(frontSize);
        for (size_type i = 0; i < frontSize; ++i) {
            front_.push_back(initialValue);
        }
        
        back_.reserve(backSize);
        for (size_type i = 0; i < backSize; ++i) {
            back_.push_back(initialValue);
        }
    }
}

template <typename T>
template <typename InputIterator>
Deque<T>::Deque(InputIterator first, InputIterator last)
{
    size_type count = 0;
    InputIterator it = first;
    while (it != last) {
        ++count;
        ++it;
    }

    if (count > 0) {
        const size_type frontSize = count / 2;
        const size_type backSize = count - frontSize;

        front_.reserve(frontSize);
        back_.reserve(backSize);

        it = first;
        for (size_type i = 0; i < frontSize; ++i) {
            front_.push_back(*it);
            ++it;
        }

        for (size_type i = 0; i < backSize; ++i) {
            back_.push_back(*it);
            ++it;
        }
    }
}

template <typename T>
Deque<T>::Deque(const Deque<T>& rhv)
{
    if (this != &rhv) {
        front_ = rhv.front_;
        back_ = rhv.back_;
    }
}

template <typename T>
Deque<T>::~Deque()
{}

template <typename T>
Deque<T>&
Deque<T>::operator=(const Deque<T>& rhv)
{
    if (this != &rhv) {
        front_ = rhv.front_;
        back_ = rhv.back_;
    }
    return *this;
}

template <typename T>
bool
Deque<T>::operator==(const Deque<T>& rhv) const
{
    if (this == &rhv)         return true;
    if (size() != rhv.size()) return false;
    
    const_iterator it1 = begin();
    const_iterator it2 = rhv.begin();
    const_iterator end1 = end();
    
    for (; it1 != end1; ++it1, ++it2) {
        if (*it1 != *it2) return false;
    }
    return true;
}

template <typename T>
bool
Deque<T>::operator!=(const Deque<T>& rhv) const
{
    return !(*this == rhv);
}

template <typename T>
bool
Deque<T>::operator<(const Deque<T>& rhv) const
{
    const_iterator it1 = begin();
    const_iterator it2 = rhv.begin();
    const_iterator end1 = end();
    const_iterator end2 = rhv.end();
    
    for (; it1 != end1 && it2 != end2; ++it1, ++it2) {
        if (*it1 < *it2) return true;
        if (*it2 < *it1) return false;
    }
    return it1 == end1 && it2 != end2;
}

template <typename T>
bool
Deque<T>::operator>(const Deque<T>& rhv) const
{
    return rhv < *this;
}

template <typename T>
bool
Deque<T>::operator<=(const Deque<T>& rhv) const
{
    return !(rhv < *this);
}

template <typename T>
bool
Deque<T>::operator>=(const Deque<T>& rhv) const
{
    return !(*this < rhv);
}
 
template <typename T>
typename Deque<T>::reference
Deque<T>::operator[](const size_type index)
{
    if (index < front_.size()) {
        return front_[front_.size() - 1 - index];
    }
    return back_[index - front_.size()];
}

template <typename T>
typename Deque<T>::const_reference
Deque<T>::operator[](const size_type index) const
{
    if (index < front_.size()) {
        return front_[front_.size() - 1 - index];
    }
    return back_[index - front_.size()];
}

template <typename T>
typename Deque<T>::iterator
Deque<T>::insert(iterator position, const_reference value)
{
     if (position == end()) {
        push_back(value);
        return iterator(this, &back_.back());
    }

    size_type index = 0;
    for (iterator it = begin(); it != position; ++it, ++index) {}

    if (index < front_.size()) {
        const size_type front_index = front_.size() - index;
        front_.insert(front_.begin() + front_index, value);
        return iterator(this, &front_[front_index]);
    }
    const size_type back_index = index - front_.size();
    back_.insert(back_.begin() + back_index, value);
    return iterator(this, &back_[back_index]);
}

template <typename T>
void
Deque<T>::insert(iterator position, size_type count, const_reference value)
{
    for (size_type i = 0; i < count; ++i) {
        position = insert(position, value);
        ++position;
    }
}

template <typename T>
template <typename InputIterator>
void
Deque<T>::insert(iterator position, InputIterator first, InputIterator last)
{
    for (InputIterator it = first; it != last; ++it) {
        position = insert(position, *it);
        ++position;
    }
}

template <typename T>
typename Deque<T>::iterator
Deque<T>::erase(iterator position)
{
    assert(position != end());
    
    size_type index = 0;
    for (iterator it = begin(); it != end(); ++it, ++index) {
        if (it == position) {
            if (index < front_.size()) {
                front_.erase(front_.begin() + (front_.size() - 1 - index));
            } else {
                back_.erase(back_.begin() + (index - front_.size()));
            }
            break;
        }
    }
    return begin();
}

template <typename T>
typename Deque<T>::iterator
Deque<T>::erase(iterator first, iterator last)
{
    iterator it = first;
    while (it != last) {
        it = erase(it);
        --last;
    }
    return it;
}

template <typename T>
void
Deque<T>::push_front(const_reference value)
{
    front_.push_back(value);
}

template <typename T>
void
Deque<T>::push_back(const_reference value)
{
    back_.push_back(value);
}

template <typename T>
void
Deque<T>::pop_front()
{
    assert(!empty());
    
    if (!front_.empty()) {
        front_.pop_back();
        return;
    } 
    back_.erase(back_.begin());
}

template <typename T>
void
Deque<T>::pop_back()
{
    assert(!empty());
    
    if (!back_.empty()) {
        back_.pop_back();
        return;
    } 
    front_.erase(front_.begin());
}

template <typename T>
typename Deque<T>::reference
Deque<T>::front()
{
    assert(!empty());
    
    if (!front_.empty()) {
        return front_.back();
    }
    return back_.front();
}

template <typename T>
typename Deque<T>::const_reference
Deque<T>::front() const
{
    assert(!empty());
    
    if (!front_.empty()) {
        return front_.back();
    }
    return back_.front();
}

template <typename T>
typename Deque<T>::reference
Deque<T>::back()
{
    assert(!empty());
    
    if (!back_.empty()) {
        return back_.back();
    }
    return front_.front();
}

template <typename T>
typename Deque<T>::const_reference
Deque<T>::back() const
{
    assert(!empty());
    
    if (!back_.empty()) {
        return back_.back();
    }
    return front_.front();
}

template <typename T>
void
Deque<T>::resize(const size_type newSize, const_reference initialValue)
{
    size_type currentSize = size();
    
    if (newSize < currentSize) {
        for (size_type i = newSize; i < currentSize; ++i) {
            pop_back();
        }
    } else if (newSize > currentSize) {
        for (size_type i = currentSize; i < newSize; ++i) {
            push_back(initialValue);
        }
    }
}

template <typename T>
typename Deque<T>::size_type
Deque<T>::max_size() const
{
    return std::vector<T>().max_size();
}

template <typename T>
typename Deque<T>::size_type
Deque<T>::size() const
{
    return front_.size() + back_.size();
}

template <typename T>
bool
Deque<T>::empty() const
{
    return front_.empty() && back_.empty();
}

template <typename T>
void
Deque<T>::clear()
{
    front_.clear();
    back_.clear();
}

template <typename T>
void
Deque<T>::swap(Deque<T>& rhv)
{
    front_.swap(rhv.front_);
    back_.swap(rhv.back_);
}

template <typename T>
typename Deque<T>::iterator 
Deque<T>::begin() 
{
    if (empty()) {
        return iterator(this, NULL);
    }
    if (!front_.empty()) {
        return iterator(this, &front_.back());
    }
    return iterator(this, &back_.front());
}

template <typename T>
typename Deque<T>::iterator 
Deque<T>::end()
{
    if (empty()) {
        return iterator(this, NULL);
    }
    if (!back_.empty()) {
        return iterator(this, &back_.back() + 1);
    }
    return iterator(this, &front_.front());
}

template <typename T>
typename Deque<T>::const_iterator 
Deque<T>::begin() const
{
    if (empty()) {
        return const_iterator(this, NULL);
    }
    if (!front_.empty()) {
        return const_iterator(this, &front_.back());
    }
    return const_iterator(this, &back_.front());
}

template <typename T>
typename Deque<T>::const_iterator 
Deque<T>::end() const
{
    if (empty()) {
        return const_iterator(this, NULL);
    }
    if (!back_.empty()) {
        return const_iterator(this, &back_.back() + 1);
    }
    return const_iterator(this, &front_.front());
}

template <typename T>
typename Deque<T>::reverse_iterator
Deque<T>::rbegin()
{
    if (!back_.empty()) {
        return reverse_iterator(this, &back_.back());
    } else if (!front_.empty()) {
        return reverse_iterator(this, &front_.front());
    }
    return rend();
}

template <typename T>
typename Deque<T>::reverse_iterator
Deque<T>::rend()
{
    if (!front_.empty()) {
        return reverse_iterator(this, &front_.back() + 1);
    } else if (!back_.empty()) {
        return reverse_iterator(this, &back_.front() - 1);
    }
    return reverse_iterator(this, NULL);
}

template <typename T>
typename Deque<T>::const_reverse_iterator
Deque<T>::rbegin() const
{
    if (!back_.empty()) {
        return const_reverse_iterator(this, &back_.back());
    } else if (!front_.empty()) {
        return const_reverse_iterator(this, &front_.front());
    }
    return rend();
}

template <typename T>
typename Deque<T>::const_reverse_iterator
Deque<T>::rend() const
{
    if (!front_.empty()) {
        return const_reverse_iterator(this, &front_.back() + 1);
    } else if (!back_.empty()) {
        return const_reverse_iterator(this, &back_.front() - 1);
    }
    return const_reverse_iterator(this, NULL);
}

template <typename T>
typename Deque<T>::reference
Deque<T>::at_index(const size_type index)
{
    assert(index < size());
    return (*this)[index];
}

template <typename T>
typename Deque<T>::const_reference
Deque<T>::at_index(const size_type index) const
{
    assert(index < size());
    return (*this)[index];
}

template <typename T>
Deque<T>::const_iterator::const_iterator()
    : deque_(NULL), ptr_(NULL)
{}

template <typename T>
Deque<T>::const_iterator::const_iterator(const const_iterator& rhv)
    : deque_(rhv.deque_), ptr_(rhv.ptr_)
{}

template <typename T>
Deque<T>::const_iterator::~const_iterator()
{}

template <typename T>
Deque<T>::const_iterator::const_iterator(const Deque<T>* deque, const_pointer ptr)
    : deque_(deque), ptr_(ptr)
{}

template <typename T>
typename Deque<T>::const_iterator&
Deque<T>::const_iterator::operator=(const const_iterator& rhv)
{
    if (this != &rhv) {
        deque_ = rhv.deque_;
        ptr_ = rhv.ptr_;
    }
    return *this;
}

template <typename T>
typename Deque<T>::const_reference
Deque<T>::const_iterator::operator*() const
{
    assert(deque_ && ptr_ && !empty());
    return *ptr_;
}

template <typename T>
typename Deque<T>::const_pointer
Deque<T>::const_iterator::operator->() const
{
    assert(deque_ && ptr_ && !empty());
    return ptr_;
}

template <typename T>
typename Deque<T>::const_reference
Deque<T>::const_iterator::operator[](const size_type index) const
{
    return (*deque_)[index];
}

template <typename T>
typename Deque<T>::const_iterator&
Deque<T>::const_iterator::operator++()
{
    if (!deque_ || deque_->empty()) {
        return *this;
    }
    
    if (ptr_ == &deque_->back_.back()) {
        ptr_ = &deque_->back_.back() + 1;
    } else if (ptr_ >= &deque_->back_.front() && ptr_ < &deque_->back_.back()) {
        ++ptr_;
    } else if (ptr_ == &deque_->back_.front() - 1) {
        ptr_ = &deque_->front_.back();
    } else if (ptr_ > &deque_->front_.front() && ptr_ <= &deque_->front_.back()) {
        --ptr_;
        if (ptr_ == &deque_->front_.front() - 1) {
            ptr_ = &deque_->back_.front();
        }
    } else if (!ptr_) {
        ptr_ = (!deque_->front_.empty()) ? &deque_->front_.back() : 
               (!deque_->back_.empty()) ? &deque_->back_.front() : NULL;
    }
    return *this;
}

template <typename T>
typename Deque<T>::const_iterator&
Deque<T>::const_iterator::operator--()
{
    if (!deque_ || deque_->empty()) {
        return *this;
    }
    
    if (ptr_ == &deque_->back_.back() + 1) {
        ptr_ = &deque_->back_.back();
    } else if (ptr_ > &deque_->back_.front() && ptr_ <= &deque_->back_.back()) {
        --ptr_;
    } else if (ptr_ == &deque_->back_.front()) {
        ptr_ = &deque_->front_.back();
    } else if (ptr_ >= &deque_->front_.front() && ptr_ < &deque_->front_.back()) {
        ++ptr_;
    } else if (!ptr_) {
        if (!deque_->back_.empty()) {
            ptr_ = &deque_->back_.back() + 1;
        } else if (!deque_->front_.empty()) {
            ptr_ = &deque_->front_.front();
        }
        if (ptr_) {
            --(*this);
        }
    }
    return *this;
}

template <typename T>
bool
Deque<T>::const_iterator::empty() const
{
    return !deque_ || deque_->empty();
}

template <typename T>
typename Deque<T>::const_iterator
Deque<T>::const_iterator::operator++(int)
{
    const_iterator temp(*this);
    if (deque_ && !deque_->empty()) {
        ++(*this);
    }
    return temp;
}

template <typename T>
typename Deque<T>::const_iterator
Deque<T>::const_iterator::operator--(int)
{
    const_iterator temp(*this);
    if (deque_ && !deque_->empty()) {
        --(*this);
    }
    return temp;
}

template <typename T>
typename Deque<T>::const_iterator
Deque<T>::const_iterator::operator+(const size_type size) const
{
    const_iterator result(*this);
    for (size_type i = 0; i < size; ++i) {
        ++result;
    }
    return result;
}

template <typename T>
typename Deque<T>::const_iterator
Deque<T>::const_iterator::operator-(const size_type size) const
{
    const_iterator result(*this);
    for (size_type i = 0; i < size; ++i) {
        --result;
    }
    return result;
}

template <typename T>
typename Deque<T>::const_iterator&
Deque<T>::const_iterator::operator+=(const size_type size)
{
    for (size_type i = 0; i < size; ++i) {
        ++(*this);
    }
    return *this;
}

template <typename T>
typename Deque<T>::const_iterator&
Deque<T>::const_iterator::operator-=(const size_type size)
{
    for (size_type i = 0; i < size; ++i) {
        --(*this);
    }
    return *this;
}

template <typename T>
bool
Deque<T>::const_iterator::operator==(const const_iterator& rhv) const
{
    return deque_ == rhv.deque_ && ptr_ == rhv.ptr_;
}

template <typename T>
bool
Deque<T>::const_iterator::operator!=(const const_iterator& rhv) const
{
    return !(*this == rhv);
}

template <typename T>
bool
Deque<T>::const_iterator::operator<(const const_iterator& rhv) const
{
    if (deque_ != rhv.deque_) return false;
    
    size_type pos1 = 0, pos2 = 0;
    const_iterator it = deque_->begin();
    
    for (; it != deque_->end(); ++it, ++pos1) {
        if (it == *this) break;
    }
    
    it = deque_->begin();
    for (; it != deque_->end(); ++it, ++pos2) {
        if (it == rhv) break;
    }
    
    return pos1 < pos2;
}

template <typename T>
bool
Deque<T>::const_iterator::operator>(const const_iterator& rhv) const
{
    return rhv < *this;
}

template <typename T>
bool
Deque<T>::const_iterator::operator<=(const const_iterator& rhv) const
{
    return !(*this > rhv);
}

template <typename T>
bool
Deque<T>::const_iterator::operator>=(const const_iterator& rhv) const
{
    return !(*this < rhv);
}

template <typename T>
const Deque<T>*
Deque<T>::const_iterator::getDeque() const
{
    return deque_;
}

template <typename T>
typename Deque<T>::const_pointer
Deque<T>::const_iterator::getPtr() const
{
    return ptr_;
}

template <typename T>
Deque<T>::iterator::iterator()
    : const_iterator()
{}

template <typename T>
Deque<T>::iterator::iterator(const iterator& rhv)
    : const_iterator(rhv)
{}

template <typename T>
Deque<T>::iterator::~iterator()
{}

template <typename T>
Deque<T>::iterator::iterator(const Deque<T>* deque, pointer ptr)
    : const_iterator(deque, ptr)
{}

template <typename T>
typename Deque<T>::reference
Deque<T>::iterator::operator*() const
{
    return const_cast<reference>(this->const_iterator::operator*());
}

template <typename T>
typename Deque<T>::pointer
Deque<T>::iterator::operator->() const
{
    return const_cast<pointer>(this->const_iterator::operator->());
}

template <typename T>
typename Deque<T>::reference
Deque<T>::iterator::operator[](const size_type index) const
{
    return const_cast<reference>(this->const_iterator::operator[](index));
}

template <typename T>
typename Deque<T>::iterator
Deque<T>::iterator::operator+(const size_type size) const
{
    iterator result(*this);
    for (size_type i = 0; i < size; ++i) {
        ++result;
    }
    return result;
}

template <typename T>
typename Deque<T>::iterator
Deque<T>::iterator::operator-(const size_type size) const
{
    iterator result(*this);
    for (size_type i = 0; i < size; ++i) {
        --result;
    }
    return result;
}

template <typename T>
Deque<T>::const_reverse_iterator::const_reverse_iterator()
    : deque_(NULL), ptr_(NULL)
{}

template <typename T>
Deque<T>::const_reverse_iterator::const_reverse_iterator(const const_reverse_iterator& rhv)
    : deque_(rhv.deque_), ptr_(rhv.ptr_)
{}

template <typename T>
Deque<T>::const_reverse_iterator::~const_reverse_iterator()
{}

template <typename T>
Deque<T>::const_reverse_iterator::const_reverse_iterator(const Deque<T>* deque, const_pointer ptr)
    : deque_(deque), ptr_(ptr)
{}

template <typename T>
typename Deque<T>::const_reverse_iterator&
Deque<T>::const_reverse_iterator::operator=(const const_reverse_iterator& rhv)
{
    if (this != &rhv) {
        deque_ = rhv.deque_;
        ptr_ = rhv.ptr_;
    }
    return *this;
}

template <typename T>
typename Deque<T>::const_reference
Deque<T>::const_reverse_iterator::operator*() const
{
    assert(deque_ && ptr_);
    return *ptr_;
}

template <typename T>
typename Deque<T>::const_pointer
Deque<T>::const_reverse_iterator::operator->() const
{
    return ptr_;
}

template <typename T>
typename Deque<T>::const_reference
Deque<T>::const_reverse_iterator::operator[](const size_type index) const
{
    return (*deque_)[deque_->size() - 1 - index];
}

template <typename T>
typename Deque<T>::const_reverse_iterator&
Deque<T>::const_reverse_iterator::operator++()
{
    if (!deque_ || deque_->empty()) {
        return *this;
    }
    
    if (ptr_ == &deque_->front_.front()) {
        ptr_ = &deque_->front_.front() - 1;
    } else if (ptr_ > &deque_->front_.front() && ptr_ <= &deque_->front_.back()) {
        --ptr_;
    } else if (ptr_ == &deque_->back_.front()) {
        ptr_ = &deque_->front_.back();
    } else if (ptr_ >= &deque_->back_.front() && ptr_ < &deque_->back_.back()) {
        ++ptr_;
    } else if (!ptr_) {
        ptr_ = (!deque_->back_.empty()) ? &deque_->back_.back() : 
               (!deque_->front_.empty()) ? &deque_->front_.front() : NULL;
    }
    return *this;
}

template <typename T>
typename Deque<T>::const_reverse_iterator&
Deque<T>::const_reverse_iterator::operator--()
{
    if (!deque_ || deque_->empty()) {
        return *this;
    }
    
    if (ptr_ == &deque_->front_.front() - 1) {
        ptr_ = &deque_->front_.front();
    } else if (ptr_ >= &deque_->front_.front() && ptr_ < &deque_->front_.back()) {
        ++ptr_;
    } else if (ptr_ == &deque_->front_.back()) {
        ptr_ = &deque_->back_.front();
    } else if (ptr_ > &deque_->back_.front() && ptr_ <= &deque_->back_.back()) {
        --ptr_;
    } else if (!ptr_) {
        if (!deque_->front_.empty()) {
            ptr_ = &deque_->front_.front() - 1;
        } else if (!deque_->back_.empty()) {
            ptr_ = &deque_->back_.back() + 1;
        }
        if (ptr_) {
            --(*this);
        }
    }
    return *this;
}

template <typename T>
typename Deque<T>::const_reverse_iterator
Deque<T>::const_reverse_iterator::operator++(int)
{
    const_reverse_iterator temp(*this);
    ++(*this);
    return temp;
}

template <typename T>
typename Deque<T>::const_reverse_iterator
Deque<T>::const_reverse_iterator::operator--(int)
{
    const_reverse_iterator temp(*this);
    --(*this);
    return temp;
}

template <typename T>
typename Deque<T>::const_reverse_iterator
Deque<T>::const_reverse_iterator::operator+(const size_type size) const
{
    const_reverse_iterator result(*this);
    for (size_type i = 0; i < size; ++i) {
        ++result;
    }
    return result;
}

template <typename T>
typename Deque<T>::const_reverse_iterator
Deque<T>::const_reverse_iterator::operator-(const size_type size) const
{
    const_reverse_iterator result(*this);
    for (size_type i = 0; i < size; ++i) {
        --result;
    }
    return result;
}

template <typename T>
typename Deque<T>::const_reverse_iterator&
Deque<T>::const_reverse_iterator::operator+=(const size_type size)
{
    for (size_type i = 0; i < size; ++i) {
        ++(*this);
    }
    return *this;
}

template <typename T>
typename Deque<T>::const_reverse_iterator&
Deque<T>::const_reverse_iterator::operator-=(const size_type size)
{
    for (size_type i = 0; i < size; ++i) {
        --(*this);
    }
    return *this;
}

template <typename T>
bool
Deque<T>::const_reverse_iterator::operator==(const const_reverse_iterator& rhv) const
{
    return deque_ == rhv.deque_ && ptr_ == rhv.ptr_;
}

template <typename T>
bool
Deque<T>::const_reverse_iterator::operator!=(const const_reverse_iterator& rhv) const
{
    return !(*this == rhv);
}

template <typename T>
bool
Deque<T>::const_reverse_iterator::operator<(const const_reverse_iterator& rhv) const
{
    if (deque_ != rhv.deque_) return false;
    
    size_type pos1 = 0, pos2 = 0;
    const_reverse_iterator it = deque_->rbegin();
    
    for (; it != deque_->rend(); ++it, ++pos1) {
        if (it == *this) break;
    }
    
    it = deque_->rbegin();
    for (; it != deque_->rend(); ++it, ++pos2) {
        if (it == rhv) break;
    }
    
    return pos1 < pos2;
}

template <typename T>
bool
Deque<T>::const_reverse_iterator::operator>(const const_reverse_iterator& rhv) const
{
    return rhv < *this;
}

template <typename T>
bool
Deque<T>::const_reverse_iterator::operator<=(const const_reverse_iterator& rhv) const
{
    return !(*this > rhv);
}

template <typename T>
bool
Deque<T>::const_reverse_iterator::operator>=(const const_reverse_iterator& rhv) const
{
    return !(*this < rhv);
}

template <typename T>
const Deque<T>*
Deque<T>::const_reverse_iterator::getDeque() const
{
    return deque_;
}

template <typename T>
typename Deque<T>::const_pointer
Deque<T>::const_reverse_iterator::getPtr() const
{
    return ptr_;
}

template <typename T>
Deque<T>::reverse_iterator::reverse_iterator()
    : const_reverse_iterator()
{}

template <typename T>
Deque<T>::reverse_iterator::reverse_iterator(const reverse_iterator& rhv)
    : const_reverse_iterator(rhv)
{}

template <typename T>
Deque<T>::reverse_iterator::~reverse_iterator()
{}

template <typename T>
Deque<T>::reverse_iterator::reverse_iterator(const Deque<T>* deque, pointer ptr)
    : const_reverse_iterator(deque, ptr)
{}

template <typename T>
typename Deque<T>::reference
Deque<T>::reverse_iterator::operator*() const
{
    return const_cast<reference>(this->const_reverse_iterator::operator*());
}

template <typename T>
typename Deque<T>::pointer
Deque<T>::reverse_iterator::operator->() const
{
    return const_cast<pointer>(this->const_reverse_iterator::operator->());
}

template <typename T>
typename Deque<T>::reference
Deque<T>::reverse_iterator::operator[](const size_type index) const
{
    return const_cast<reference>(this->const_reverse_iterator::operator[](index));
}

template <typename T>
typename Deque<T>::reverse_iterator
Deque<T>::reverse_iterator::operator+(const size_type size) const
{
    reverse_iterator result(*this);
    for (size_type i = 0; i < size; ++i) {
        ++result;
    }
    return result;
}

template <typename T>
typename Deque<T>::reverse_iterator
Deque<T>::reverse_iterator::operator-(const size_type size) const
{
    reverse_iterator result(*this);
    for (size_type i = 0; i < size; ++i) {
        --result;
    }
    return result;
}

template <typename T>
typename Deque<T>::reverse_iterator&
Deque<T>::reverse_iterator::operator++()
{
    this->const_reverse_iterator::operator++();
    return *this;
}

template <typename T>
typename Deque<T>::reverse_iterator&
Deque<T>::reverse_iterator::operator--()
{
    this->const_reverse_iterator::operator--();
    return *this;
}

template <typename T>
typename Deque<T>::reverse_iterator
Deque<T>::reverse_iterator::operator++(int)
{
    reverse_iterator temp(*this);
    this->const_reverse_iterator::operator++();
    return temp;
}

template <typename T>
typename Deque<T>::reverse_iterator
Deque<T>::reverse_iterator::operator--(int)
{
    reverse_iterator temp(*this);
    this->const_reverse_iterator::operator--();
    return temp;
}

#endif /// __DEQUE_CPP__
