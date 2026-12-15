#pragma once

#include "Task.hpp"
#include "TaskScheduler.hpp"
#include <vector>

namespace ConsoleOutput {

void printTask(const Task &task);
void printPending(const TaskScheduler &scheduler, const char *title);
void printExecutionLog(const std::vector<Task> &executed, const char *title);

} // namespace ConsoleOutput
