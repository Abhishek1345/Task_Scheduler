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
    explicit ThreadPool(size_t n=thread::hardware_concurrency()){
        if(n==0)
          n=1;
        for(int i=0;i<n;i++)
        workers.emplace_back([this]{
            this->run();
        });
    }
     ThreadPool(const ThreadPool&) = delete;
    ThreadPool& operator=(const ThreadPool&) = delete;
    ~ThreadPool(){
      shutdown();
    }
    void enqueue(function<void()> job){
        {
          lock_guard<mutex> lg(mt);
          if(stop) throw runtime_error("Thread pool no longer active");
          jobs.push(move(job));

        }
        cv.notify_one();

    }
    void shutdown(){
      {
        lock_guard<mutex> lg(mt);
        if(stop) return;
        stop=true;

      }
      cv.notify_all();
      for(auto& t:workers){
        if(t.joinable())
        t.join();
      }
    }
    private:
     void run(){
         function<void()> job;
         while(true){
          {
            unique_lock<mutex> ul(mt);
            cv.wait(ul,[this]{return stop || !jobs.empty();});
            if(stop && jobs.empty())return;
            job=move(jobs.front());
            jobs.pop();
          }
          job();
         }
     }
     mutex mt;
     bool stop=false;
     condition_variable cv;
     queue<function<void()>> jobs;
     vector<thread> workers;
};