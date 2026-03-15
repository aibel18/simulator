#pragma warning(disable: 4018) // signed/unsigned mismatch warning

#include <omp.h>
#define AXIS_X Vec3(1,0,0)
#define AXIS_Y Vec3(0,1,0)
#define AXIS_Z Vec3(0,0,1)

void print_(Vec3 v){
	printf("Vec3(%f %f %f)", v.x, v.y, v.z);
}
void print_(Vec4 v){
	printf("Vec4(%f %f %f %f)", v.x, v.y, v.z, v.w);
}
void print_(Colour v){
	printf("Colour(%f %f %f %f)", v.r, v.g, v.b, v.a);
}
void print_(int i){
	printf("%d", i);
}
void print_(float a){
	printf("%f", a);
}
void print_(char *s){
	printf("%s", s);
}
void print_(const char *s){
	printf("%s", s);
}
void print_(unsigned i){
	printf("%u", i);
}
void print_(double i){
	printf("%lf", i);
}
void print(Mat44 m){
	printf("Matrix:\n(%f\t%f\t%f\t%f)\n (%f\t%f\t%f\t%f)\n (%f\t%f\t%f\t%f)\n (%f\t%f\t%f\t%f)\n"
		, m.columns[0][0], m.columns[1][0], m.columns[2][0], m.columns[3][0]
		, m.columns[0][1], m.columns[1][1], m.columns[2][1], m.columns[3][1]
		, m.columns[0][2], m.columns[1][2], m.columns[2][2], m.columns[3][2]
		, m.columns[0][3], m.columns[1][3], m.columns[2][3], m.columns[3][3]);
}

template <typename Type>
void print(Type a){
	print_(a); printf("\n");
}
template <typename Typea, typename Typeb>
void print(Typea a, Typeb b){
	print_(a); printf(" ");
	print_(b); printf("\n");
}
template <typename Type>
void print(Type a, Type b, Type c){
	print_(a); printf(" ");
	print_(b); printf(" ");
	print_(c); printf("\n");
}
template <typename Type>
void print(Type a, Type b, Type c, Type d){
	print_(a); printf(" ");
	print_(b); printf(" ");
	print_(c); printf(" ");
	print_(d); printf("\n");
}
template <typename Type>
void print(Type a, Type b, Type c, Type d, Type e){
	print_(a); printf(" ");
	print_(b); printf(" ");
	print_(c); printf(" ");
	print_(d); printf(" ");
	print_(e); printf("\n");
}
template <typename Type>
void print(Type a, Type b, Type c, Type d, Type e, Type f){
	print_(a); printf(" ");
	print_(b); printf(" ");
	print_(c); printf(" ");
	print_(d); printf(" ");
	print_(e); printf(" ");
	print_(f); printf("\n");
}
template <typename Type>
void print(Type a, Type b, Type c, Type d, Type e, Type f, Type g){
	print_(a); printf(" ");
	print_(b); printf(" ");
	print_(c); printf(" ");
	print_(d); printf(" ");
	print_(e); printf(" ");
	print_(f); printf(" ");
	print_(g); printf("\n");
}


