#include "RlhUtil/syncqueue.h"
#include "RlhUtil/workerthread.h"

#include <SDL/SDL.h>
#include <SDL/SDL_thread.h>
#include <map>


namespace RlhUtil {


void WorkerThread::run() {
	running = true;
	startTime = SDL_GetTicks();
	runTime = 0;
	
	while (!done) {
		RlhUtil::Job *job = jobs.get();
	
		// job==NULL -> kill thread
		if (job == NULL)
			break;

		int start = SDL_GetTicks();
		job->run();

		if (!done) {
			if (job->notifyPolicy == RlhUtil::Job::INSTANTLY) {
				job->done();
				delete job;
			} else {
				finished.add(job);
			}
		}
		runTime += (SDL_GetTicks()-start);
	}

	running = false;
}


int WorkerThread::threadFunc(void *data) {
	WorkerThread *thread = (WorkerThread*) data;
	thread->run();
	return 0;
}


WorkerThread::WorkerThread(JobQueue &jobQueue, JobQueue &finishedQueue, const std::string &n)
	: jobs(jobQueue), finished(finishedQueue), name(n)
{
	done = false;
	thread = SDL_CreateThread(threadFunc, this);
}


WorkerThread::~WorkerThread() {
	if (running)
		terminate();
}


void WorkerThread::terminate(bool hard) {
	done = true;
	jobs.add(NULL);
}


void WorkerThread::waitFor() {
	SDL_WaitThread(thread, NULL);
}

}

