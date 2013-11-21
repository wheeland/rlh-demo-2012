#ifndef __RLH_UTIL_JOB_H__
#define __RLH_UTIL_JOB_H__

#include "RlhUtil/syncqueue.h"

namespace RlhUtil {

class Job {
	public:
		enum NotifyPolicy { INSTANTLY, BETWEEN_FRAME };
		NotifyPolicy notifyPolicy;
	
		virtual void run() = 0;
		virtual void done() = 0;
};

typedef RlhUtil::SyncQueue<Job*> JobQueue;

}


#endif /* __RLH_UTIL_JOB_H__ */
