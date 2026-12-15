#include "ConsoleOutput.hpp"
#include <cstdio>

namespace ConsoleOutput {

void printTask(const Task &task) {
  std::printf("  [id=%zu] \"%s\" (priority=%d, deadline=%lld)\n", task.id(),
              task.title().c_str(), task.priority(),
              static_cast<long long>(task.deadline()));
}

void printPending(const TaskScheduler &scheduler, const char *title) {
  std::printf("\n=== %s (count=%zu) ===\n", title, scheduler.pendingCount());
  std::vector<Task> ordered = scheduler.snapshotOrdered();
  if (ordered.empty()) {
    std::printf("  (empty)\n");
    return;
  }
  for (std::size_t i = 0; i < ordered.size(); ++i) {
    printTask(ordered[i]);
  }
}

void printExecutionLog(const std::vector<Task> &executed, const char *title) {
  std::printf("\n=== %s ===\n", title);
  if (executed.empty()) {
    std::printf("  (nothing executed)\n");
    return;
  }
  for (std::size_t i = 0; i < executed.size(); ++i) {
    std::printf("  step %zu ->", i + 1);
    printTask(executed[i]);
  }
}

} // namespace ConsoleOutput