#define ABORT(){ printf("Error in %s:%d\n", __FILE__, __LINE__); abort(); }
#define ABORT_(error){ printf(error" - %s:%d\n", __FILE__, __LINE__); abort(); }
#define ASSERT(cond){ if (!(cond)){ printf("Error in %s:%d\n", __FILE__, __LINE__); abort(); } }
#define ASSERT_(cond, error){ if (!(cond)){ printf(error" - %s:%d\n", __FILE__, __LINE__); abort(); } }
#define TRACE printf("%s:%d\n", __FILE__, __LINE__);
#define IGNORE_BEGIN if(0){
#define IGNORE_END }
void CopyMesh(Mesh *dst, Mesh *src){

	dst->m_positions.resize(src->m_positions.size());
	for (int i = 0; i < src->m_positions.size(); i++) dst->m_positions[i] = src->m_positions[i];

	dst->m_indices.resize(src->m_indices.size());
	for (int i = 0; i < src->m_indices.size(); i++) dst->m_indices[i] = src->m_indices[i];

	dst->m_colours.resize(src->m_colours.size());
	for (int i = 0; i < src->m_colours.size(); i++) dst->m_colours[i] = src->m_colours[i];

	dst->m_normals.resize(src->m_normals.size());
	for (int i = 0; i < src->m_normals.size(); i++) dst->m_normals[i] = src->m_normals[i];

	dst->m_texcoords[0].resize(src->m_texcoords[0].size());
	for (int i = 0; i < src->m_texcoords[0].size(); i++) dst->m_texcoords[0][i] = src->m_texcoords[0][i];

	dst->m_texcoords[1].resize(src->m_texcoords[1].size());
	for (int i = 0; i < src->m_texcoords[1].size(); i++) dst->m_texcoords[1][i] = src->m_texcoords[1][i];

}

Vec3 ProjectPointToLine(Vec3 a, Vec3 b, Vec3 p){
	const Vec3 AP = p - a;
	const Vec3 AB = b - a;
	return a + Dot(AP, AB) / Dot(AB, AB) * AB;
}

Vec3 inline TriangleNormal(const Vec3 &a, const Vec3 &b, const Vec3 &c){
	return Normalize(Cross(b - a, c - a));
}

bool inline IsClockwise(Vec2 &a, Vec2 &b, Vec2 &c){
	const float fa = (b.x - a.x) * (b.y + a.y);
	const float fb = (c.x - b.x) * (c.y + b.y);
	const float fc = (a.x - c.x) * (a.y + c.y);

	return (fa + fb + fc) > 0.0f;
}

Mat44 TriangleMatrix(const Vec3 &a, const Vec3 &b, const Vec3 &c){
	Vec3 x = Normalize(b - a);
	Vec3 z = Normalize(Cross(x, c - a));
	Vec3 y = Cross(x, z);

	return Mat44(
		x.x, y.x, z.x, 0.0f,
		x.y, y.y, z.y, 0.0f,
		x.z, y.z, z.z, 0.0f,
		0.0f, 0.0f, 0.0f, 1.0f);
}

Matrix33 TraingleMatrix33(const Vec3 &a, const Vec3 &b, const Vec3 &c){
	Vec3 x = Normalize(b - a);
	Vec3 z = Normalize(Cross(x, c - a));
	Vec3 y = Cross(x, z);

	return Matrix33(Vec3(x.x, y.x, z.x), Vec3(x.y, y.y, z.y), Vec3(x.z, y.z, z.z));
}

float inline Sign(const Vec2 &p1, const Vec2 &p2, const Vec2 &p3)
{
	return (p1.x - p3.x) * (p2.y - p3.y) - (p2.x - p3.x) * (p1.y - p3.y);
}

bool inline PointInTriangle(const Vec2 &pt, const Vec2 &v1, const Vec2 &v2, const Vec2 &v3)
{
	bool b1, b2, b3;

	b1 = Sign(pt, v1, v2) < 0.0f;
	b2 = Sign(pt, v2, v3) < 0.0f;
	b3 = Sign(pt, v3, v1) < 0.0f;

	return ((b1 == b2) && (b2 == b3));
}

bool SegmentsIntersection(const Vec2 &p0, const Vec2 &p1, const Vec2 &p2, const Vec2 &p3, Vec2 &r){
	float s1_x, s1_y, s2_x, s2_y;
	s1_x = p1.x - p0.x;     s1_y = p1.y - p0.y;
	s2_x = p3.x - p2.x;     s2_y = p3.y - p2.y;

	float s, t;
	s = (-s1_y * (p0.x - p2.x) + s1_x * (p0.y - p2.y)) / (-s2_x * s1_y + s1_x * s2_y);
	t = (s2_x * (p0.y - p2.y) - s2_y * (p0.x - p2.x)) / (-s2_x * s1_y + s1_x * s2_y);

	if (s >= 0 && s <= 1 && t >= 0 && t <= 1)
	{
		// Collision detected
		r.x = p0.x + (t * s1_x);
		r.y = p0.y + (t * s1_y);
		return true;
	}

	return false; // No collision
}

