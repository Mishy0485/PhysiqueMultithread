/*
// Initialise all threads
ThreadPool::ThreadPool(unsigned int n){
	if (!RetrieveCoreNumber(n)) {
		n = 1; 
		std::cout << "Running on Mono !" << std::endl; // a voir si return error
	}

	for (unsigned int _index = 0; _index < n; _index++) {
		threads.emplace_back([this]() {
			WorkerLoop();
		});
	}
} 

// wait all finished
ThreadPool::~ThreadPool() {
	{
		std::lock_guard<std::mutex> _lock(mutex);
		isDone = true;
	}
	wakeUp.notify_all();

	for (std::thread& _thread : threads) {
		_thread.join();
	}
	threads.clear();
}


bool ThreadPool::RetrieveCoreNumber(const unsigned int _cores)
{
	if (_cores == 0) {
		return false;
	} 
	return true;
}

// threadSafe
void ThreadPool::SubmitTask(std::function<void()> _toDo){ 
	{
		std::lock_guard<std::mutex> _guard(mutex);
		tasks.push(std::move(_toDo));
	}
	wakeUp.notify_one();
}

void ThreadPool::WorkerLoop(){
	while(true){

		std::function<void()> _task;
		{
			std::unique_lock<std::mutex> _lock(mutex);
			wakeUp.wait(_lock, [&]() {
				return !tasks.empty() || isDone;
			});
			if (tasks.empty()) return;

			_task = std::move(tasks.front());
			tasks.pop();
		}

		_task();
	}
}




#pragma once
#include<iostream>
#include<thread>
#include<queue>
#include<mutex>
#include<functional>
#include<stop_token> // jthread only
#include<condition_variable>

class ThreadPool {
private:
	std::queue<std::function<void()>> tasks;
	std::condition_variable wakeUp;
	std::mutex mutex;
	bool isDone = false;
	std::vector<std::thread> threads;

public:
	ThreadPool(unsigned int n = std::thread::hardware_concurrency()); // constructeur 
	~ThreadPool();// destructeur  | stopToken only jthread

	bool RetrieveCoreNumber(const unsigned int _core);
	void SubmitTask(std::function<void()> _task);
	void WorkerLoop();
};

// TEST : MAISON*/
