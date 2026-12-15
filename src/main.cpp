#include <chrono>
#include <condition_variable>
#include <iostream>
#include <mutex>
#include <queue>
#include <thread>

std::queue<int> q;
std::mutex m;
std::condition_variable cv;
bool done = false;

void consumer(int id) {
    for (;;) {
        std::unique_lock<std::mutex> lk(m);
        cv.wait(lk, [] { return done || !q.empty(); });
        if (done && q.empty()) return;
        int item = q.front();
        q.pop();
        lk.unlock();
        std::cout << "got " << item << " from consumer " << id << "\n";
    }
}

int main() {
    std::thread t1(consumer,1);
    std::thread t2(consumer,2);


    for (int i = 1; i <= 5; ++i) {
        {
            std::lock_guard<std::mutex> lk(m);
            q.push(i);
        }
        cv.notify_one();
        std::this_thread::sleep_for(std::chrono::milliseconds(300));
    }

    {
        std::lock_guard<std::mutex> lk(m);
        done = true;
    }
    cv.notify_all();
    t1.join();
    t2.join();
}