bool SegmentsIntersection(const Vec2 &p0, const Vec2 &p1, const Vec2 &p2, const Vec2 &p3, float &f){
	float s1_x, s1_y, s2_x, s2_y;
	s1_x = p1.x - p0.x;     s1_y = p1.y - p0.y;
	s2_x = p3.x - p2.x;     s2_y = p3.y - p2.y;

	float s, t;
	s = (-s1_y * (p0.x - p2.x) + s1_x * (p0.y - p2.y)) / (-s2_x * s1_y + s1_x * s2_y);
	t = (s2_x * (p0.y - p2.y) - s2_y * (p0.x - p2.x)) / (-s2_x * s1_y + s1_x * s2_y);

	if (s >= 0 && s <= 1 && t >= 0 && t <= 1)
	{
		// Collision detected
		f = t;
		return true;
	}

	return false; // No collision
}
bool SegmentsIntersection(const Vec2 &p0, const Vec2 &p1, const Vec2 &p2, const Vec2 &p3){
	float s1_x, s1_y, s2_x, s2_y;
	s1_x = p1.x - p0.x;     s1_y = p1.y - p0.y;
	s2_x = p3.x - p2.x;     s2_y = p3.y - p2.y;

	float s, t;
	s = (-s1_y * (p0.x - p2.x) + s1_x * (p0.y - p2.y)) / (-s2_x * s1_y + s1_x * s2_y);
	t = (s2_x * (p0.y - p2.y) - s2_y * (p0.x - p2.x)) / (-s2_x * s1_y + s1_x * s2_y);

	return (s >= 0 && s <= 1 && t >= 0 && t <= 1);
}

float DistSqPointSegment(const Vec2 &a, const Vec2 &b, const Vec2 &p){
	float l = LengthSq(a - b);
	if (l == 0.0f) return LengthSq(p - a);
	float t = Dot(p - a, b - a) / l;
	if (t < 0.0f) return LengthSq(p - a);
	else if (t > 1.0f) return LengthSq(p - b);
	return LengthSq(p - (a + t * (b - a)));
}
float DistSqPointSegment(const Vec3 &a, const Vec3 &b, const Vec3 &p){
	float l = LengthSq(a - b);
	if (l == 0.0f) return LengthSq(p - a);
	float t = Dot(p - a, b - a) / l;
	if (t < 0.0f) return LengthSq(p - a);
	else if (t > 1.0f) return LengthSq(p - b);
	return LengthSq(p - (a + t * (b - a)));
}
float DistSqPointSegment(const Vec3 &a, const Vec3 &b, const Vec3 &p, Vec3 &position){
	float l = LengthSq(a - b);
	if (l == 0.0f) return LengthSq(p - a);
	float t = Dot(p - a, b - a) / l;
	if (t < 0.0f){
		position = a;
		return LengthSq(p - a);
	}
	else if (t > 1.0f){
		position = b;
		return LengthSq(p - b);
	}
	position = (a + t * (b - a));
	return LengthSq(p - position);
}

float Angle(Vec2 a, Vec2 b){
	const float dot = a.x*b.x + a.y*b.y;
	const float det = a.x*b.y - a.y*b.x;
	const float angle = atan2(det, dot);
	if (angle < 0.0f) return 2.0f * (float)M_PI + angle;
	return angle;
}

