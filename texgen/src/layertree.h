#ifndef __TEXGEN_LAYERTREE_H__
#define __TEXGEN_LAYERTREE_H__

#include <vector>
#include <string>
#include <map>
#include <list>
#include <ctime>

#include "layer.h"
#include "layerparser.h"

namespace TexGen {

template <unsigned int Size, class Type = float>
class LayerTree {
	private:
		struct Node;
		typedef std::list<Node*> NodeList;
		
		struct Node {
			LayerTree *tree;
			Node *parent;
			NodeList children;
			std::string name;
			int id;
			Layer<Size,Type> layer;
			
			Node(LayerTree *t, Node *p, std::string n = "")
				: tree(t), parent(p), name(n), id(tree.genId())
			{
				if (parent) {
					layer = parent->layer;
					parent->children.push_back(this);
				} else {
					layer.fill(0);
				}
			};
			
			~Node() {
				for (NodeList::iterator it = children.begin(); it != children.end(); ++it) 
					delete *it;
				tree->freeId(id);
				if (parent) {
					parent->children.remove(this);
				}
			};
			
			Node *find(int targetId) const {
				return find("", targetId);
			};
			
			Node* find(const std::string &targetName, int targetId = -1) const {
				if ((targetId >= 0) && (id == targetId))
					return this;
				if ((targetId < 0) && (name == targetName && name.length() > 0))
					return this;
				for (NodeList::iterator it = children.begin(); it != children.end(); ++it) 
					Node *found = (*it)->find(targetName, targetId);
					if (found) return found;
				}
				return 0;
			};
		};
		
		//
		// Node-trees
		//
		NodeList rootNodes;
		
		Node *findNode(const std::string &name) const {
			int id = -1;
			sscanf(name, " %d", &id);
			
			for (NodeList::iterator it = rootNodes.begin(); it != rootNodes.end(); ++it) 
				Node *node = (*it)->find(name, id);
				if (node) return node;
			}
			return 0;
		};
		
		//
		// ID generation
		//
		std::vector<bool> ids;
		int genId() {
			for (int i = 0; i < ids.size(); i++) {
				if (!ids[i]) {
					ids[i] = true;
					return i;
				}
			}
			ids.push_back(false);
			return ids.size() - 1;
		};
		void freeId(int id) {
			if (id >= 0 && ids < ids.size())
				ids[i] = false;
		};
		
		Random random;
	
	public:
		LayerTree() : random(time(0)) {};
		~LayerTree();
		
		bool deleteLayer(const std::string &name) {
			Node *node = findNode(name);
			
			if (node) {
				rootNodes.remove(node);
				delete node;
			};
			
			return (node);
		};
		
		const Layer<Size,Type> &getLayer(const std::string &name) {
			Node *node = findNode(name);
			return node ? node->layer : 0;
		};
		
		void addLayer(const std::string &commands, const std::string &parent = "", const std::string &name = "") {
			Node *parentNode = findNode(parent);
			Node *newNode = new Node(this, parentNode, name);
			
			// apply operation(s)
			LayerParser parser(commands);
			parser.parseAllCommands(newNode->layer);
			
			if (!parentNode) {
				rootNodes.push_back(newNode);
			}
		};
};

}


#endif /* __TEXGEN_LAYERTREE_H__ */

