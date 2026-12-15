#include "Task.hpp"
#include <stdexcept>

Task::Task(std::size_t id, std::string title, int priority,
           std::int64_t deadline)
    : id_(id), title_(title), priority_(priority), deadline_(deadline) {
  if (title_.empty()) {
    throw std::invalid_argument("Task title cannot be empty");
  }
  if (deadline_ < 0) {
    throw std::invalid_argument("Task deadline cannot be negative");
  }
}

std::size_t Task::id() const { return id_; }

const std::string &Task::title() const { return title_; }

int Task::priority() const { return priority_; }

std::int64_t Task::deadline() const { return deadline_; }

bool Task::operator==(const Task &other) const {
  return id_ == other.id_ && title_ == other.title_ &&
         priority_ == other.priority_ && deadline_ == other.deadline_;
}

bool Task::operator!=(const Task &other) const { return !(*this == other); }

bool byPriority(const Task &a, const Task &b) {
  if (a.priority() != b.priority()) {
    return a.priority() > b.priority();
  }
  return a.id() < b.id();
}

bool byDeadline(const Task &a, const Task &b) {
  if (a.deadline() != b.deadline()) {
    return a.deadline() < b.deadline();
  }
  return a.id() < b.id();
}