Mesh *CreateCube(){
	Mesh *m = new Mesh();
	m->m_positions.push_back(Point3(0.0f, 0.0f, 0.0f));
	m->m_positions.push_back(Point3(0.0f, 0.0f, 1.0f));
	m->m_positions.push_back(Point3(0.0f, 1.0f, 0.0f));
	m->m_positions.push_back(Point3(0.0f, 1.0f, 1.0f));
	m->m_positions.push_back(Point3(1.0f, 0.0f, 0.0f));
	m->m_positions.push_back(Point3(1.0f, 0.0f, 1.0f));
	m->m_positions.push_back(Point3(1.0f, 1.0f, 0.0f));
	m->m_positions.push_back(Point3(1.0f, 1.0f, 1.0f));

	m->m_indices.push_back(0);
	m->m_indices.push_back(6);
	m->m_indices.push_back(4);

	m->m_indices.push_back(0);
	m->m_indices.push_back(2);
	m->m_indices.push_back(6);

	m->m_indices.push_back(0);
	m->m_indices.push_back(3);
	m->m_indices.push_back(2);

	m->m_indices.push_back(0);
	m->m_indices.push_back(1);
	m->m_indices.push_back(3);

	m->m_indices.push_back(2);
	m->m_indices.push_back(7);
	m->m_indices.push_back(6);

	m->m_indices.push_back(2);
	m->m_indices.push_back(3);
	m->m_indices.push_back(7);

	m->m_indices.push_back(4);
	m->m_indices.push_back(6);
	m->m_indices.push_back(7);

	m->m_indices.push_back(4);
	m->m_indices.push_back(7);
	m->m_indices.push_back(5);

	m->m_indices.push_back(0);
	m->m_indices.push_back(4);
	m->m_indices.push_back(5);

	m->m_indices.push_back(0);
	m->m_indices.push_back(5);
	m->m_indices.push_back(1);

	m->m_indices.push_back(1);
	m->m_indices.push_back(5);
	m->m_indices.push_back(7);

	m->m_indices.push_back(1);
	m->m_indices.push_back(7);
	m->m_indices.push_back(3);

	m->CalculateNormals();

	return m;
}

Vec3 Barycentric(Vec2 p, Vec2 a, Vec2 b, Vec2 c) {
	Vec2 v0 = b - a, v1 = c - a, v2 = p - a;
	float d00 = Dot(v0, v0);
	float d01 = Dot(v0, v1);
	float d11 = Dot(v1, v1);
	float d20 = Dot(v2, v0);
	float d21 = Dot(v2, v1);
	float denom = d00 * d11 - d01 * d01;
	
	float v = (d11 * d20 - d01 * d21) / denom;
	float w = (d00 * d21 - d01 * d20) / denom;
	float u = 1.0f - v - w;
	return Vec3(u, v, w);
}

Vec3 Cartesian(Vec3 barycentric, Vec3 a, Vec3 b, Vec3 c) {
	return barycentric.x * a + barycentric.y * b + barycentric.z * c;
}

float DistPointPlane(Vec3 p, Vec3 orig, Vec3 n){
	Vec3 v = p - orig;
	return v.x * n.x + v.y * n.y + v.z * n.z;
}
Vec3 Gradient5(float v, const bool inverse = false){

	if (v < 0) v = 0;
	else if (v > 1) v = 1;
	if (inverse) v = 1.0f - v;

	const float m = 4.0f*v;
	const int n = int(m);
	const float f = m - n;

	switch (n){
	case 0:
		return Vec3(1.0f, f, 0.0f);
	case 1:
		return Vec3(1.0f - f, 1.0f, 0.0f);
	case 2:
		return Vec3(0.0f, 1.0f, f);
	case 3:
		return Vec3(0, 1.0f - f, 1.0f);
	}
	return Vec3(f, 0.0f, 1.0f);

}
Vec3 Gradient6(float v, const bool inverse = false){

	if (v < 0) v = 0;
	else if (v > 1) v = 1;
	if (inverse) v = 1.0f - v;

	const float m = 6.0f*v;
	const int n = int(m);
	const float f = m - n;

	switch (n){
	case 0:
		return Vec3(1.0f, f, 0.0f);
	case 1:
		return Vec3(1.0f - f, 1.0f, 0.0f);
	case 2:
		return Vec3(0.0f, 1.0f, f);
	case 3:
		return Vec3(0, 1.0f - f, 1.0f);
	case 4:
		return Vec3(f, 0.0f, 1.0f);
	}
	return Vec3(1.0f, 0.0f, 1.0f - f);
}
int PickActiveParticle(Vec3 origin, Vec3 dir, Vec4* particles, int* phases, int* actives, int n, float radius, float &t)
{
	float maxDistSq = radius*radius;
	float minT = FLT_MAX;
	int minIndex = -1;

	for (int i = 0; i < n; ++i)
	{
		int index = actives[i];
		if (phases[index] & eFlexPhaseFluid)
			continue;


		Vec3 delta = Vec3(particles[index]) - origin;
		float t = Dot(delta, dir);

		if (t > 0.0f)
		{
			Vec3 perp = delta - t*dir;

			float dSq = LengthSq(perp);

			if (dSq < maxDistSq && t < minT)
			{
				minT = t;
				minIndex = index;
			}
		}
	}

	t = minT;

	return minIndex;
}

