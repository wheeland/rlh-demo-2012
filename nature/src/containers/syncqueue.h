#ifndef __SYNCQUEUE_H__
#define __SYNCQUEUE_H__

#include <queue>
#include <SDL/SDL.h>
#include <SDL/SDL_thread.h>

#include <cstdio>

template <typename T> class SyncQueue {
protected:
	std::queue<T> queue;
	SDL_mutex *mutex;
	SDL_sem *available;

public:
	void add(T item) {
		SDL_mutexP(mutex);
		queue.push(item);
		SDL_mutexV(mutex);
		SDL_SemPost(available);
	};
	
	T get() {
		SDL_SemWait(available);
		SDL_mutexP(mutex);
		T item = queue.front();
		queue.pop();
		SDL_mutexV(mutex);
		return item;
	};
	
	bool tryGet(T &dest, int timeout) {
		if (timeout < 0) {
			dest = get();
			return true;
		}
		
		if (SDL_SemWaitTimeout(available, timeout) == 0) {
			SDL_mutexP(mutex);
			dest = queue.front();
			queue.pop();
			SDL_mutexV(mutex);
			return true;
		}
		
		return false;
	};
	
	SyncQueue() {
		mutex = SDL_CreateMutex();
		available = SDL_CreateSemaphore(0);
	};
	
	~SyncQueue() {
		T remove;
		while (tryGet(remove, 0));
		SDL_DestroyMutex(mutex);
		SDL_DestroySemaphore(available);
	};
};


#endif /* __SYNCQUEUE_H__ */

