//#include "cork.h"

class MeshCutting{
public:

	MeshManager *mesh;
	MeshManager tool;
	float radiusSq;
	float radius;
	Mesh *cube;
	Mesh *toolMesh;

	/*CorkTriMesh in0;
	CorkTriMesh in1;
	CorkTriMesh out;*/

	//vector<MeshManager::Vertice*> verticesSelected;
	//vector<MeshManager::Triangle*> cuttingTriangles;


	MeshCutting(){};
	MeshCutting(MeshManager *m) : mesh(m){
		radius = 0.1f;
		radiusSq = radius * radius;
		cube = CreateCube();
		cube = CreateSphere(50, 50, 1.0f);
	
		toolMesh = CreateCube();

		/*in0.triangles = new uint[100000 * 3];
		in0.vertices = new float[300000 * 3];
		in1.triangles = new uint[100000 * 3];
		in1.vertices = new float[300000 * 3];
		out.triangles = new uint[100000 * 3];
		out.vertices = new float[300000 * 3];*/

	};


	/*vector<MeshManager::Vertice*> verticesInManager;
	vector<MeshManager::Vertice*> verticesNearby;
	vector<MeshManager::Triangle*> trianglesNearby;*/

	/*void meshToCork(Mesh *m, CorkTriMesh *c){
		c->n_triangles = m->m_indices.size() / 3;
		c->n_vertices = m->m_positions.size();

		memcpy(c->triangles, &m->m_indices[0], m->m_indices.size()*sizeof(uint));
		memcpy(c->vertices, &m->m_positions[0].x, m->m_positions.size()*sizeof(float)*3);
	}
	void corkToMesh(Mesh *m, CorkTriMesh *c){
		m->m_indices.clear();
		m->m_positions.clear();
		m->m_colours.clear();

		for (int i = 0; i < c->n_triangles * 3; i++) m->m_indices.push_back(c->triangles[i]);
		for (int i = 0; i < c->n_vertices; i++) m->m_positions.push_back(Point3(c->vertices[i * 3 + 0], c->vertices[i * 3 + 1], c->vertices[i * 3 + 2]));
		m->CalculateNormals();
	}*/

	MeshSubtract subtraction;

	void compute(){


		*toolMesh = *cube;
		toolMesh->Transform(Phantom::transform);
		toolMesh->Transform(ScaleMatrix(2.0f));
		/*toolMesh->Transform(RotationMatrix(80.0f, Vec3(1,1,1)));
		toolMesh->Transform(TranslationMatrix(Point3(-0.5, 3, 5)));*/


		/*if (!Phantom::button1Down) return;
		meshToCork(mesh->mesh, &in0);
		meshToCork(toolMesh, &in1);
		print((int)in1.n_triangles);
		computeDifference(in0, in1, &out);
		print("----------\n");
		print((int)out.n_triangles);
		print((int)out.n_vertices);
		print("----------\n");

		tool.clear();
		tool.addMesh(toolMesh);
		subtraction.a = mesh->mesh;
		subtraction.b = toolMesh;
		corkToMesh(mesh->mesh, &out);
		freeCorkTriMesh(&out);*/
		return;
		int a = glutGet(GLUT_ELAPSED_TIME);
		subtraction.subtract();
		int b = glutGet(GLUT_ELAPSED_TIME);
		print(b - a);
		/*collisions.clear();

		mesh->resetVerticesSelected();
		verticesNearby.clear();
		for (auto i : mesh->vertices){
			if (Phantom::distanceSq(i->position) < 2.0f * 2.0f){
				verticesNearby.push_back(i);
				i->selected = true;
			}
		}

		trianglesNearby.clear();
		for (auto i : mesh->triangles){
			if (i->vertices[0]->selected || i->vertices[1]->selected || i->vertices[2]->selected){
				trianglesNearby.push_back(i);
				i->selected = true;
			}
		}

		verticesInManager.clear();
		for (auto i : cuttingMesh->m_positions){
			verticesInManager.push_back(mesh->addVertice((Vec3)i));
		}
		cuttingTriangles.clear();
		for (int i = 0; i < cuttingMesh->m_indices.size() / 3; i++){

			auto t = mesh->addTriangle(
				verticesInManager[cuttingMesh->m_indices[i * 3 + 0]],
				verticesInManager[cuttingMesh->m_indices[i * 3 + 1]],
				verticesInManager[cuttingMesh->m_indices[i * 3 + 2]]
				);
			cuttingTriangles.push_back(t);
		}

		for (int i = 0; i < cuttingTriangles.size(); i++){
			if (i > 1000) break;
			auto t = cuttingTriangles[i];

			for (int i = 0; i < trianglesNearby.size(); i++){
				auto j = trianglesNearby[i];
				checkColisionTriangle(t->vertices[0], t->vertices[1], j);
				checkColisionTriangle(t->vertices[1], t->vertices[2], j);
				checkColisionTriangle(t->vertices[2], t->vertices[0], j);
			}

			for (int i = 0; i < trianglesNearby.size(); i++){
				auto j = trianglesNearby[i];
				checkColisionTriangle(j->vertices[0], j->vertices[1], t);
				checkColisionTriangle(j->vertices[1], j->vertices[2], t);
				checkColisionTriangle(j->vertices[2], j->vertices[0], t);
			}
			
		}
		*/


		
	}

	void draw(){

		/*Debug::texts.clear();
		Debug::textsColor.clear();
		Debug::textsPosition.clear();*/

		/*for (auto i : collisions){
			glPushMatrix();
			glTranslatef(i.p.x, i.p.y, i.p.z);
			glutSolidSphere(0.02f, 10, 10);
			glPopMatrix();
		}*/
		if (subtraction.triangles.size() == 0 || true) DrawMesh(toolMesh, Vec3(1.0f));
		//subtraction.draw();

		/*int index = 0;
		for (auto &i : mesh->mesh->m_positions){
			Debug::addText("  P" + to_string(index++), i);
		}*/

	}

};