void meshSmooth(Mesh *m, float f = 1.0f){
	static vector <Vec4> sum;
	static vector <Vec4> sumTex;
	static vector <float> n;
	static vector <Colour> sumColour;
	sum.clear();
	sum.resize(m->m_positions.size(), 0.0f);

	if (m->m_tex3Dcoords.size()){
		sumTex.clear();
		sumTex.resize(m->m_tex3Dcoords.size(), 0.0f);
	}

#pragma omp parallel sections
{
#pragma omp section
	{
		for (int i = 0; i < m->m_indices.size(); i += 3){
			sum[m->m_indices[i + 0]].x += m->m_positions[m->m_indices[i + 1]].x + m->m_positions[m->m_indices[i + 2]].x;
			sum[m->m_indices[i + 1]].x += m->m_positions[m->m_indices[i + 2]].x + m->m_positions[m->m_indices[i + 0]].x;
			sum[m->m_indices[i + 2]].x += m->m_positions[m->m_indices[i + 0]].x + m->m_positions[m->m_indices[i + 1]].x;
		}
	}
#pragma omp section
	{
		for (int i = 0; i < m->m_indices.size(); i += 3){
			sum[m->m_indices[i + 0]].y += m->m_positions[m->m_indices[i + 1]].y + m->m_positions[m->m_indices[i + 2]].y;
			sum[m->m_indices[i + 1]].y += m->m_positions[m->m_indices[i + 2]].y + m->m_positions[m->m_indices[i + 0]].y;
			sum[m->m_indices[i + 2]].y += m->m_positions[m->m_indices[i + 0]].y + m->m_positions[m->m_indices[i + 1]].y;
		}
	}
#pragma omp section
	{
		for (int i = 0; i < m->m_indices.size(); i += 3){
			sum[m->m_indices[i + 0]].z += m->m_positions[m->m_indices[i + 1]].z + m->m_positions[m->m_indices[i + 2]].z;
			sum[m->m_indices[i + 1]].z += m->m_positions[m->m_indices[i + 2]].z + m->m_positions[m->m_indices[i + 0]].z;
			sum[m->m_indices[i + 2]].z += m->m_positions[m->m_indices[i + 0]].z + m->m_positions[m->m_indices[i + 1]].z;
		}
	}
#pragma omp section
	{
		for (int i = 0; i < m->m_indices.size(); i += 3){
			sum[m->m_indices[i + 0]].w += 2.0f;
			sum[m->m_indices[i + 1]].w += 2.0f;
			sum[m->m_indices[i + 2]].w += 2.0f;
		}
	}
#pragma omp section
	{
		for (int i = 0; i < m->m_indices.size(); i += 3){
			sumTex[m->m_indices[i + 0]].x += m->m_tex3Dcoords[m->m_indices[i + 1]].x + m->m_tex3Dcoords[m->m_indices[i + 2]].x;
			sumTex[m->m_indices[i + 1]].x += m->m_tex3Dcoords[m->m_indices[i + 2]].x + m->m_tex3Dcoords[m->m_indices[i + 0]].x;
			sumTex[m->m_indices[i + 2]].x += m->m_tex3Dcoords[m->m_indices[i + 0]].x + m->m_tex3Dcoords[m->m_indices[i + 1]].x;
		}
	}
#pragma omp section
	{
		for (int i = 0; i < m->m_indices.size(); i += 3){
			sumTex[m->m_indices[i + 0]].y += m->m_tex3Dcoords[m->m_indices[i + 1]].y + m->m_tex3Dcoords[m->m_indices[i + 2]].y;
			sumTex[m->m_indices[i + 1]].y += m->m_tex3Dcoords[m->m_indices[i + 2]].y + m->m_tex3Dcoords[m->m_indices[i + 0]].y;
			sumTex[m->m_indices[i + 2]].y += m->m_tex3Dcoords[m->m_indices[i + 0]].y + m->m_tex3Dcoords[m->m_indices[i + 1]].y;
		}
	}
#pragma omp section
	{
		for (int i = 0; i < m->m_indices.size(); i += 3){
			sumTex[m->m_indices[i + 0]].z += m->m_tex3Dcoords[m->m_indices[i + 1]].z + m->m_tex3Dcoords[m->m_indices[i + 2]].z;
			sumTex[m->m_indices[i + 1]].z += m->m_tex3Dcoords[m->m_indices[i + 2]].z + m->m_tex3Dcoords[m->m_indices[i + 0]].z;
			sumTex[m->m_indices[i + 2]].z += m->m_tex3Dcoords[m->m_indices[i + 0]].z + m->m_tex3Dcoords[m->m_indices[i + 1]].z;
		}
	}
#pragma omp section
	{
		for (int i = 0; i < m->m_indices.size(); i += 3){
			sumTex[m->m_indices[i + 0]].w += 2.0f;
			sumTex[m->m_indices[i + 1]].w += 2.0f;
			sumTex[m->m_indices[i + 2]].w += 2.0f;
		}
	}
}


#pragma omp parallel for
	for (int i = 0; i < m->m_positions.size(); i++){
		m->m_positions[i] = m->m_positions[i] * (1.0f - f) + (Point3)(sum[i] / sum[i].w)*f;
	}
#pragma omp parallel for
	for (int i = 0; i < m->m_tex3Dcoords.size(); i++){
		m->m_tex3Dcoords[i] = m->m_tex3Dcoords[i] * (1.0f - f) + (Vec3)(sumTex[i] / sumTex[i].w)*f;
	}

	/*if (m->m_colours.size() > 1){
		sumColour.clear();
		sumColour.resize(m->m_colours.size(), 0.0f);
		n.clear();
		n.resize(m->m_colours.size(), 0.0f);
		for (int i = 0; i < m->m_indices.size(); i += 3){
			sumColour[m->m_indices[i + 0]] += m->m_colours[m->m_indices[i + 1]] + m->m_colours[m->m_indices[i + 2]];
			sumColour[m->m_indices[i + 1]] += m->m_colours[m->m_indices[i + 2]] + m->m_colours[m->m_indices[i + 0]];
			sumColour[m->m_indices[i + 2]] += m->m_colours[m->m_indices[i + 0]] + m->m_colours[m->m_indices[i + 1]];

			n[m->m_indices[i + 0]] += 1.0f;
			n[m->m_indices[i + 1]] += 1.0f;
			n[m->m_indices[i + 2]] += 1.0f;

		}

		for (int i = 0; i < m->m_colours.size(); i++){
			m->m_colours[i] = m->m_colours[i] * (1.0f - f) + (sumColour[i] / n[i])*f;
		}

	}*/

}

