#include "BinaryHeap.hpp"
#include "ConsoleOutput.hpp"
#include "HeapAlgorithms.hpp"
#include "Task.hpp"
#include "TaskScheduler.hpp"
#include <cstdio>
#include <cstdlib>
#include <functional>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

void check(bool condition, const char *message) {
  if (!condition) {
    std::printf("[FAIL] %s\n", message);
    std::exit(1);
  }
}

template <typename T, typename Compare>
bool isValidHeap(const BinaryHeap<T, Compare> &heap) {
  const std::vector<T> &data = heap.data();
  const Compare &comp = heap.comparator();
  for (std::size_t i = 1; i < data.size(); ++i) {
    std::size_t parent = (i - 1) / 2;
    if (comp(data[i], data[parent])) {
      return false;
    }
  }
  return true;
}

void testBinaryHeap() {
  BinaryHeap<int> minHeap;
  check(minHeap.empty() && minHeap.size() == 0, "Empty heap state");

  bool emptyPeekCaught = false;
  try {
    (void)minHeap.peek();
  } catch (const std::underflow_error &) {
    emptyPeekCaught = true;
  }
  check(emptyPeekCaught, "BinaryHeap::peek on empty throws");

  bool emptyPopCaught = false;
  try {
    (void)minHeap.pop();
  } catch (const std::underflow_error &) {
    emptyPopCaught = true;
  }
  check(emptyPopCaught, "BinaryHeap::pop on empty throws");

  minHeap.push(5);
  check(minHeap.size() == 1 && minHeap.peek() == 5, "Single element push/peek");
  check(minHeap.pop() == 5 && minHeap.empty(), "Single element pop");

  std::vector<int> values = {5, 1, 8, 3, 1, 4};
  for (std::size_t i = 0; i < values.size(); ++i) {
    minHeap.push(values[i]);
    check(isValidHeap(minHeap), "Heap invariant after push");
  }
  check(minHeap.size() == 6, "Heap size after pushes");
  check(minHeap.peek() == 1, "Min-heap peek");

  std::vector<int> popped;
  while (!minHeap.empty()) {
    popped.push_back(minHeap.pop());
    check(isValidHeap(minHeap), "Heap invariant after pop");
  }
  check(popped == std::vector<int>({1, 1, 3, 4, 5, 8}), "Min-heap pop order");

  BinaryHeap<int, std::greater<int>> maxHeap({2, 9, 4, 7});
  check(isValidHeap(maxHeap), "Max-heap invariant after buildHeap");
  check(maxHeap.pop() == 9 && maxHeap.pop() == 7, "Max-heap pop order");
  maxHeap.clear();
  check(maxHeap.empty() && maxHeap.size() == 0, "BinaryHeap::clear");

  BinaryHeap<std::string> strHeap;
  strHeap.push("banana");
  strHeap.push("apple");
  strHeap.push("cherry");
  check(strHeap.pop() == "apple" && strHeap.pop() == "banana" &&
            strHeap.pop() == "cherry",
        "String heap");

  auto byLengthDesc = [](const std::string &a, const std::string &b) {
    return a.size() > b.size();
  };
  BinaryHeap<std::string, decltype(byLengthDesc)> lenHeap(byLengthDesc);
  lenHeap.push("go");
  lenHeap.push("rust");
  lenHeap.push("c++");
  check(lenHeap.peek() == "rust", "Heap with custom lambda comparator");

  std::printf("[PASS] testBinaryHeap\n");
}

void testHeapAlgorithms() {
  std::vector<int> input = {4, 1, 7, 3, 9, 2};
  check(heapSort(input) == std::vector<int>({1, 2, 3, 4, 7, 9}),
        "heapSort ascending");
  check(heapSort(input, std::greater<int>{}) ==
            std::vector<int>({9, 7, 4, 3, 2, 1}),
        "heapSort descending");

  BinaryHeap<int> heap(input);
  std::vector<int> sortedCopy = drainSorted(heap);
  check(sortedCopy == std::vector<int>({1, 2, 3, 4, 7, 9}),
        "drainSorted result");
  check(heap.size() == 6, "drainSorted keeps original heap intact");

  BinaryHeap<int> evens = filterHeap(heap, [](int x) { return x % 2 == 0; });
  check(isValidHeap(evens), "filterHeap invariant");
  check(drainSorted(evens) == std::vector<int>({2, 4}), "filterHeap values");

  BinaryHeap<int, std::greater<int>> rebuilt =
      rebuildHeap(heap, std::greater<int>{});
  check(isValidHeap(rebuilt), "rebuildHeap invariant");
  check(rebuilt.peek() == 9, "rebuildHeap new top");

  std::printf("[PASS] testHeapAlgorithms\n");
}

void testTask() {
  Task t1(1, "Backup", 3, 1767225600);
  Task t2(1, "Backup", 3, 1767225600);
  Task t3(2, "Deploy", 5, 1767229200);
  check(t1 == t2 && t1 != t3, "Task equality");
  check(t1.id() == 1 && t1.title() == "Backup" && t1.priority() == 3 &&
            t1.deadline() == 1767225600,
        "Task getters");

  bool emptyTitleCaught = false;
  try {
    Task bad(1, "", 1, 1767225600);
  } catch (const std::invalid_argument &) {
    emptyTitleCaught = true;
  }
  check(emptyTitleCaught, "Empty task title throws");

  bool negativeDeadlineCaught = false;
  try {
    Task bad(1, "Test", 1, -1);
  } catch (const std::invalid_argument &) {
    negativeDeadlineCaught = true;
  }
  check(negativeDeadlineCaught, "Negative Unix epoch deadline throws");

  std::printf("[PASS] testTask\n");
}

