
class TriangleMesh
{
public:

	struct triangle{
		int a, b, c;
		triangle(int _a, int _b, int _c) : a(_a), b(_b), c(_c){}
	};

	vector<Vec3> vertices;
	vector<triangle> triangles;

	TriangleMesh(){

	}

	int addVertice(Vec3 p){
		vertices.push_back(p);
		return vertices.size() - 1;
	}

	int addTriangle(int a, int b, int c){
		triangles.push_back(triangle(a, b, c));
		return triangles.size() - 1;
	}

};