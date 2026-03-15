
class CollisionBall{
public:
	struct Triangle{
		Vec3 a, b, c;
		Vec3 center;
		Vec3 n;
		Matrix33 m;
		Triangle(){};
		Triangle(Vec3 a, Vec3 b, Vec3 c){
			m = TraingleMatrix33(a, b, c);
			n = TriangleNormal(a, b, c);
			this->a = a;
			this->b = b;
			this->c = c;
			center = (a + b + c) / 3.0f;
		}
	};

	static vector<Triangle> triangles[3];
	static int trianglesPos;

	Vec3 pos = Vec3(0.0f);
	float radius = 0.05f;
	CollisionBall(){};
	CollisionBall(Vec3 pos, float radius = 0.5f){
		this->pos = pos;
		this->radius = radius;
	}

	void compute(Vec3 dest){
		float minDist = FLT_MAX;
		Vec3 step = dest - pos;
		float l = Length(step);
		float stepSize = radius*0.5f;
		if (l > stepSize) step = step / l * stepSize;
		pos += step;
		int tp = trianglesPos;
		for (int i = 0; i < triangles[tp].size(); i++){
			if (LengthSq(triangles[tp][i].center - pos) > radius*radius*10.0f) continue;
			Vec3 c;
			float l = DistPointTri(pos, triangles[tp][i].a, triangles[tp][i].b, triangles[tp][i].c, c);
			if (l < radius * radius){
				pos -= triangles[tp][i].n * (sqrt(l) - radius);
				//print(c);
			}
		}
	}

	void draw(){
		glPushMatrix();
		glTranslatef(pos.x, pos.y, pos.z);
		glutSolidSphere(radius, 15, 15);
		glPopMatrix();
	}

	static void nextTrianglePosition(){
		trianglesPos = (trianglesPos + 1) % 3;
	}
	static void clearTriangles(){
		triangles[(trianglesPos + 1) % 3].clear();
	}
	static void addTriangle(Vec3 a, Vec3 b, Vec3 c){
		triangles[(trianglesPos + 1) % 3].push_back(Triangle(a, b, c));
	}

};
vector<CollisionBall::Triangle> CollisionBall::triangles[3];
int CollisionBall::trianglesPos = 0;