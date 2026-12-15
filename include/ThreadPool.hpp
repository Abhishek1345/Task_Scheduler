#pragma once
#include<mutex>
#include<thread>
#include<functional>
#include<condition_variable>
#include<queue>
#include<vector>
#include<stdexcept>

using namespace std;

class ThreadPool{
   public:
    ThreadPool(size_t n=thread::hardware_concurrency()){
        if(n==0)
          n=1;
        for(int i=0;i<n;i++)
        workers.emplace_back([this]{
            this->run();
        });
    }
    void enqueue(function<void()> job){
        {
          lock_guard<mutex> lg(mt);
          if(stop) throw runtime_error("Thread pool no longer active");
          jobs.push(move(job));

        }
        cv.notify_one();

    }
    private:
     void run(){

     }
     mutex mt;
     bool stop=false;
     condition_variable cv;
     queue<function<void()>> jobs;
     vector<thread> workers;
};