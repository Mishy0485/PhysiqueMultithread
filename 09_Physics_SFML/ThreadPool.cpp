#include "ThreadPool.h"

// Initialise all threads
ThreadPool::ThreadPool(){
	coreCount = std::thread::hardware_concurrency();
	if (!RetrieveCoreNumber(coreCount)) {
		coreCount = 1; 
		std::cout << "Running on Mono !" << std::endl; // a voir si return error
	}

	for (unsigned int _index = 0; _index < coreCount; _index++) {
		threads.emplace_back([&]() {
			WorkerLoop();
		});
	}
} 

// wait all finished
ThreadPool::~ThreadPool() {
	std::unique_lock<std::mutex> _lock(mutex);
	wakeUp.wait(_lock, [&]() {
		return tasks.empty() && runningTasks == 0;
	});

	for (std::thread& _thread : threads) {
		_thread.join();
	}
	threads.clear();
}


bool ThreadPool::RetrieveCoreNumber(const unsigned int _core)
{
	if (_core == 0) {
		return false;
	}
	return true;
}

// threadSafe
void ThreadPool::SubmitTask(std::function<void()>& _toDo){ 
	{
		std::lock_guard<std::mutex> _guard(mutex);
		tasks.push(move(_toDo));
		runningTasks++;
	}
	wakeUp.notify_one();
}

void ThreadPool::WorkerLoop(){
	while(true){

		std::function<void()> _task;
		{
			std::unique_lock<std::mutex> _lock(mutex);
			wakeUp.wait(_lock, [&]() {
				return !tasks.empty();
			});
			if (tasks.empty()) return;

			_task = std::move(tasks.front());
			runningTasks--;
		}

		_task();

		if (tasks.empty() && runningTasks == 0) {
			wakeUp.notify_all();
		}
	}
}
