#include <atomic>
#include <chrono>
#include <thread>

struct SpinLock {
public:
  void lock() {
    while (flag.test_and_set()) {
    }
  }

  void unlock() { flag.clear(); }

private:
  std::atomic_flag flag;
};

SpinLock spin{};

void workOnResource() {
  using namespace std::chrono_literals;
  spin.lock();
  // shared resource
  // now try keeping about 2 seconds
  std::this_thread::sleep_for(2000ms);
  spin.unlock();
}

int main() {
  std::thread t1{workOnResource};
  std::thread t2{workOnResource};

  t1.join();
  t2.join();
}
