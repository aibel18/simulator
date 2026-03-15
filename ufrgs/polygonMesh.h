class PolygonMesh{
public:

	struct Edge;
	struct Vertice;

	struct Vertice{
		Vec3 position;
		List<Edge> edges;
		Vertice *next, *prev;
	};

	struct Edge{
		Vertice *other;
		Edge *back;
		Edge *next, *prev;
	};

	List<Vertice> vertices;

	PolygonMesh(){
		MemoryManager<Vertice>::reserve(100000);
		MemoryManager<Edge>::reserve(100000);
	}

	void clear(){
		for (auto &i : vertices) i->edges.clear();
		vertices.clear();
	}

	Vertice *addVertice(Vec3 p){
		auto v = vertices.create();
		v->position = p;
		return v;
	}

	Edge *addEdge(Vertice *a, Vertice *b){
		auto ea = a->edges.create();
		auto eb = b->edges.create();
		ea->other = b;
		eb->other = a;
		ea->back = eb;
		eb->back = ea;
		return ea;
	}

	/*vector<Vertice*> meshVertices;
	void addMesh(Mesh *m){
		meshVertices.clear();
		for (auto i : m->m_positions){
			meshVertices.push_back(addVertice((Vec3)i));
		}
		for (int i = 0; i < m->m_indices.size() / 3; i++){
			addEdge(meshVertices[m->m_indices[i * 3 + 0]], meshVertices[m->m_indices[i * 3 + 1]]);
			addEdge(meshVertices[m->m_indices[i * 3 + 1]], meshVertices[m->m_indices[i * 3 + 2]]);
			addEdge(meshVertices[m->m_indices[i * 3 + 2]], meshVertices[m->m_indices[i * 3 + 0]]);
		}
	}*/

	void draw(){

		for (auto i : vertices){

			glPushMatrix();
			glTranslatef(i->position.x, i->position.y, i->position.z);
			glutSolidSphere(0.02f, 10, 10);
			glPopMatrix();
		}

		glLineWidth(4.5);
		glColor3f(1.0, 1.0, 1.0);
		glBegin(GL_LINES);

		for (auto i : vertices){
			for (auto e : i->edges){
				if (i > e->other) continue;
				glVertex3f(i->position.x, i->position.y, i->position.z);
				glVertex3f(e->other->position.x, e->other->position.y, e->other->position.z);
			}
		}

		glEnd();
	}

	Vertice *searchVerticeByRadius(Vec3 p, float radiusSq){
		float min = 999999.0f;
		Vertice *r = NULL;
		for (auto v : vertices){
			float l = LengthSq(v->position - p);
			if (l < radiusSq && l < min){
				min = l;
				r = v;
			}
		}
		return r;
	}


	Edge *searchEdgeByRadius(Vec3 p, float radiusSq){
		float min = 999999.0f;
		Edge *r = NULL;

		for (auto v : vertices){
			for (auto e : v->edges){
				if (e->other < v) continue;
				float l = SqDistPointSegment(v->position, e->other->position, p);
				if (l < radiusSq && l < min){
					min = l;
					r = e;
				}
			}
		}
		return r;
	}

	void removeEdge(Edge *e){
		e->other->edges.remove(e->back);
		e->back->other->edges.remove(e);
	}

	void splitEdge(Edge *e, Vertice *v){
		Vertice *b = e->other;
		Vertice *a = e->back->other;
		removeEdge(e);
		addEdge(a, v);
		addEdge(v, b);
	}

	void addSegment(Vec3 a, Vec3 b, Vertice* newA, Vertice* newB){

		float radiusSq = 0.001f * 0.001f;

		Vertice* vA = searchVerticeByRadius(a, radiusSq);
		if (!vA) newA = vA = addVertice(a);

		Vertice* vB = searchVerticeByRadius(b, radiusSq);
		if (!vB) newB = vB = addVertice(b);

		Edge *e = searchEdgeByRadius(a, radiusSq);
		if (e) splitEdge(e, vA);

		e = searchEdgeByRadius(b, radiusSq);
		if (e) splitEdge(e, vB);

		addEdge(vA, vB);

	}

};