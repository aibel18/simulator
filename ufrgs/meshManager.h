int nextPos(int i){
		return (i + 1) % 3;
	}
class MeshManager{
public:
	Mesh *mesh;

	struct Vertice;
	//struct Edge;
	struct Triangle;

	struct TrianglePointer{
		Triangle *triangle;
		TrianglePointer() : triangle(NULL) {}
		TrianglePointer *next, *prev;
	};
	/*struct edgePointer {
		edge *other;
		edgePointer() : other(NULL) {}
	};
	struct verticePointer {
		vertice *other;
		verticePointer() : other(NULL) {}
	};*/

	struct Vertice {
		Vec3 position;
		int index;
		List<TrianglePointer> triangles;
		//bool selected;
		Vertice *next, *prev;
		void *complement;
		//List<edgePointer> edges;
		//List<verticePointer> neighbors;
		Vertice(Vec3 p) : position(p) {}
		Vertice()  {}

		void removeTriangle(Triangle *t){
			for (auto j : triangles){
				if (j->triangle == t){
					triangles.remove(j);
					return;
				}
			}
		};

	};

	/*struct Edge {
		Vertice* vertices[2];
		Triangle* triangles[2];
		Edge() {
			memset(this, 0, sizeof(Edge));
		}
	};*/

	struct Triangle {
		Vertice* vertices[3];
		//edge* edges[3];
		Triangle* neighbors[3];
		Triangle *next, *prev;
		//bool selected;
		void *complement;

		Triangle() {
			memset(this, 0, sizeof(Triangle));
		}
		void setNeighbor(int p){
			return;
			for (auto a : vertices[p]->triangles){
				Triangle* other = a->triangle;
				if (other == this) continue;
				for (int i = 0; i < 3; i++){
					if (other->vertices[i] == vertices[nextPos(p)]){
						neighbors[p] = other;
						other->neighbors[i] = this;
						return;
					}
				}
			}
		}
		void removeNeigbor(int p){
			return;
			if (!neighbors[p]) return;
			Triangle* other = neighbors[p];
			for (int i = 0; i < 3; i++){
				if (other->neighbors[i] == this){
					other->neighbors[i] = NULL;
					neighbors[p] = NULL;
					return;
				}
			}
			ABORT();
		}
		void removeVertices(){
			for (int i = 0; i < 3; i++){
				//t->removeNeigbor(i);
				vertices[i]->removeTriangle(this);
			}
		}
		void setVertices(Vertice *a, Vertice *b, Vertice *c){
			vertices[0] = a;
			vertices[1] = b;
			vertices[2] = c;

			setNeighbor(0);
			setNeighbor(1);
			setNeighbor(2);

			a->triangles.create()->triangle = this;
			b->triangles.create()->triangle = this;
			c->triangles.create()->triangle = this;
		}

		bool isVertice(Vertice *v){
			return (vertices[0] == v || vertices[1] == v || vertices[2] == v);
		}

		int getVerticePos(Vertice *v){
			if (vertices[0] == v) return 0;
			if (vertices[1] == v) return 1;
			if (vertices[2] == v) return 2;
			return -1;
		}
		Triangle *getNeighbor(Vertice *a, Vertice *b){
			for (auto &i : a->triangles){
				if (i->triangle != this && i->triangle->isVertice(b)) return i->triangle;
			}
			return NULL;
		}
	};

	List<Vertice> vertices;
	//List<Edge> edges;
	List<Triangle> triangles;
	vector<Vertice*> verticesEnumerated;

	MeshManager(){};
	MeshManager(Mesh *m){
		mesh = m;

		List<Vertice>::reserve(1000000);
		//List<Edge>::reserve(100000);
		List<Triangle>::reserve(1000000);
		List<TrianglePointer>::reserve(10000000);
		//List<EdgePointer>::reserve(100000);
		//List<VerticePointer>::reserve(100000);
		//List<Edge*>::reserve(100000);
		addMesh(m);
	}

	void addMesh(Mesh *m){
		verticesEnumerated.clear();
		for (auto i : m->m_positions){
			verticesEnumerated.push_back(addVertice((Vec3)i));
		}
		for (int i = 0; i < m->m_indices.size() / 3; i++){
			addTriangle(
				verticesEnumerated[m->m_indices[i * 3 + 0]],
				verticesEnumerated[m->m_indices[i * 3 + 1]],
				verticesEnumerated[m->m_indices[i * 3 + 2]]
			);
		}

	}

	/*void resetVerticesSelected(){
		for (auto i : vertices) i->selected = false;
	}
	void resetTrianglesSelected(){
		for (auto i : triangles) i->selected = false;
	}*/

