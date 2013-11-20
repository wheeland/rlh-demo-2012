#ifndef __SYSTEM_JOB_H__
#define __SYSTEM_JOB_H__

#include "TerrainUtil/syncqueue.h"

class Job {
public:
	enum NotifyPolicy { INSTANTLY, BETWEEN_FRAME };
	NotifyPolicy notifyPolicy;
	
	virtual void run() = 0;
	virtual void done() = 0;
};

typedef SyncQueue<Job*> JobQueue;

#endif /* __SYSTEM_JOB_H__ */

