#ifndef __WORKERTHREAD_H__
#define __WORKERTHREAD_H__


#include "job.h"
#include <containers/syncqueue.h>

#include <SDL/SDL.h>
#include <SDL/SDL_thread.h>


class WorkerThread {
protected:
	SDL_Thread *thread;
	JobQueue &jobs;
	JobQueue &finished;
	bool done;
	
	static int run(void *data) {
		WorkerThread *thread = (WorkerThread*) data;
		
		while (!thread->done) {
			Job *job = thread->jobs.get();
			job->run();
			if (job->notifyPolicy == Job::INSTANTLY) {
				job->done();
				delete job;
			} else {
				thread->finished.add(job);
			}
		}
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
	
	void terminate() {
		done = true;
		SDL_KillThread(thread);
	};
};


#endif /* __WORKERTHREAD_H__ */

