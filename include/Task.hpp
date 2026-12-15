#pragma once

#include <cstddef>
#include <cstdint>
#include <functional>
#include <string>

class Task {
public:
  Task(std::size_t id, std::string title, int priority, std::int64_t deadline);

  std::size_t id() const;
  const std::string &title() const;
  int priority() const;
  std::int64_t deadline() const;

  bool operator==(const Task &other) const;
  bool operator!=(const Task &other) const;

private:
  std::size_t id_;
  std::string title_;
  int priority_;
  std::int64_t deadline_;
};

using TaskRule = std::function<bool(const Task &, const Task &)>;

bool byPriority(const Task &a, const Task &b);
bool byDeadline(const Task &a, const Task &b);
