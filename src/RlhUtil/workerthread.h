#ifndef __RLH_UTIL_WORKERTHREAD_H__
#define __RLH_UTIL_WORKERTHREAD_H__

#include "RlhUtil/syncqueue.h"

#include <string>
#include <SDL/SDL.h>
#include <SDL/SDL_thread.h>


namespace RlhUtil {

class Job {
	public:
		enum NotifyPolicy { INSTANTLY, BETWEEN_FRAME };
		NotifyPolicy notifyPolicy;
	
		virtual void run() = 0;
		virtual void done() = 0;
};

typedef RlhUtil::SyncQueue<Job*> JobQueue;

class WorkerThread {
	protected:
		SDL_Thread *thread;
		RlhUtil::JobQueue &jobs;
		RlhUtil::JobQueue &finished;
		bool done;
		bool running;
		unsigned int startTime;
		unsigned int runTime;
		
		std::string name;
	
		void run();
		static int threadFunc(void *data);

	public:
		WorkerThread(JobQueue &jobQueue, JobQueue &finishedQueue, const std::string &n = "");
		~WorkerThread();
		
		void terminate(bool hard = false);
		void waitFor();
};

}

#endif /* __RLH_UTIL_WORKERTHREAD_H__ */

