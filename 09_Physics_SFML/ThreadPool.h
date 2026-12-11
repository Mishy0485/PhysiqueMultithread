#pragma once
#include<iostream>
#include<thread>
#include<queue>
#include<mutex>
#include<functional>
#include<stop_token> // jthread only
#include<condition_variable>

class ThreadPool{
private:
	std::queue<std::function<void()>> tasks; 
	std::vector<std::thread> threads;
	std::condition_variable wakeUp;
	std::mutex mutex;
	unsigned int coreCount = 0;
	int runningTasks = 0;

public:
	ThreadPool(); // constructeur 
	~ThreadPool();// destructeur stopToken
	
	bool RetrieveCoreNumber(const unsigned int _core);
	void SubmitTask(std::function<void()>& _task);
	void WorkerLoop();
};

// TEST : MAISON

