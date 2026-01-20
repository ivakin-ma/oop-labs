#ifndef TAX_SERVICE_TABLE_HPP
#define TAX_SERVICE_TABLE_HPP
#include <cstddef>
#include <memory>
namespace repo {
    template <class T>
    class CrudTable {
    public:
        using value_type = T;
        using size_type  = std::size_t;
    private:
        size_type size_{0};
        size_type capacity_{0};
        std::unique_ptr<T[]> data_;
    public:
        class Iterator {
            public:
                using iterator_category = std::random_access_iterator_tag;
                using value_type        = T;
                using difference_type   = std::ptrdiff_t;
                using pointer           = T*;
                using reference         = T&;
                Iterator() = default;
                explicit Iterator(pointer p) : ptr_(p) {}
                reference operator*() const { return *ptr_; }
                pointer operator->() const { return ptr_; }
                reference operator[](difference_type n) const { return *(ptr_ + n); }
                Iterator& operator++() { ++ptr_; return *this; }
                Iterator operator++(int) { Iterator tmp(*this); ++(*this); return tmp; }
                Iterator& operator--() { --ptr_; return *this; }
                Iterator operator--(int) { Iterator tmp(*this); --(*this); return tmp; }
                Iterator& operator+=(difference_type n) { ptr_ += n; return *this; }
                Iterator& operator-=(difference_type n) { ptr_ -= n; return *this; }
                friend Iterator operator+(Iterator it, difference_type n) { it += n; return it; }
                friend Iterator operator+(difference_type n, Iterator it) { it += n; return it; }
                friend Iterator operator-(Iterator it, difference_type n) { it -= n; return it; }
                friend difference_type operator-(const Iterator& a, const Iterator& b) {
                    return a.ptr_ - b.ptr_;
                }
                friend std::strong_ordering operator<=>(const Iterator &a, const Iterator &b) {
                    if (a.ptr_ < b.ptr_) {
                        return std::strong_ordering::less;
                    }else if (a.ptr_ > b.ptr_) {
                        return std::strong_ordering::greater;
                    }else{
                        return std::strong_ordering::equal;
                    }
                }
                friend bool operator == (const Iterator& a, const Iterator& b) {
                    return a.ptr_ == b.ptr_;
                }
            private:
                pointer ptr_{nullptr};
            };

        explicit CrudTable(const size_type initialCapacity = 8) : size_(0), capacity_(0), data_(nullptr) {
            if (initialCapacity == 0) {
                capacity_ = 8;
            } else {
                capacity_ = initialCapacity;
            }
            data_ = std::make_unique<T[]>(capacity_);
        }
        void create(const T& value){
            ensure_capacity_(size_ + 1);
            data_[size_] = value;
            ++size_;
        }
        void create(T&& value){
            ensure_capacity_(size_ + 1);
            data_[size_] = std::move(value);
            ++size_;
        }
        Iterator begin() { return Iterator(data_.get()); }
        Iterator end()   { return Iterator(data_.get() + size_); }
        void update(size_type index, const T& value){
            if (index >= size_) throw std::out_of_range("CrudTable::update: index out of range");
            data_[index] = value;
        }
        void update(size_type index, T&& value){
            if (index >= size_) throw std::out_of_range("CrudTable::update: index out of range");
            data_[index] = std::move(value);
        }
        void remove(const size_type index){
            if (index >= size_) throw std::out_of_range("CrudTable::remove: index out of range");
            erase_at_(index);
        }
        [[nodiscard]] size_type size() const noexcept { return size_; }
        void shift_right_(const size_type index) {
            if (index > size_)
                throw std::out_of_range("CrudTable::shift_right_: index out of range");
            ensure_capacity_(size_ + 1);
            for (size_type i = size_; i > index; --i) {
                data_[i] = std::move(data_[i - 1]);
            }
            ++size_;
        }
        void insert(size_type index, const T& value) {
            if (index > size_)
                throw std::out_of_range("CrudTable::insert: index out of range");

            shift_right_(index);
            data_[index] = value;
        }
        void insert(size_type index, T&& value) {
            if (index > size_)
                throw std::out_of_range("CrudTable::insert: index out of range");

            shift_right_(index);
            data_[index] = std::move(value);
        }
    private:
        void ensure_capacity_(const size_type required) {
            if (required <= capacity_) return;
            size_type newCap = capacity_;
            if (newCap == 0) newCap = 8;
            while (newCap < required) newCap *= 2;
            auto newData = std::make_unique<T[]>(newCap);
            for (size_type i = 0; i < size_; ++i) newData[i] = std::move(data_[i]);
            data_ = std::move(newData);
            capacity_ = newCap;
        }
        void erase_at_(const size_type index){
            for (size_type i = index + 1; i < size_; ++i) data_[i - 1] = std::move(data_[i]);
            --size_;
        }
    };
}
static_assert(std::random_access_iterator<repo::CrudTable<int>::Iterator>);
#endif