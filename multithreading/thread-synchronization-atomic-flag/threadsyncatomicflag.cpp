#include <atomic>
#include <chrono>
#include <iostream>
#include <print>
#include <thread>
#include <vector>

std::vector<int> myVec{};
std::atomic_flag atomicFlag{};

void prepareWork() {
  myVec.insert(myVec.end(), {0, 1, 0, 3});
  std::println("Sender: Data prepared.");
  atomicFlag.test_and_set();
  atomicFlag.notify_one();
}

void completeWork() {
  std::println("Waiter: Waiting for data.");
  atomicFlag.wait(false);
  /**
   * Remember that flag is set by thread that "grabs" flag, then later calls atomicFlag.wait(false) is interpreted as:
   * atomicFlag is set => can mean "stop waiting"
   * void wait( bool old, std::memory_order order = std::memory_order_seq_cst ) const volatile noexcept;
   * old-the value to check the atomic_flag's object no longer contains
   *
   * If this is done before flag is "grabbed" then false == flag, so it will block until it isn't, the performs the check again
   * as per the idea of "Behaves as if it repeatedly performs the following steps:"...
   *
   * wait blocks until flag is "taken" or "true" then b is different so then unblocks
   *
   * aka only unblocks if atomicFlag is equal to true
   */
  myVec[2] = 2; // Do something
  std::println("Waiter: complete the work.");
  std::println("{}", myVec);
}

int main() {
  std::cout << "\n";
  std::thread t1(prepareWork);
  std::thread t2(completeWork);

  t1.join();
  t2.join();
  std::cout << "\n";
}
