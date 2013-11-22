#ifndef __RLH_UTIL_THREADPOOL_H__
#define __RLH_UTIL_THREADPOOL_H__

#include <vector>
#include <string>

#include "RlhUtil/syncqueue.h"
#include "RlhUtil/workerthread.h"


namespace RlhUtil {

class ThreadPool
{
	public:
		ThreadPool(int threadCount, const std::string &name = "");
		~ThreadPool();
		
		void submit(Job *job);

		void finishJobs();
		void discardJobs();
		
		void stop();
		
	private:
		static int guardianThreadFunc(void *group);
	
		std::vector<WorkerThread*> workerThreads;
		
		JobQueue todo;
		JobQueue done;
		std::string name;
};

}

#endif /* __RLH_UTIL_THREADPOOL_H__ */

