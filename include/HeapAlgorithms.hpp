#pragma once

#include "BinaryHeap.hpp"
#include <vector>

template <typename T, typename Compare>
std::vector<T> drainSorted(BinaryHeap<T, Compare> heap) {
  std::vector<T> result;
  result.reserve(heap.size());
  while (!heap.empty()) {
    result.push_back(heap.pop());
  }
  return result;
}

template <typename T, typename OldCompare, typename NewCompare>
BinaryHeap<T, NewCompare> rebuildHeap(BinaryHeap<T, OldCompare> heap,
                                      NewCompare newComp) {
  return BinaryHeap<T, NewCompare>(heap.release(), newComp);
}

template <typename T, typename Compare, typename Predicate>
BinaryHeap<T, Compare> filterHeap(const BinaryHeap<T, Compare> &heap,
                                  Predicate pred) {
  std::vector<T> matched;
  const std::vector<T> &items = heap.data();
  for (std::size_t i = 0; i < items.size(); ++i) {
    if (pred(items[i])) {
      matched.push_back(items[i]);
    }
  }
  return BinaryHeap<T, Compare>(matched, heap.comparator());
}

template <typename T, typename Compare = std::less<T>>
std::vector<T> heapSort(std::vector<T> items, Compare comp = Compare{}) {
  BinaryHeap<T, Compare> heap(items, comp);
  return drainSorted(heap);
}