void testTaskScheduler() {
  bool nullRuleCaught = false;
  try {
    TaskScheduler bad(nullptr);
  } catch (const std::invalid_argument &) {
    nullRuleCaught = true;
  }
  check(nullRuleCaught, "Empty initial rule throws");

  TaskScheduler scheduler(byPriority);
  check(!scheduler.hasPending() && scheduler.pendingCount() == 0,
        "Empty scheduler state");
  check(scheduler.snapshotOrdered().empty(), "Empty scheduler snapshot");
  check(scheduler.executeAll().empty(), "Empty scheduler executeAll");

  bool emptyNextCaught = false;
  try {
    (void)scheduler.nextTask();
  } catch (const std::underflow_error &) {
    emptyNextCaught = true;
  }
  check(emptyNextCaught, "Empty scheduler nextTask throws");

  bool emptyExecCaught = false;
  try {
    (void)scheduler.executeNext();
  } catch (const std::underflow_error &) {
    emptyExecCaught = true;
  }
  check(emptyExecCaught, "Empty scheduler executeNext throws");

  scheduler.setRule(byDeadline);
  scheduler.setRule(byPriority);

  bool setNullRuleCaught = false;
  try {
    scheduler.setRule(nullptr);
  } catch (const std::invalid_argument &) {
    setNullRuleCaught = true;
  }
  check(setNullRuleCaught, "setRule(nullptr) throws");

  Task t1(1, "Log rotation", 1, 1767225600);
  Task t2(2, "DB migration", 10, 1767312000);
  Task t3(3, "Cache warmup", 5, 1767229200);
  Task t4(4, "Health check", 5, 1767232800);

  scheduler.addTask(t1);
  scheduler.addTask(t2);
  scheduler.addTask(t3);
  scheduler.addTask(t4);

  check(scheduler.hasPending() && scheduler.pendingCount() == 4,
        "Scheduler count after adds");

  bool duplicateIdCaught = false;
  try {
    scheduler.addTask(Task(2, "Duplicate", 99, 1767225600));
  } catch (const std::logic_error &) {
    duplicateIdCaught = true;
  }
  check(duplicateIdCaught, "Duplicate task id throws");

  check(scheduler.nextTask().id() == 2, "nextTask byPriority");
  check(scheduler.pendingCount() == 4, "nextTask does not remove task");

  std::vector<Task> orderByPrio = scheduler.snapshotOrdered();
  check(orderByPrio.size() == 4 && orderByPrio[0].id() == 2 &&
            orderByPrio[1].id() == 3 && orderByPrio[2].id() == 4 &&
            orderByPrio[3].id() == 1,
        "Order byPriority with id tie-breaking");

  scheduler.setRule(byDeadline);
  check(scheduler.nextTask().id() == 1,
        "nextTask changes after switching to byDeadline");

  std::vector<Task> orderByDeadline = scheduler.snapshotOrdered();
  check(orderByDeadline.size() == 4 && orderByDeadline[0].id() == 1 &&
            orderByDeadline[1].id() == 3 && orderByDeadline[2].id() == 4 &&
            orderByDeadline[3].id() == 2,
        "Order byDeadline");

  Task first = scheduler.executeNext();
  check(first.id() == 1 && scheduler.pendingCount() == 3,
        "executeNext removes top task");
  check(scheduler.nextTask().id() == 3, "New top after executeNext");

  scheduler.addTask(Task(1, "Reused id after completion", 2, 1767226000));
  check(scheduler.pendingCount() == 4, "Id can be reused after task execution");

  std::vector<Task> rest = scheduler.executeAll();
  check(rest.size() == 4 && !scheduler.hasPending() &&
            scheduler.pendingCount() == 0,
        "executeAll drains scheduler");
  check(rest[0].id() == 1 && rest[1].id() == 3 && rest[2].id() == 4 &&
            rest[3].id() == 2,
        "executeAll execution order");

  std::printf("[PASS] testTaskScheduler\n");
}

void runDemo() {
  TaskScheduler scheduler(byPriority);

  scheduler.addTask(Task(1, "Send alert email", 2, 1767225600));
  scheduler.addTask(Task(2, "Refactor billing", 9, 1767484800));
  scheduler.addTask(Task(3, "Fix SSL cert", 5, 1767229200));
  scheduler.addTask(Task(4, "Write tests", 5, 1767312000));

  ConsoleOutput::printPending(scheduler, "DEMO: Queue ordered by PRIORITY");

  std::printf("\nNext task without removal:\n");
  ConsoleOutput::printTask(scheduler.nextTask());

  scheduler.setRule(byDeadline);
  ConsoleOutput::printPending(
      scheduler, "DEMO: Same queue reordered by DEADLINE (Unix epoch)");

  std::vector<Task> executed = scheduler.executeAll();
  ConsoleOutput::printExecutionLog(
      executed, "DEMO: Sequential execution under DEADLINE rule");

  ConsoleOutput::printPending(scheduler,
                              "DEMO: Queue after executing all tasks");
}

} // namespace

int main() {
  testBinaryHeap();
  testHeapAlgorithms();
  testTask();
  testTaskScheduler();

  std::printf("\nAll tests passed!\n");

  runDemo();
  return 0;
}
