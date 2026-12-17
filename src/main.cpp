#include <atomic>
#include <chrono>
#include <iostream>
#include <thread>
#include "ThreadPool.hpp"
using namespace std;
int main() {
    atomic<int> count{0};
    {
        ThreadPool pool(4);
        for (int i = 0; i < 20; ++i) {
            pool.enqueue([i, &count] {
                this_thread::sleep_for(chrono::milliseconds(200));
                ++count;
                cout<<"job "<<i<<" on "<<this_thread::get_id()<<"\n";
            });
        }
    }
    std::cout<<"completed: "<<count<< "\n";
}