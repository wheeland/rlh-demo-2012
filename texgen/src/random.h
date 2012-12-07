#ifndef __RANDOM_H__
#define __RANDOM_H__


class Random {
	public:
		Random(int seed);
	
		unsigned int getInt();
		inline unsigned int getInt(int max) { return getInt() % (max+1); };
		inline unsigned int getInt(int min, int max) { return min + getInt(max-min); };
	
		float getFloat(float min, float max);
		void skip(int n);
	
	private:
		void generateNext();

		unsigned int seed;
		unsigned int curr;
};


#endif /* __RANDOM_H__ */

