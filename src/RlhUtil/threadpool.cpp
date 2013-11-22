#include "threadpool.h"


namespace RlhUtil {

ThreadPool::ThreadPool(int threadCount, const std::string &n) {
	name = n;
	
	for (int i = 0; i < threadCount; i++) {
		workerThreads.push_back(new WorkerThread(todo, done, name));
	}
}


ThreadPool::~ThreadPool() {
	for (int i = 0; i < workerThreads.size(); i++) {
		delete workerThreads[i];
	}
}


void ThreadPool::submit(Job *job) {
	todo.add(job);
}


void ThreadPool::finishJobs() {
	Job *job;
	
	while (done.tryGet(job))
		job->done();
}


void ThreadPool::discardJobs() {
	Job *job;
	
	while (done.tryGet(job))
		;
}


void ThreadPool::stop() {
	for (int i = 0; i < workerThreads.size(); i++) {
		workerThreads[i]->terminate(true);
	}
	
	SDL_CreateThread(guardianThreadFunc, this);
}


int ThreadPool::guardianThreadFunc(void *group) {
	ThreadPool *tg = (ThreadPool*) group;
	
	for (int i = 0; i < tg->workerThreads.size(); i++) {
		tg->workerThreads[i]->waitFor();
	}
	
	delete tg;
	
	return 0;
}

}
