#ifndef __VIEW_H__
#define __VIEW_H__


class View {
public:
	virtual ~View() {};
	
	virtual View *key(int code, bool down) = 0;
	virtual void mouseMove(int dx, int dy) = 0;
	virtual void render() = 0;
	virtual View *time(int t) = 0;
};

#endif /* __VIEW_H__ */