void CalculateNormals(Mesh *m)
{
	m->m_normals.resize(0);
	m->m_normals.resize(m->m_positions.size());

	int numTris = int(m->GetNumFaces());
	static vector<Vec3> norm;
	norm.resize(0);
	norm.resize(numTris, 0.0f);

#pragma omp parallel for
	for (int i = 0; i < numTris; ++i)
	{
		int a = m->m_indices[i * 3 + 0];
		int b = m->m_indices[i * 3 + 1];
		int c = m->m_indices[i * 3 + 2];

		norm[i] = Cross(m->m_positions[b] - m->m_positions[a], m->m_positions[c] - m->m_positions[a]);
	}

#pragma omp parallel for
	for (int i = 0; i < numTris; ++i){
		m->m_normals[m->m_indices[i * 3 + 0]] += norm[i];
		m->m_normals[m->m_indices[i * 3 + 1]] += norm[i];
		m->m_normals[m->m_indices[i * 3 + 2]] += norm[i];
	}

	int numVertices = int(m->GetNumVertices());

#pragma omp parallel for
	for (int i = 0; i < numVertices; ++i)
		m->m_normals[i] = Normalize(m->m_normals[i]);
}

void meshExpand(Mesh *m, float f = 0.0f){
#pragma omp parallel for
	for (int i = 0; i < m->m_positions.size(); i ++){
		m->m_positions[i] += m->m_normals[i] * f;
	}
}


