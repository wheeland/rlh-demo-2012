#ifdef WIN32
#include <windows.h>
#endif

#include <SDL/SDL.h>
#include <SDL/SDL_ttf.h>
#include <SDL/SDL_image.h>
#include <GL/glew.h>
#include <GL/gl.h>
#include <GL/glu.h>
#include <cmath>
#include <cstdlib>

#include <global.h>
#include <flyview.h>
#include <terrain/terrain.h>
#include <util.h>



int done = 0;
int win_x = 1280;
int win_y = 800;
int win_bpp = 32;
int win_fullscreen = 0;



int init_sdl();
int init_graphics();
void handle_events();
void draw();

static ShaderProgram *waterShader = 0;

class MyScene : public FlyView {
public:
	Terrain *terrain;
	float waterHeight;
	bool water;
	HeightMap *heightMap;
	int cleantime;
	bool upDown[2];
	bool wireframe;
	
	MyScene()
			: FlyView(Vec3(500, 500, 500)) {
		heightMap = 0;
		terrain = 0;
		speed = 200;
		water = false;
		waterHeight = 0;
		cleantime = 0;
		generateNewTerrain();
		upDown[0] = upDown[1] = false;
		wireframe = false;
		if (waterShader == 0) {
			waterShader = new ShaderProgram();
			waterShader->addShader(new Shader(Shader::FRAGMENT, "data/water.frag"));
		}
	}
	
	virtual ~MyScene() {
		delete terrain;
		delete heightMap;
	}
	
	virtual View *time(int t) {
		cleantime += t;
		if (cleantime > 4000) {
			terrain->cleanupCachedChunks();
			cleantime %= 4000;
		}
		if (upDown[0] && water)
			waterHeight += t*0.05f;
		if (upDown[1] && water)
			waterHeight -= t*0.05f;
		return FlyView::time(t);
	}
	
	void generateNewTerrain() {
		if (heightMap)
			delete heightMap;
		if (terrain)
			delete terrain;
		
		unsigned int seed = SDL_GetTicks();
		printf("generating diamondSquare(1024, %d, 600, 1.2)\n", seed);
		heightMap = HeightMap::diamondSquare(1024, seed, 600, 1.2);
		heightMap->scale(0, 1);
//		heightMap->addElevation(550, 550, 450, 450, 150, 0.8);
		heightMap->flatten(500,500,200,600);
		heightMap->scale(-50, 250);
		terrain = new Terrain(heightMap);
		terrain->detailThreshold *= 0.5f;
	}
	
	virtual void renderScene() {
		if (water) {
			waterShader->use();
			glBegin(GL_QUADS);
				glVertex3f(-10000,-10000, waterHeight);
				glVertex3f(10000,-10000, waterHeight);
				glVertex3f(10000,10000, waterHeight);
				glVertex3f(-10000,10000, waterHeight);
			glEnd();
		}
		
		terrain->render(getPosition());
		
		Vec3 pos=getPosition();
		Vec3 dir=getDirection();
		Vec3 up=getUp();
	}
	
	View *key(int code, bool down) {
		if (!down) {
			if (code == SDLK_RETURN)
				water = !water;
			if (code == SDLK_n)
				generateNewTerrain();
			if (code == SDLK_x) {
				wireframe = !wireframe;
				terrain->setWireframeMode(wireframe);
			}
		}
		if (code == SDLK_o)
			upDown[0] = down;
		if (code == SDLK_l)
			upDown[1] = down;
		return FlyView::key(code, down);
	}
};


View *currView;


int main(int argc, char** argv) {
	/* initialize */
	if (!init_sdl() || !init_graphics())
		return 0;
		
	int time_last = SDL_GetTicks();
	currView = new MyScene();
	
	int frames = 0;
	int timeFrames = 0;
	
	while (!done)
	{
		int time_draw = SDL_GetTicks() - time_last;
		time_last += time_draw;
		
		handle_events();
		currView->time(time_draw);
		
		draw();
		
		frames++;
		if ((timeFrames += time_draw) > 500) {
			timeFrames -= 500;
			printf("%dfps\n", frames*2);
			frames = 0;
		}
	}
	
	delete currView;
	
	/* finish everything */
	SDL_Quit();
	
	return 0;
}


void draw() {
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	glLoadIdentity();
	currView->render();
	SDL_GL_SwapBuffers();
}


int init_sdl() {
	/* init SDL and create openGL-window */
	int flags = SDL_OPENGL | ((win_fullscreen) ? SDL_FULLSCREEN : SDL_RESIZABLE);
	if (SDL_Init(SDL_INIT_VIDEO) < 0 || !SDL_SetVideoMode(win_x, win_y, win_bpp, flags))
	{
	SDL_GL_SetAttribute(SDL_GL_SWAP_CONTROL, 5);
		printf("SDL/openGL initialization failed: %s\n", SDL_GetError());
		return 0;
	}

#ifdef GRAB_MOUSE	
	SDL_WM_GrabInput(SDL_GRAB_ON);
	SDL_ShowCursor(0);
#endif

	GLenum err = glewInit();
	if (err != GLEW_OK) {
		printf("glew init failed: %s\n", glewGetErrorString(err));
		return 0;
	}

	
	return 1;
}


int init_graphics() {
	glClearColor(0.0f, 0.0f, 0.0f, 0.5f);
    glHint(GL_PERSPECTIVE_CORRECTION_HINT, GL_NICEST);
	SDL_GL_SetAttribute(SDL_GL_SWAP_CONTROL, 5);	/* disable VSYNC cuz it sucks */
	
	glViewport(0, 0, win_x, win_y);
	
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluPerspective(45.0f, (float)win_x / win_y, 2, 5000.0f);
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
	
	glEnable(GL_DEPTH_TEST);
	glDepthFunc(GL_LEQUAL);
	glEnable(GL_LINE_SMOOTH);
	glEnable (GL_BLEND);
	glBlendFunc (GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glHint (GL_LINE_SMOOTH_HINT, GL_NICEST); 
	
	return 1;
}


void handle_events()
{
	SDL_Event event;

	/* go through all waiting events */
	while (SDL_PollEvent(&event))
	{
		if (event.type == SDL_QUIT)
			done = 1;
		
		if (event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_ESCAPE)
			done = 1;
		
		if (event.type == SDL_KEYDOWN || event.type == SDL_KEYUP) {
			currView->key(event.key.keysym.sym, event.type == SDL_KEYDOWN);
		}
		
		if (event.type == SDL_MOUSEMOTION) {
			currView->mouseMove(event.motion.xrel, event.motion.yrel);
		}
	}
}

