#include "map"

class MeshSubtract
{
public:
	Mesh *a;
	Mesh *b;
	
	struct Edge{
		int a, b;
		int triangle;
		Edge(int pA, int pB){
			a = pA;
			b = pB;
			triangle = -1;
		};
		Edge(int pA, int pB, int t){
			a = pA;
			b = pB;
			triangle = t;
		};
		Edge() : a(-1), b(-1){};
		inline bool operator==(const Edge &other){
			if (this->a == other.a) return (this->b == other.b);
			if (this->a == other.b) return (this->b == other.a);
			return false;
		}
		bool isNeighbor(Edge e){
			return (e.a == this->a || e.a == this->b || e.b == this->a || e.b == this->b);
		}
		bool isVertice(int v){
			return (a == v || b == v);
		}

		bool isTriangle(Edge b, Edge c){
			const Edge &a = *this;
			if (!((b.isVertice(a.a) && c.isVertice(a.b)) || (b.isVertice(a.b) && c.isVertice(a.a)))) return false;
			if (!c.isNeighbor(b)) return false;
			return true;
		}

	};

	struct Vertice{
		int index;
		Edge edge;
		Vertice(){};
		Vertice(int i) : index(i){}
		Vertice(int i, Edge &e) : index(i), edge(e){}
	};

	struct Triangle{
		vector<Vertice> vertices;
		vector<Edge> edges;
		vector<Vec2> points;
		Mesh  *mesh;

		Triangle(int a, int b, int c, Mesh *m) : mesh(m){
			vertices.push_back(a);
			vertices.push_back(b);
			vertices.push_back(c);
		}

		int searchVertice(Edge &e){
			for (int i = 0; i < vertices.size(); i++){
				if (vertices[i].edge == e) return i;
			}
			return -1;
		}
		int searchVertice(int &index){
			for (int i = 0; i < vertices.size(); i++){
				if (vertices[i].index == index) return i;
			}
			return -1;
		}
		int searchVertice(Vec3 &p){
			float min = 0.001f * 0.001f;
			int r = -1;
			for (int i = 0; i < vertices.size(); i++){
				float l = LengthSq((Vec3)mesh->m_positions[vertices[i].index] - p);
				if (l < min){
					min = l;
					r = i;
				}
			}
			return r;
		}

		struct SubTriangle{
			int a, b, c;
			SubTriangle(int vA, int vB, int vC){
				a = vA;
				b = vB;
				c = vC;
				if (a > b) swap(a, b);
				if (a > c) swap(a, c);
				if (b > c) swap(b, c);
			}
		};

		struct SubTriangleComp
		{
			bool operator()(const SubTriangle& a, const SubTriangle& b) const 
			{
				return memcmp(&a, &b, sizeof(SubTriangle)) < 0;
			}
		};

		std::map <SubTriangle, bool, SubTriangleComp> triangles;

		void addTriangle(int a, int b, int c){

			/*tuple<int, int, int> t;
			get<0>(t) = 10;*/
			SubTriangle sub(a, b, c);
			if (triangles.count(sub))return;
			triangles[sub] = true;
			print(a, b, c);

			//Debug::addPoint((mesh->m_positions[vertices[a].index] + mesh->m_positions[vertices[b].index] + mesh->m_positions[vertices[c].index]) / 3.0f, Vec3(1.0f), 0.5f);
			if (!IsClockwise(points[a], points[b], points[c])){
				swap(a, b);
			}

			mesh->m_indices.push_back(vertices[a].index);
			mesh->m_indices.push_back(vertices[b].index);
			mesh->m_indices.push_back(vertices[c].index); 
		}

		int addVertice(int index, Edge &e){
			vertices.push_back(Vertice(index, e));
			return vertices.size() - 1;
		}

