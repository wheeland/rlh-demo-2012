#include "listtest.h"
#include "containers/list.h"
#include "terrain/terrain.h"


using namespace rlh;

/*
int listtest() {
	List<Terrain> tlist;
	List<TerrainNode> tnlist;
	List<Vec3> vlist;
	tlist.add(0);
	tnlist.add(0);
	vlist.add(0);
	return tlist.size() + tnlist.size();
}
*/

int listtest() {
	Terrain *foo = 0;
	TerrainNode *bar = 0;
	Vec3 baz;
	baz.length();
	
	List<Terrain*> tlist(10);
	List<TerrainNode*> tnlist(10);
	List<Vec3*> vlist(10);
	tlist.add(0);
	tnlist.add(0);
//	vlist.add(0);
	return tlist.size() + tnlist.size();
}

/*
int listtest() {
	std::list<Terrain*> tlist;
	std::list<TerrainNode*> tnlist;
	std::list<Vec3*> vlist;
	tlist.push_back(0);
	tnlist.push_back(0);
	vlist.push_back(0);
	return tlist.size() + tnlist.size();
}
*/
