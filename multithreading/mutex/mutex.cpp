#include <chrono>
#include <mutex>
#include <thread>

std::mutex mut;

void workOnResource() {
  using namespace std::chrono_literals;
  mut.lock();
  std::this_thread::sleep_for(5000ms);
  mut.unlock();
}

int main() {
  std::thread t1{workOnResource};
  std::thread t2{workOnResource};

  t1.join();
  t2.join();
}