		void addEdgeByIndex(int iA, int iB, int t){

			int i = searchVertice(iA);
			int j = searchVertice(iB);

			ASSERT(i >= 0 && j >= 0);

			for (auto &e : edges){
				if (e.isVertice(i) && e.isVertice(j)){
					printf("DUPLICADO <<<<<<<<<<<<<<<<<<<");
					print((Vec3)mesh->m_positions[vertices[i].index]);
					print((Vec3)mesh->m_positions[vertices[j].index]);
					//Debug::addLine(mesh->m_positions[vertices[i].index], mesh->m_positions[vertices[j].index], Vec3(0,1,1));
				}
				//ASSERT_(!(e.isVertice(i) && e.isVertice(j)), "Triangulo duplicado?");
			}

			edges.push_back(Edge(i, j, t));

		}

		void addEdge(int a, int b){
			for (auto &e : edges){
				if (e.isVertice(a) && e.isVertice(b)) return;
				if (e.isVertice(a) || e.isVertice(b)) continue;
				if (SegmentsIntersection(points[e.a], points[e.b], points[a], points[b])) return;
			}
			for (int i = 0; i < points.size(); i++){
				if (i == a || i == b) continue;
				if (DistSqPointSegment(points[a], points[b], points[i]) < 0.001f * 0.001f) return;
			}

			edges.push_back(Edge(a, b));

		}

		void getNeighbors(bool fromPosA, int e, int &rMin, int &rMax){
			float min = (float)M_PI;
			float max = (float)M_PI;
			rMin = rMax = -1;
			int a, b, c;
			if (fromPosA){
				a = edges[e].a;
				b = edges[e].b;
			}
			else{
				a = edges[e].b;
				b = edges[e].a;
			}
			for (int i = 0; i < edges.size(); i++){
				if (i == e) continue;
				if (edges[i].a == a) c = edges[i].b;
				else if (edges[i].b == a) c = edges[i].a;
				else continue;

				float angle = Angle(points[b] - points[a], points[c] - points[a]);
				if (angle < min){
					min = angle;
					rMin = c;
				}
				else if (angle > max){
					max = angle;
					rMax = c;
				}
			}
		}

		Vec3 triangleNormal (int i){
			return TriangleNormal((Vec3)mesh->m_positions[mesh->m_indices[i * 3 + 0]], (Vec3)mesh->m_positions[mesh->m_indices[i * 3 + 1]], (Vec3)mesh->m_positions[mesh->m_indices[i * 3 + 2]]);
		}