	Vertice* addVertice(Vec3 p){
		Vertice* v = vertices.create();
		v->position = p;
		return v;
	}

	void removeVertice(Vertice *v){
		for (auto i : v->triangles){

		}
	}

	Triangle* addTriangle(Vertice *a, Vertice *b, Vertice *c){
		Triangle *t = triangles.create();
		t->setVertices(a, b, c);
		return t;
	}

	void splitTriangle(Triangle *t){
		Vec3 c = (t->vertices[0]->position + t->vertices[1]->position + t->vertices[2]->position) / 3.0f;
		splitTriangle(t, c);
	}

	void splitTriangle(Triangle *t, Vec3 p){
		splitTriangle(t, addVertice(p));
	}

	void splitTriangle(Triangle *t, Vertice *c){
		Vertice* v[3] = { t->vertices[0], t->vertices[1], t->vertices[2] };
		
		t->removeVertices();
		t->setVertices(v[0], v[1], c);
		addTriangle(v[1], v[2], c);
		addTriangle(v[2], v[0], c);
	}

	void splitEdge(Vertice* a, Vertice* b){
		splitEdge(a, b, (a->position + b->position) /2.0f);
	}
	void splitEdge(Vertice* a, Vertice* b, Vec3 p){

		Triangle *tA = NULL, *tB = NULL;


		for (auto t : a->triangles){

			if (t->triangle->isVertice(b)){
				if (!tA) tA = t->triangle;
				else if (!tB) tB = t->triangle;
				else ABORT();
			}

		}

		ASSERT(tB);

		/*Vertice *c = NULL, *d = NULL;
		int posC, posD;

		for (posC = 0; posC < 3; posC++){
			c = tA->vertices[posC];
			if (c != a && c != b) break;
		}
		if (posC > 3) error();

		for (posD = 0; posD < 3; posD++){
			d = tA->vertices[posD];
			if (d != a && d != b) break;
		}
		if (posD > 3) error();*/

		int posAtA = tA->getVerticePos(a);
		ASSERT(posAtA >= 0);

		int posBtA = tA->getVerticePos(b);
		ASSERT(posBtA >= 0);

		int posAtB = tB->getVerticePos(a);
		ASSERT(posAtB >= 0);

		int posBtB = tB->getVerticePos(b);
		ASSERT(posBtB >= 0);

		Vertice *v = addVertice(p);

		Vertice *sub1[3] = { tA->vertices[0], tA->vertices[1], tA->vertices[2] };
		sub1[posAtA] = v;

		Vertice *sub2[3] = { tA->vertices[0], tA->vertices[1], tA->vertices[2] };
		sub2[posBtA] = v;

		Vertice *sub3[3] = { tB->vertices[0], tB->vertices[1], tB->vertices[2] };
		sub3[posAtB] = v;

		Vertice *sub4[3] = { tB->vertices[0], tB->vertices[1], tB->vertices[2] };
		sub4[posBtB] = v;

		tA->removeVertices();
		tB->removeVertices();

		tA->setVertices(sub1[0], sub1[1], sub1[2]);
		tB->setVertices(sub2[0], sub2[1], sub2[2]);
		addTriangle(sub3[0], sub3[1], sub3[2]);
		addTriangle(sub4[0], sub4[1], sub4[2]);

	}

	void removeTriangle(Triangle *t){
		t->removeVertices();
		triangles.remove(t);
	}

	void updateMesh(){
		mesh->m_positions.clear();
		mesh->m_colours.clear();
		for (auto i : vertices){
			i->index = mesh->m_positions.size();
			mesh->m_positions.push_back((Point3)i->position);

			float a = (float)(rand() % 10000) / 10000.0f;
			float b = (float)(rand() % 10000) / 10000.0f;
			float c = (float)(rand() % 10000) / 10000.0f;
			float d = (float)(rand() % 10000) / 10000.0f;

			a = b = c = d = 0.0f;
			if (i->triangles.size % 2 == 0) a = b = c = d = 1.0f;

			//a = i->triangles.size * 0.1f;
			//mesh->m_colours.push_back(Colour(a,b,c,d));
		}
		mesh->m_indices.clear();
		for (auto i : triangles){
			mesh->m_indices.push_back(i->vertices[0]->index);
			mesh->m_indices.push_back(i->vertices[1]->index);
			mesh->m_indices.push_back(i->vertices[2]->index);
		}
		mesh->CalculateNormals();
	}
	void clear(){
		vertices.clear();
		triangles.clear();
	}

};