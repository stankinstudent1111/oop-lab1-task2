#include "TaskScheduler.hpp"
#include "HeapAlgorithms.hpp"
#include <stdexcept>

TaskScheduler::TaskScheduler(TaskRule rule) : queue_(rule) {
  if (!queue_.comparator()) {
    throw std::invalid_argument("Ordering rule cannot be empty");
  }
}

void TaskScheduler::addTask(const Task &task) {
  if (activeIds_.count(task.id()) > 0) {
    throw std::logic_error("Task with this id already exists in scheduler");
  }
  queue_.push(task);
  activeIds_.insert(task.id());
}

const Task &TaskScheduler::nextTask() const {
  if (queue_.empty()) {
    throw std::underflow_error("Scheduler has no pending tasks");
  }
  return queue_.peek();
}

Task TaskScheduler::executeNext() {
  if (queue_.empty()) {
    throw std::underflow_error("Scheduler has no pending tasks");
  }
  Task task = queue_.pop();
  activeIds_.erase(task.id());
  return task;
}

std::vector<Task> TaskScheduler::executeAll() {
  std::vector<Task> executed;
  executed.reserve(queue_.size());
  while (!queue_.empty()) {
    executed.push_back(executeNext());
  }
  return executed;
}

void TaskScheduler::setRule(TaskRule newRule) {
  if (!newRule) {
    throw std::invalid_argument("Ordering rule cannot be empty");
  }
  queue_ = rebuildHeap(queue_, newRule);
}

std::size_t TaskScheduler::pendingCount() const { return queue_.size(); }

bool TaskScheduler::hasPending() const { return !queue_.empty(); }

std::vector<Task> TaskScheduler::snapshotOrdered() const {
  return drainSorted(queue_);
}
