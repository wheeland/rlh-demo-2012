#ifndef __WORKERTHREAD_H__
#define __WORKERTHREAD_H__


#include "TerrainUtil/job.h"
#include "TerrainUtil/syncqueue.h"

#include <SDL/SDL.h>
#include <SDL/SDL_thread.h>


class WorkerThread {
protected:
	SDL_Thread *thread;
	JobQueue &jobs;
	JobQueue &finished;
	bool done;
	bool running;
	unsigned int startTime;
	unsigned int runTime;
	
	void run() {
		running = true;
		startTime = SDL_GetTicks();
		runTime = 0;
		
		while (!done) {
			Job *job = jobs.get();
			
			// job==NULL -> kill thread
			if (job == NULL)
				break;

			int start = SDL_GetTicks();
			job->run();
		
			if (!done) {
				if (job->notifyPolicy == Job::INSTANTLY) {
					job->done();
					delete job;
				} else {
					finished.add(job);
				}
			}
			runTime += (SDL_GetTicks()-start);
		}
		
		running = false;
	};
	
	static int threadFunc(void *data) {
		WorkerThread *thread = (WorkerThread*) data;
		thread->run();
		return 0;
	};

public:
	WorkerThread(JobQueue &jobQueue, JobQueue &finishedQueue)
		: jobs(jobQueue), finished(finishedQueue)
	{
		done = false;
		thread = SDL_CreateThread(threadFunc, this);
	};
	
	~WorkerThread() {
		if (running)
			terminate();
	};
	
//	void terminate(bool printInfo = false) {
//		done = true;
//		int totalTime = SDL_GetTicks() - startTime;
//		
//		if (printInfo) {
//			printf("WorkerThread: %d%% load in %d.%03d seconds.\n",
//					(runTime*100) / totalTime, totalTime/1000, totalTime%1000);
//		}
//		
//		SDL_KillThread(thread);
//	};
	
	void terminate(bool hard = false) {
		done = true;
		jobs.add(NULL);
	};
	
	void waitFor() {
		SDL_WaitThread(thread, NULL);
	};
};


#endif /* __WORKERTHREAD_H__ */

