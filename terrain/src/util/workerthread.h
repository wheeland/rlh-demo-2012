#ifndef __WORKERTHREAD_H__
#define __WORKERTHREAD_H__


#include "job.h"
#include <util/syncqueue.h>

#include <SDL/SDL.h>
#include <SDL/SDL_thread.h>


class WorkerThread {
protected:
	SDL_Thread *thread;
	JobQueue &jobs;
	JobQueue &finished;
	bool done;
	unsigned int startTime;
	unsigned int runTime;
	
	static int run(void *data) {
		WorkerThread *thread = (WorkerThread*) data;
		thread->startTime = SDL_GetTicks();
		thread->runTime = 0;
		
		while (!thread->done) {
			Job *job = thread->jobs.get();
			
			int start = SDL_GetTicks();
			job->run();
			if (job->notifyPolicy == Job::INSTANTLY) {
				job->done();
				delete job;
			} else {
				thread->finished.add(job);
			}
			thread->runTime += (SDL_GetTicks()-start);
		}

		return 0;
	};

public:
	WorkerThread(JobQueue &jobQueue, JobQueue &finishedQueue)
		: jobs(jobQueue), finished(finishedQueue)
	{
		done = false;
		thread = SDL_CreateThread(run, this);
	};
	
	~WorkerThread() {
		terminate();
	};
	
	void terminate(bool printInfo = false) {
		done = true;
		int totalTime = SDL_GetTicks() - startTime;
		
		if (printInfo) {
			printf("WorkerThread: %d%% load in %d.%03d seconds.\n",
					(runTime*100) / totalTime, totalTime/1000, totalTime%1000);
		}
		
		SDL_KillThread(thread);
	};
};


#endif /* __WORKERTHREAD_H__ */