float DistPointTri(Vec3 point, Vec3 ta, Vec3 tb, Vec3 tc, Vec3& closestPoint)
{
	Vec3 diff = ta - point;
	Vec3 edge0 = tb - ta;
	Vec3 edge1 = tc - ta;
	float  a00 = LengthSq(edge0);
	float a01 = Dot(edge0, edge1);
	float a11 = LengthSq(edge1);
	float b0 = Dot(diff, edge0);
	float b1 = Dot(diff, edge1);
	float c = LengthSq(diff);
	float det = fabs(a00*a11 - a01*a01);
	float s = a01*b1 - a11*b0;
	float t = a01*b0 - a00*b1;
	float sqrDistance;

	if (s + t <= det)
	{
		if (s < 0.0f)
		{
			if (t < 0.0f)  // region 4
			{
				if (b0 < 0.0f)
				{
					t = 0.0f;
					if (-b0 >= a00)
					{
						s = 1.0f;
						sqrDistance = a00 + 2.0f*b0 + c;
					}
					else
					{
						s = -b0 / a00;
						sqrDistance = b0*s + c;
					}
				}
				else
				{
					s = 0.0f;
					if (b1 >= 0.0f)
					{
						t = 0.0f;
						sqrDistance = c;
					}
					else if (-b1 >= a11)
					{
						t = 1.0f;
						sqrDistance = a11 + 2.0f*b1 + c;
					}
					else
					{
						t = -b1 / a11;
						sqrDistance = b1*t + c;
					}
				}
			}
			else  // region 3
			{
				s = 0.0f;
				if (b1 >= 0.0f)
				{
					t = 0.0f;
					sqrDistance = c;
				}
				else if (-b1 >= a11)
				{
					t = 1.0f;
					sqrDistance = a11 + 2.0f*b1 + c;
				}
				else
				{
					t = -b1 / a11;
					sqrDistance = b1*t + c;
				}
			}
		}
		else if (t < 0.0f)  // region 5
		{
			t = 0.0f;
			if (b0 >= 0.0f)
			{
				s = 0.0f;
				sqrDistance = c;
			}
			else if (-b0 >= a00)
			{
				s = 1.0f;
				sqrDistance = a00 + 2.0f*b0 + c;
			}
			else
			{
				s = -b0 / a00;
				sqrDistance = b0*s + c;
			}
		}
		else  // region 0
		{
			// minimum at interior point
			float invDet = (1.0f) / det;
			s *= invDet;
			t *= invDet;
			sqrDistance = s*(a00*s + a01*t + 2.0f*b0) +
				t*(a01*s + a11*t + 2.0f*b1) + c;
		}
	}
	else
	{
		float tmp0, tmp1, numer, denom;

		if (s < 0.0f)  // region 2
		{
			tmp0 = a01 + b0;
			tmp1 = a11 + b1;
			if (tmp1 > tmp0)
			{
				numer = tmp1 - tmp0;
				denom = a00 - 2.0f*a01 + a11;
				if (numer >= denom)
				{
					s = 1.0f;
					t = 0.0f;
					sqrDistance = a00 + 2.0f*b0 + c;
				}
				else
				{
					s = numer / denom;
					t = 1.0f - s;
					sqrDistance = s*(a00*s + a01*t + 2.0f*b0) +
						t*(a01*s + a11*t + 2.0f*b1) + c;
				}
			}
			else
			{
				s = 0.0f;
				if (tmp1 <= 0.0f)
				{
					t = 1.0f;
					sqrDistance = a11 + 2.0f*b1 + c;
				}
				else if (b1 >= 0.0f)
				{
					t = 0.0f;
					sqrDistance = c;
				}
				else
				{
					t = -b1 / a11;
					sqrDistance = b1*t + c;
				}
			}
		}
		else if (t < 0.0f)  // region 6
		{
			tmp0 = a01 + b1;
			tmp1 = a00 + b0;
			if (tmp1 > tmp0)
			{
				numer = tmp1 - tmp0;
				denom = a00 - 2.0f*a01 + a11;
				if (numer >= denom)
				{
					t = 1.0f;
					s = 0.0f;
					sqrDistance = a11 + 2.0f*b1 + c;
				}
				else
				{
					t = numer / denom;
					s = 1.0f - t;
					sqrDistance = s*(a00*s + a01*t + 2.0f*b0) +
						t*(a01*s + a11*t + 2.0f*b1) + c;
				}
			}
			else
			{
				t = 0.0f;
				if (tmp1 <= 0.0f)
				{
					s = 1.0f;
					sqrDistance = a00 + 2.0f*b0 + c;
				}
				else if (b0 >= 0.0f)
				{
					s = 0.0f;
					sqrDistance = c;
				}
				else
				{
					s = -b0 / a00;
					sqrDistance = b0*s + c;
				}
			}
		}
		else  // region 1
		{
			numer = a11 + b1 - a01 - b0;
			if (numer <= 0.0f)
			{
				s = 0.0f;
				t = 1.0f;
				sqrDistance = a11 + 2.0f*b1 + c;
			}
			else
			{
				denom = a00 - 2.0f*a01 + a11;
				if (numer >= denom)
				{
					s = 1.0f;
					t = 0.0f;
					sqrDistance = a00 + 2.0f*b0 + c;
				}
				else
				{
					s = numer / denom;
					t = 1.0f - s;
					sqrDistance = s*(a00*s + a01*t + 2.0f*b0) +
						t*(a01*s + a11*t + 2.0f*b1) + c;
				}
			}
		}
	}

	// Account for numerical round-off error.
	if (sqrDistance < 0.0f)
	{
		sqrDistance = 0.0f;
	}
	closestPoint = ta + s*edge0 + t*edge1;
	return sqrDistance;
}

Quat QuatTwoVectors(Vec3 v1, Vec3 v2){
	Vec3 a = Cross(v1, v2);
	float l1 = Length(v1);
	float l2 = Length(v2);
	float w = sqrt(l1*l1*l2*l2) + Dot(v1, v2);
	return Normalize(Quat(a.x, a.y, a.z, w));
}

Vec3 inline Transform(Mat44 m, Vec3 v){
	return (Vec3)(m * Vec4(v, 1.0f));
}

void CropImage(TgaImage *src, TgaImage *dst, int x, int y, int width, int height){

	dst->m_width = width;
	dst->m_height = height;
	dst->m_data = new uint32_t[width * height];

	for (int i = 0; i < width; i++){
		for (int j = 0; j < height; j++){
			dst->m_data[j*width + i] = src->m_data[(y+j)*width + (x+i)];
		}
	}

};
