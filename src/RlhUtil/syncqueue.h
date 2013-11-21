#ifndef __RLH_UTIL_SYNCQUEUE_H__
#define __RLH_UTIL_SYNCQUEUE_H__

#include <SDL/SDL.h>
#include <SDL/SDL_thread.h>


namespace RlhUtil {

template <typename T> class SyncQueue {
	protected:
		struct Element {
			Element(const T& val) : next(0), value(val) {};
			Element *next;
			T value;
		};
	
		Element *head;
		Element *tail;
	
		SDL_mutex *mutex;
		SDL_sem *available;

	public:
		SyncQueue()
			: head(0), tail(0), mutex(SDL_CreateMutex()), available(SDL_CreateSemaphore(0))
		{};
	
		~SyncQueue() {
			T remove;
			while (tryGet(remove, 0));
			SDL_DestroyMutex(mutex);
			SDL_DestroySemaphore(available);
		};
	
		void add(const T& item) {
			SDL_mutexP(mutex);
		
			Element *newElem = new Element(item);
			if (tail)
				tail = (tail->next = newElem);
			else
				head = tail = newElem;
			
			SDL_mutexV(mutex);
			SDL_SemPost(available);
		};
	
		void popHead(T &dest) {
			dest = head->value;
			Element *oldHead = head;
			if (tail == head)
				tail = 0;
			head = head->next;
			delete oldHead;
		};
	
		T get() {
			SDL_SemWait(available);
			SDL_mutexP(mutex);
			T result;
			popHead(result);
			SDL_mutexV(mutex);
		
			return result;
		};
	
		bool tryGet(T &dest, int timeout = 0) {
			if (timeout < 0) {
				dest = get();
				return true;
			}
		
			if (SDL_SemWaitTimeout(available, timeout) == 0) {
				SDL_mutexP(mutex);
				popHead(dest);
				SDL_mutexV(mutex);
				return true;
			}
		
			return false;
		};
};


}

#endif /* __RLH_UTIL_SYNCQUEUE_H__ */