		void triangularize(){
			/*Debug::addLine(mesh->m_positions[vertices[0].index], mesh->m_positions[vertices[1].index], Vec3(0, 0, 1));
			Debug::addLine(mesh->m_positions[vertices[1].index], mesh->m_positions[vertices[2].index], Vec3(0, 0, 1));
			Debug::addLine(mesh->m_positions[vertices[2].index], mesh->m_positions[vertices[0].index], Vec3(0, 0, 1));*/

			triangles.clear();
			points.clear();
			ABORT_("FALTA INVERTER X E Y");
			Mat44 matrix = TriangleMatrix((Vec3)mesh->m_positions[vertices[0].index], (Vec3)mesh->m_positions[vertices[1].index], (Vec3)mesh->m_positions[vertices[2].index]);
			for (auto &v : vertices){
				Vec3 p = (matrix * (Vec3)mesh->m_positions[v.index]);
				points.push_back(Vec2(p.x, p.z));
			}
			for (auto &e : edges){
				Vec3 n = triangleNormal(e.triangle);
				Vec3 v = (Vec3)mesh->m_positions[mesh->m_indices[e.triangle * 3 + 0]];
			}

			for (int i = 0; i < vertices.size(); i++){
				for (int j = i + 1; j < vertices.size(); j++){
					addEdge(i, j);
				}
			}

			/*int r1, r2;
			int edge = 0;
			getNeighbors(false, edge, r1, r2);
			Debug::addLine(mesh->m_positions[vertices[edges[edge].a].index], mesh->m_positions[vertices[edges[edge].b].index], Vec3(0, 1, 0));
			print(r1, r2);
			if (r1 >= 0) Debug::addLine(mesh->m_positions[vertices[edges[edge].b].index], mesh->m_positions[vertices[r1].index], Vec3(0, 0, 1));
			if (r2 >= 0) Debug::addLine(mesh->m_positions[vertices[edges[edge].b].index], mesh->m_positions[vertices[r2].index], Vec3(0, 1, 1));
			return;*/


			int a, b;

			for (int i = 0; i < edges.size(); i++){
				a = edges[i].a;
				b = edges[i].b;
				int minA, minB, maxA, maxB;

				getNeighbors(true, i, minA, maxA);
				getNeighbors(false, i, minB, maxB);

				if (minA != -1 && minA == maxB){
					addTriangle(b, a, minA);
				}

				if (minB != -1 && minB == maxA){
					addTriangle(b, a, minB);
				}


				/*for (int j = i + 1; j < edges.size(); j++){
					for (int k = j + 1; k < edges.size(); k++){
						if (!(edges[k].isVertice(a) && edges[k].isVertice(c) || edges[k].isVertice(b) && edges[k].isVertice(c))) continue;

						ASSERT(a < vertices.size());
						ASSERT(b < vertices.size());
						ASSERT(c < vertices.size());
						ASSERT(a >= 0);
						ASSERT(b >= 0);
						ASSERT(c >= 0);
						ASSERT(a != b);
						ASSERT(b != c);
						ASSERT(a != c);


						//print(edges[i].a, edges[i].b, edges[j].a, edges[j].b, edges[k].a, edges[k].b);
						//print(a, b, c);

						printf("asd\n");
						Debug::addPoint((mesh->m_positions[vertices[a].index] + mesh->m_positions[vertices[b].index] + mesh->m_positions[vertices[c].index]) / 3.0f, Vec3(1.0f), 0.5f);

						if (!IsClockwise(points[a], points[b], points[c])){
							addTriangle(b, a, c);
						}
						else{
							addTriangle(a, b, c);
						}

					}
				}*/
			}

			/*for (int i = 0; i < edges.size(); i++){
				for (int j = i + 1; j < edges.size(); j++){
					for (int k = j + 1; k < edges.size(); k++){
						if (!edges[i].isTriangle(edges[j], edges[k])) continue;

						int c = -1;
						if (edges[i].a == edges[j].a) c = edges[j].b;
						if (edges[i].a == edges[j].b) c = edges[j].a;
						if (edges[i].b == edges[j].a) c = edges[j].b;
						if (edges[i].b == edges[j].b) c = edges[j].a;
						ASSERT(c >= 0);

						map<int, int> v;
						v[edges[i].a] ++;
						v[edges[i].b] ++;
						v[edges[j].a] ++;
						v[edges[j].b] ++;
						v[edges[k].a] ++;
						v[edges[k].b] ++;

						for (auto &t : v){
							print(t.second);
							if (t.second != 2){
								print(i, j, k);
								print(edges[i].a, edges[i].b);
								print(edges[j].a, edges[j].b);
								print(edges[k].a, edges[k].b);
							}
							ASSERT(t.second == 2);
						}


						if (!IsClockwise(points[edges[i].a], points[edges[i].b], points[c])){
							addTriangle(vertices[edges[i].b].index, vertices[edges[i].a].index, vertices[c].index);
						}
						else{
							addTriangle(vertices[edges[i].a].index, vertices[edges[i].b].index, vertices[c].index);
						}
					}
				}
			}*/

		}

	};

	vector<Triangle> triangles;


	MeshSubtract(Mesh *meshA, Mesh *meshB){
		a = meshA;
		b = meshB;
	}
	MeshSubtract() : a(NULL), b(NULL){}

	void clear(){
		triangles.clear();
	}

	void checkTriangle(int t){
		if (meshTriangles[t] == -1){
			meshTriangles[t] = triangles.size();
			triangles.push_back(Triangle(a->m_indices[t * 3 + 0], a->m_indices[t * 3 + 1], a->m_indices[t * 3 + 2], a));
		}
	}

