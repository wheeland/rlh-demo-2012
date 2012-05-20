CXXFLAGS=-Wall -g

OBJS=chunkdata.o heightmap.o random.o util.o flyview.o main.o terrainnode.o vec3.o terrain.o
LIBS=-lGL -lSDL -lGLU -lSDL_image -lSDL_ttf

main:	$(OBJS)
		g++ $(OBJS) $(LIBS) -o main

clean:
	rm -f *.o main

