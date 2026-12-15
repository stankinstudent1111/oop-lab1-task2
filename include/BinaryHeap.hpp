#pragma once

#include <cstddef>
#include <functional>
#include <stdexcept>
#include <utility>
#include <vector>

template <typename T, typename Compare = std::less<T>> class BinaryHeap {
public:
  BinaryHeap() = default;

  explicit BinaryHeap(Compare comp) : comp_(comp) {}

  BinaryHeap(std::vector<T> items, Compare comp = Compare{})
      : data_(items), comp_(comp) {
    buildHeap();
  }

  void push(const T &value) {
    data_.push_back(value);
    siftUp(data_.size() - 1);
  }

  const T &peek() const {
    if (data_.empty()) {
      throw std::underflow_error("BinaryHeap is empty");
    }
    return data_[0];
  }

  T pop() {
    if (data_.empty()) {
      throw std::underflow_error("BinaryHeap is empty");
    }

    T topValue = data_[0];

    if (data_.size() > 1) {
      data_[0] = data_.back();
      data_.pop_back();
      siftDown(0);
    } else {
      data_.pop_back();
    }

    return topValue;
  }

  std::size_t size() const { return data_.size(); }

  bool empty() const { return data_.empty(); }

  void clear() { data_.clear(); }

  const Compare &comparator() const { return comp_; }

  const std::vector<T> &data() const { return data_; }

  std::vector<T> release() {
    std::vector<T> result = data_;
    data_.clear();
    return result;
  }

private:
  std::vector<T> data_;
  Compare comp_{};

  void siftUp(std::size_t index) {
    while (index > 0) {
      std::size_t parent = (index - 1) / 2;

      if (!comp_(data_[index], data_[parent])) {
        break;
      }

      std::swap(data_[index], data_[parent]);
      index = parent;
    }
  }

  void siftDown(std::size_t index) {
    std::size_t count = data_.size();

    while (true) {
      std::size_t left = 2 * index + 1;
      std::size_t right = 2 * index + 2;
      std::size_t best = index;

      if (left < count && comp_(data_[left], data_[best])) {
        best = left;
      }
      if (right < count && comp_(data_[right], data_[best])) {
        best = right;
      }

      if (best == index) {
        break;
      }

      std::swap(data_[index], data_[best]);
      index = best;
    }
  }

  void buildHeap() {
    if (data_.size() <= 1) {
      return;
    }

    for (std::size_t i = data_.size() / 2; i > 0; --i) {
      siftDown(i - 1);
    }
  }
};
