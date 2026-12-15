#pragma once

#include "BinaryHeap.hpp"
#include "Task.hpp"
#include <cstddef>
#include <unordered_set>
#include <vector>

class TaskScheduler {
public:
  explicit TaskScheduler(TaskRule rule);

  void addTask(const Task &task);
  const Task &nextTask() const;
  Task executeNext();
  std::vector<Task> executeAll();

  void setRule(TaskRule newRule);

  std::size_t pendingCount() const;
  bool hasPending() const;
  std::vector<Task> snapshotOrdered() const;

private:
  BinaryHeap<Task, TaskRule> queue_;
  std::unordered_set<std::size_t> activeIds_;
};
