#pragma once
#include<iostream>
#include<thread>
#include<queue>
#include<functional>
#include<condition_variable>

class ThreadPool{
	std::queue<std::function<void()>> _task; // queue de fonction à exécuter
	std::condition_variable _wakeUp;// condVar
	int _runningTasks = 0;// runninTask

	ThreadPool(); // constructeur 
	~ThreadPool();// destructeur stopToken
	
	void SubmitTask(std::function<void()>& _task);// void SubmitTask();
	void WorkerLoop();// WorkerLoop();
};

