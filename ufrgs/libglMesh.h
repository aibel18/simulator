#include <igl/circulation.h>
#include <igl/collapse_edge.h>
#include <igl/readOFF.h>
#include <igl/edge_flaps.h>
#include <igl/read_triangle_mesh.h>
#include <igl/per_vertex_normals.h>
#include <Eigen/Core>

class LibglMesh{
public:
	Eigen::MatrixXf V;
	Eigen::MatrixXi F;

	Mesh *mesh;

	LibglMesh(Mesh *m){
		mesh = m;
	}

	LibglMesh(){
		mesh = NULL;
	}

	void newMesh(){
		mesh = new Mesh();
	}

	void translate(Vec3 &t){
		V.rowwise() += Eigen::Vector3f(t.x, t.y, t.z).transpose();
	}

	void update(){

		V.resize(mesh->m_positions.size(), 3);
		for (int i = 0; i < mesh->m_positions.size(); i++){
			V(i, 0) = mesh->m_positions[i].x;
			V(i, 1) = mesh->m_positions[i].y;
			V(i, 2) = mesh->m_positions[i].z;
		}
		F.resize(mesh->m_indices.size() / 3, 3);
		for (int i = 0; i < mesh->m_indices.size() / 3; i++){
			F(i, 0) = mesh->m_indices[i * 3 + 0];
			F(i, 1) = mesh->m_indices[i * 3 + 1];
			F(i, 2) = mesh->m_indices[i * 3 + 2];
		}

	}

	void normalize(){
		V.rowwise() -= V.colwise().mean();
		V /= (V.colwise().maxCoeff() - V.colwise().minCoeff()).maxCoeff();
	}

	void updateMesh(){

		mesh->m_positions.resize(V.rows());
		for (int i = 0; i < V.rows(); i++){
			mesh->m_positions[i].x = V(i, 0);
			mesh->m_positions[i].y = V(i, 1);
			mesh->m_positions[i].z = V(i, 2);
		}
		mesh->m_indices.resize(F.rows() * 3);
		for (int i = 0; i < F.rows(); i++){
			mesh->m_indices[i * 3 + 0] = F(i, 0);
			mesh->m_indices[i * 3 + 1] = F(i, 1);
			mesh->m_indices[i * 3 + 2] = F(i, 2);
		}

		mesh->CalculateNormals();

	}

	void draw(){
		DrawMesh(mesh, Vec3(0.0f));
	}

	void copyMesh(Mesh *m){
		if(mesh == NULL) newMesh();
		*mesh = *m;
	}

};