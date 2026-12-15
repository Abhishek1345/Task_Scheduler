#include<iostream>
#include<vector>
#include<mutex>
#include<thread>

using namespace std;
int count=0;
mutex m;
void work(int id){
    lock_guard<mutex> lock(m);
   for(int i=0;i<100000;i++){
     
      ++count;

   }
}

int main(){
    vector<thread> threads;
    for(int i=0;i<4;i++){
      threads.emplace_back(work,i);
    }
    for(auto& t:threads){
      
      t.join();
      
    }
    cout<<count;
}