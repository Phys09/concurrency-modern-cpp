#include <atomic>

void f() {
  // std::atomic_flag flag = ATOMIC_FLAG_INIT; // Must be done this way for C++11
  std::atomic_flag flag{}; // Can be uniform initialized in cpp20 to set flag to false state

  flag.clear();
  flag.test_and_set();  // Set flag and return old value
  bool v = flag.test(); // Return value of flag c++20
  flag.notify_one();    // Notify one thread waiting on atomic flag
  flag.notify_all();    // Notify all threads waiting on atomic flag
  bool b{false};
  flag.wait(b); // Block until next notification or spurious wakeup. Then unblock if flag != b
  // Interpretable as:
  //   if (flag == b) {/* block until notified or unblocked spuriously */}
  //   if (flag != b) {returns}
}

int main() { f(); }
