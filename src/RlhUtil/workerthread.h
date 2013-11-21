#ifndef __RLH_UTIL_WORKERTHREAD_H__
#define __RLH_UTIL_WORKERTHREAD_H__

#include "RlhUtil/job.h"
#include "RlhUtil/syncqueue.h"

#include <SDL/SDL.h>
#include <SDL/SDL_thread.h>


namespace RlhUtil {

class WorkerThread {
	protected:
		SDL_Thread *thread;
		RlhUtil::JobQueue &jobs;
		RlhUtil::JobQueue &finished;
		bool done;
		bool running;
		unsigned int startTime;
		unsigned int runTime;
	
		void run();
		static int threadFunc(void *data);

	public:
		WorkerThread(RlhUtil::JobQueue &jobQueue, RlhUtil::JobQueue &finishedQueue);
		~WorkerThread();
		
		void terminate(bool hard = false);
		void waitFor();
};

}

#endif /* __RLH_UTIL_WORKERTHREAD_H__ */

