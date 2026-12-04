#include "matrix_set.hpp"

#include <ostream>
#include <utility>

using std::size_t;

Matrix2x2Set::~Matrix2x2Set() {
    delete[] data_;
}

void Matrix2x2Set::swap(Matrix2x2Set& other) noexcept {
    std::swap(data_, other.data_);
    std::swap(size_, other.size_);
    std::swap(capacity_, other.capacity_);
}

void swap(Matrix2x2Set& s1, Matrix2x2Set& s2) noexcept {
    s1.swap(s2);
}

Matrix2x2Set::Matrix2x2Set(const Matrix2x2Set& other)
    : data_(other.capacity_ > 0 ? new Matrix2x2[other.capacity_]{} : nullptr),
      size_(other.size_),
      capacity_(other.capacity_) {
    for (size_t i = 0; i < size_; ++i) {
        data_[i] = other.data_[i];
    }
}

Matrix2x2Set::Matrix2x2Set(Matrix2x2Set&& other) noexcept {
    swap(other);
}

Matrix2x2Set& Matrix2x2Set::operator=(const Matrix2x2Set& other) {
    if (this != &other) {
        Matrix2x2Set tmp(other);
        swap(tmp);
    }
    return *this;
}

Matrix2x2Set& Matrix2x2Set::operator=(Matrix2x2Set&& other) noexcept {
    if (this != &other) {
        Matrix2x2Set tmp(std::move(other));
        swap(tmp);
    }
    return *this;
}

size_t Matrix2x2Set::size() const noexcept {
    return size_;
}

size_t Matrix2x2Set::capacity() const noexcept {
    return capacity_;
}

bool Matrix2x2Set::empty() const noexcept {
    return size_ == 0;
}

bool Matrix2x2Set::contains(const Matrix2x2& item) const {
    for (size_t i = 0; i < size_; ++i) {
        if (data_[i] == item) {
            return true;
        }
    }
    return false;
}

bool Matrix2x2Set::operator()(const Matrix2x2& item) const {
    return contains(item);
}

bool Matrix2x2Set::add(const Matrix2x2& item) {
    if (contains(item)) {
        return false;
    }

    if (size_ == capacity_) {
        size_t new_capacity = capacity_ + 4;
        Matrix2x2* new_data = new Matrix2x2[new_capacity]{};

        for (size_t i = 0; i < size_; ++i) {
            new_data[i] = data_[i];
        }

        delete[] data_;
        data_ = new_data;
        capacity_ = new_capacity;
    }

    data_[size_] = item;
    ++size_;

    return true;
}

bool Matrix2x2Set::remove(const Matrix2x2& item) {
    for (size_t i = 0; i < size_; ++i) {
        if (data_[i] == item) {
            data_[i] = data_[size_ - 1];
            --size_;
            return true;
        }
    }
    return false;
}

Matrix2x2Set& Matrix2x2Set::operator+=(const Matrix2x2& item) {
    add(item);
    return *this;
}

Matrix2x2Set& Matrix2x2Set::operator-=(const Matrix2x2& item) {
    remove(item);
    return *this;
}

Matrix2x2Set Matrix2x2Set::operator|(const Matrix2x2Set& other) const {
    Matrix2x2Set res(*this);

    for (size_t i = 0; i < other.size_; ++i) {
        res.add(other.data_[i]);
    }

    return res;
}

Matrix2x2Set Matrix2x2Set::operator&(const Matrix2x2Set& other) const {
    Matrix2x2Set res;

    for (size_t i = 0; i < size_; ++i) {
        if (other.contains(data_[i])) {
            res.add(data_[i]);
        }
    }

    return res;
}

Matrix2x2Set Matrix2x2Set::operator-(const Matrix2x2Set& other) const {
    Matrix2x2Set res;

    for (size_t i = 0; i < size_; ++i) {
        if (!other.contains(data_[i])) {
            res.add(data_[i]);
        }
    }

    return res;
}

bool Matrix2x2Set::operator==(const Matrix2x2Set& other) const {
    if (size_ != other.size_) {
        return false;
    }

    for (size_t i = 0; i < size_; ++i) {
        if (!other.contains(data_[i])) {
            return false;
        }
    }

    return true;
}

bool Matrix2x2Set::operator!=(const Matrix2x2Set& other) const {
    return !(*this == other);
}

std::ostream& operator<<(std::ostream& os, const Matrix2x2Set& set) {
    os << "{";

    for (size_t i = 0; i < set.size_; ++i) {
        if (i != 0) {
            os << ",";
        }

        os << " " << set.data_[i];
    }

    os << " }";

    return os;
}