	Vec3 resultCollision[2];
	int resultIndex[2];
	int resultCount;

	bool checkColision(int t, int t2, int iP, int iQ){

		const Vec3 &vA = (Vec3)a->m_positions[a->m_indices[t * 3 + 0]];
		const Vec3 &vB = (Vec3)a->m_positions[a->m_indices[t * 3 + 1]];
		const Vec3 &vC = (Vec3)a->m_positions[a->m_indices[t * 3 + 2]];
		const Vec3 &vP = (Vec3)a->m_positions[iP];
		const Vec3 &vQ = (Vec3)a->m_positions[iQ];


		//if (p < q) return false;
		float f, u, v, w;
		if (!IntersectSegmentTri(vP, vQ, vA, vB, vC, f, u, v, w, NULL, 0.0f)){
			if (!IntersectSegmentTri(vP, vQ, vB, vA, vC, f, u, v, w, NULL, 0.0f)) return false;
		}
		Vec3 position = vQ*f + vP*(1.0f - f);

		ASSERT_(resultCount <= 2, "Três colisoes no mesmo triangulo");
		ASSERT_(resultCount == 0 || resultCollision[0] != position, "Mesmo ponto\n");
		int i = resultCount++;

		resultCollision[i] = position;
		Edge edge = Edge(iP, iQ);

		checkTriangle(t);
		checkTriangle(t2);

		int vertice = triangles[meshTriangles[t]].searchVertice(edge);

		if (vertice < 0){
			resultIndex[i] = addVertice(position);
			vertice = triangles[meshTriangles[t]].addVertice(resultIndex[i], edge);
		}
		else{
			resultIndex[i] = triangles[meshTriangles[t]].vertices[vertice].index;
		}
		triangles[meshTriangles[t2]].addVertice(resultIndex[i], edge);
		
		return true;
	}

	vector<int> meshTriangles;
	vector<bool> meshTrianglesRemove;

	int addVertice(Vec3 p){
		a->m_positions.push_back((Point3)p);
		return a->m_positions.size() - 1;
	}


	void subtract(){

		clear();
		a->m_colours.clear();

		int positionIndex = a->m_positions.size();
		int triangleIndex = a->m_indices.size() / 3;

		for (auto &v : b->m_positions) a->m_positions.push_back(v);
		for (auto &i : b->m_indices) a->m_indices.push_back(i + positionIndex);


		meshTriangles.assign(a->m_indices.size() / 3, -1);
		meshTrianglesRemove.assign(a->m_indices.size() / 3, false);

		for (int i = 0; i < triangleIndex; i++){
			for (int j = triangleIndex; j < a->m_indices.size() / 3; j++){
				const int &aA = a->m_indices[i * 3 + 0];
				const int &aB = a->m_indices[i * 3 + 1];
				const int &aC = a->m_indices[i * 3 + 2];

				const int &bA = a->m_indices[j * 3 + 0];
				const int &bB = a->m_indices[j * 3 + 1];
				const int &bC = a->m_indices[j * 3 + 2];

				resultCount = 0;

				checkColision(i, j, bA, bB);
				checkColision(i, j, bB, bC);
				checkColision(i, j, bC, bA);

				checkColision(j, i, aA, aB);
				checkColision(j, i, aB, aC);
				checkColision(j, i, aC, aA);

				ASSERT(resultCount == 2 || resultCount == 0);
				if (resultCount == 0) continue;


				triangles[meshTriangles[i]].addEdgeByIndex(resultIndex[0], resultIndex[1], j);
				triangles[meshTriangles[j]].addEdgeByIndex(resultIndex[0], resultIndex[1], i);

				meshTrianglesRemove[i] = true;
				meshTrianglesRemove[j] = true;

				//Debug::addText("T" + to_string(i), (a->m_positions[aA] + a->m_positions[aB] + a->m_positions[aC]) / 3.0f);
				//Debug::addText("T" + to_string(j), (a->m_positions[bA] + a->m_positions[bB] + a->m_positions[bC]) / 3.0f);
			}
		}

		triangles[meshTriangles[23]];

		/*triangles[0].triangularize();
		triangles[1].triangularize();
		triangles[2].triangularize();
		triangles[3].triangularize();*/

		for (auto &t : triangles) t.triangularize();

		int j = 0;
		for (int i = 0; i < a->m_indices.size() / 3; i++){
			if (i >= meshTrianglesRemove.size() || !meshTrianglesRemove[i]){
				a->m_indices[j * 3 + 0] = a->m_indices[i * 3 + 0];
				a->m_indices[j * 3 + 1] = a->m_indices[i * 3 + 1];
				a->m_indices[j * 3 + 2] = a->m_indices[i * 3 + 2];
				j++;
			}
		}

		a->m_indices.resize(j * 3);

		a->CalculateNormals();

	}
	void draw(){
		if (a){
			a->CalculateNormals();
		}
		/*for (auto i : collisions){
			glPushMatrix();
			glTranslatef(i.a.x, i.a.y, i.a.z);
			glutSolidSphere(0.02f, 10, 10);
			glPopMatrix();
			glPushMatrix();
			glTranslatef(i.b.x, i.b.y, i.b.z);
			glutSolidSphere(0.02f, 10, 10);
			glPopMatrix();
		}
		glLineWidth(4.5);
		glColor3f(1.0, 1.0, 1.0);
		glBegin(GL_LINES);
		for (auto i : collisions){
			glVertex3f(i.a.x, i.a.y, i.a.z);
			glVertex3f(i.b.x, i.b.y, i.b.z);
		}
		glEnd();*/
		/*{
			Debug::clear();
			Vec2 c = Vec2(Phantom::position.x, Phantom::position.z);
			Vec2 b = Vec2(1, 2);
			Vec2 a = Vec2(3, 3);

			Debug::addLine(Vec3(c.x, 0.1, c.y), Vec3(a.x, 0.1, a.y));
			Debug::addLine(Vec3(b.x, 0.1, b.y), Vec3(a.x, 0.1, a.y));
			print(Angle((b - a), (c - a)));
			print("--------");

		}*/

		if (Phantom::button2Press){
			int v = 0;
			float min = 999999999.0f;
			for (auto &i : triangles){
				for (auto &p : i.vertices){
					float l = LengthSq((Vec3)a->m_positions[p.index] - Phantom::position);
					if (l < min){
						min = l;
						v = p.index;
					}
				}
			}
			(Vec3&)a->m_positions[v] -= ((Vec3)a->m_positions[v] - Phantom::position)*0.3f;
		}
		/*for (auto i : triangles){
			for (auto &v : i.vertices){
				glPushMatrix();
				glTranslatef(a->m_positions[v.index].x, a->m_positions[v.index].y, a->m_positions[v.index].z);
				glutSolidSphere(0.02f, 10, 10);
				glPopMatrix();
			}
		}

		glLineWidth(2.5);
		glColor3f(1.0, 1.0, 1.0);
		glBegin(GL_LINES);
		for (auto i : triangles){
			for (auto e : i.edges){
				glVertex3fv(&a->m_positions[i.vertices[e.a].index].x);
				glVertex3fv(&a->m_positions[i.vertices[e.b].index].x);

			}
		}
		glEnd();*/
		
		/*if (!a) return;
		glLineWidth(2.5);
		glColor3f(1.0, 1.0, 1.0);
		glBegin(GL_LINES);
		for (int i = 0; i < a->m_positions.size(); i++){
			Vec3 m = (Vec3)a->m_positions[i];
			Vec3 n = m + a->m_normals[i];
			glVertex3fv(&m.x);
			glVertex3fv(&n.x);
		}
		glEnd();*/

	}

};