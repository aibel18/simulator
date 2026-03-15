
#include <HL/hl.h>
#include <HDU/hduMatrix.h>
#include <HDU/hduError.h>

#include <HLU/hlu.h>

class Phantom
{
public:

	struct Triangle{
		Vec3 a, b, c;
		Vec3 n;
		Matrix33 m;
		Triangle(){};
		Triangle(Vec3 a, Vec3 b, Vec3 c){
			m = TraingleMatrix33(a, b, c);
			n = TriangleNormal(a, b, c);
			this->a = m * a;
			this->b = m * b;
			this->c = m * c;
		}
	};

	static vector<Triangle> triangles[2];
	static Vec3 collisionSegment[2];
	static int trianglesPos;

	static double matrix[16];
	static Vec3 position;
	static Vec3 positionPrev;
	static Quat rotation;
	static Quat rotationPrev;
	static Vec3 up;
	static Vec3 right;
	static Vec3 direction;
	static Mat44 transform;
	static Mat44 transformPrev;

	static Vec3 force;
	static Vec3 forceAdd;
	static Vec3 forcePrev;
	static Vec3 planeNormal;
	static Vec3 planePoint;

	static HHD ghHD;
	static HHLRC ghHLRC;
	static HLuint gShapeId;

	static bool button1Down;
	static bool button1Up;
	static bool button1Press;
	static bool button2Down;
	static bool button2Up;
	static bool button2Press;

	static int threadCount;

	

	static hduMatrix WorldToDevice;
	static hduMatrix DeviceToWorld;

	static Mat44 hduToMat44(hduMatrix m){
		return Mat44(
			(float)m[0][0], (float)m[0][1], (float)m[0][2], (float)m[0][3],
			(float)m[1][0], (float)m[1][1], (float)m[1][2], (float)m[1][3],
			(float)m[2][0], (float)m[2][1], (float)m[2][2], (float)m[2][3],
			(float)m[3][0], (float)m[3][1], (float)m[3][2], (float)m[3][3]
			);
	}

	static hduMatrix getWorldToDeviceTransform(void)
	{
		hduMatrix worldToView;
		hduMatrix graphicToTouch;
		hduMatrix touchToWorkspace;
		hduMatrix WorldToDevice;
		glMatrixMode(GL_MODELVIEW);
		glGetDoublev(GL_MODELVIEW_MATRIX, worldToView);
		hlGetDoublev(HL_VIEWTOUCH_MATRIX, graphicToTouch);
		hlGetDoublev(HL_TOUCHWORKSPACE_MATRIX, touchToWorkspace);

		WorldToDevice = worldToView * graphicToTouch * touchToWorkspace;

		return WorldToDevice;
	}

	

	static void beginFrame(){
		updateWorkspace();

		WorldToDevice = getWorldToDeviceTransform();
		DeviceToWorld = WorldToDevice.getInverse();

		hlBeginFrame();


		hlGetDoublev(HL_PROXY_ROTATION, matrix);
		rotationPrev = rotation;
		rotation = Quat((float)matrix[1], (float)matrix[2], (float)matrix[3], (float)matrix[0]);

		hlGetDoublev(HL_PROXY_TRANSFORM, matrix);
		transformPrev = transform;
		transform = hduToMat44(hduMatrix(matrix));

		up = (Vec3)transform.GetCol(1);
		right = (Vec3)transform.GetCol(0);
		direction = -(Vec3)transform.GetCol(2);
		positionPrev = position;
		position = (Vec3)transform.GetCol(3);
		//position = position*0.0 + position*1.0;

		
		hlMaterialf(HL_FRONT_AND_BACK, HL_STIFFNESS, 0.7f);
		hlMaterialf(HL_FRONT_AND_BACK, HL_DAMPING, 0.1f);
		hlMaterialf(HL_FRONT_AND_BACK, HL_STATIC_FRICTION, 0.2f);
		hlMaterialf(HL_FRONT_AND_BACK, HL_DYNAMIC_FRICTION, 0.3f);

		button1Down = false;
		button2Down = false;
		button1Up = false;
		button2Up = false;
		hlCheckEvents();
		
		//hlBeginShape(HL_SHAPE_FEEDBACK_BUFFER, gShapeId);
	}

	static void updateWorkspace()
	{
		GLdouble projection[16];
		Mat44 p = ProjectionMatrix(45, 16.0f/9.0f, 2, 10);
		for (int i = 0; i < 16; i++) projection[i] = p[i];
		hlMatrixMode(HL_TOUCHWORKSPACE);
		hlLoadIdentity();
		hluFitWorkspace(projection);

	}

	static void endFrame(){

		//hlEndShape();
		hlEndFrame();
	}

	static void draw(){

	
	}

	
	static void pickParticles(){
		/*particles.clear();
		for (int i = 0; i < g_positions.size(); i++){
			float length = LengthSq((Vec3)g_positions[i] - position);
			if (length < 0.3f * 0.3f){
				particles.push_back(make_pair(i, sqrt(length)));
			}
		}*/
	}


	/*static void updateParticles(){
		velocity = Vec3(0.0f);
		for (pair<int, float> &i : particles){

			Vec3 dir = position - (Vec3)g_positions[i.first];
			float dist = Length(dir);
			dir /= dist;
			dir *= dist - i.second;
			Vec3 p = (Vec3)g_positions[i.first] + dir;
			Vec3 prev = g_positions[i.first];
			g_positions[i.first].x = (p.x) / 1.0f;
			g_positions[i.first].y = (p.y) / 1.0f;
			g_positions[i.first].z = (p.z) / 1.0f;
			g_velocities[i.first] *= 0.01f;

			velocity += (Vec3)g_positions[i.first] - prev;

		}
		if (particles.size()) velocity /= (float)particles.size();
	}*/

	static void HLCALLBACK button1DownCallback(HLenum event, HLuint object, HLenum thread, HLcache *cache, void *userdata)
	{

		flexGetParticles(g_flex, &g_positions[0].x, g_positions.size(), eFlexMemoryHost);
		pickParticles();

		button1Down = true;
		button1Press = true;

		/*g_phantomButtonCount++;
		assert(g_phantomParticle == -1);

		// need up to date positions
		flexGetParticles(g_flex, &g_positions[0].x, g_positions.size(), eFlexMemoryHost);
		flexGetVelocities(g_flex, &g_velocities[0].x, g_velocities.size(), eFlexMemoryHost);

		g_phantomParticle = PickParticleRadius(g_params.phantomPosition, &g_positions[0], &g_phases[0], g_positions.size(), g_params.mRadius*3.0f);


		if (g_phantomParticle != -1)
		{
			printf("picked: %d, mass: %f v: %f %f %f\n", g_phantomParticle, g_positions[g_phantomParticle].w, g_velocities[g_phantomParticle].x, g_velocities[g_phantomParticle].y, g_velocities[g_phantomParticle].z);

			g_positions[g_phantomParticle].w *= 0.001f;		// increase picked particle's mass to force it towards the point

			flexSetParticles(g_flex, &g_positions[0].x, g_positions.size(), eFlexMemoryHost);
		}*/

	}

	static void HLCALLBACK button1UpCallback(HLenum event, HLuint object, HLenum thread, HLcache *cache, void *userdata)
	{
		//particles.clear();

		button1Up = true;
		button1Press = false;

		/*if (g_phantomParticle != -1)
		{

			// put particle mass back where it was
			g_positions[g_phantomParticle].w *= 1000.0f;

			// need to update positions straight away otherwise particle might be left with increased mass
			flexSetParticles(g_flex, &g_positions[0].x, g_positions.size(), eFlexMemoryHost);

			g_phantomParticle = -1;
		}*/


	}
	static void HLCALLBACK button2UpCallback(HLenum event, HLuint object, HLenum thread, HLcache *cache, void *userdata)
	{
		button2Up = true;
		button2Press = false;
	}

	static void HLCALLBACK button2DownCallback(HLenum event, HLuint object, HLenum thread, HLcache *cache, void *userdata)
	{
		button2Down = true;
		button2Press = true;
	}

	static void HLCALLBACK motionCallback(HLenum event, HLuint object, HLenum thread,
		HLcache *cache, void *userdata)
	{


	}

	static CollisionBall balls[100];


	static DoubleBuffering<vector<pair<float, pair<Vec3, Vec3>>>> segments;
	static DoubleBuffering<vector<Vec3>> particles;



	static void HLCALLBACK computeForceCB(HDdouble f[3], HLcache *cache, void *userdata)
	{

		hduMatrix handTransform;
		hlCacheGetDoublev(cache, HL_PROXY_TRANSFORM, handTransform);
		hduMatrix t = DeviceToWorld;
		hduMatrix handTransformWorld = t.multLeft(handTransform);
		
		Mat44 matrix = hduToMat44(handTransformWorld);

		matrix.SetCol(0, Normalize(matrix.GetCol(0)));
		matrix.SetCol(1, Normalize(matrix.GetCol(1)));
		matrix.SetCol(2, Normalize(matrix.GetCol(2)));

		Vec3 direction = -(Vec3)matrix.GetCol(2);
		Vec3 position = (Vec3)matrix.GetCol(3);
		Vec3 ajustPosition = direction*1.3f;
		Vec3 a = position + ajustPosition - 3.75f * direction;
		Vec3 b = position + ajustPosition + 3.3f * direction;

		int nForces = 0;

		threadCount++;
		// Get the time delta since the last update.
		/*HDdouble instRate;
		hdGetDoublev(HD_INSTANTANEOUS_UPDATE_RATE, &instRate);
		HDdouble deltaT = 1.0 / instRate;*/
		Vec3 newforce = Vec3(0.0f);

		/*for (int p = 0; p < 2; p++){
			float f = p / 10.0f;
			Vec3 d = a*f + b*(1.0f - f);
			for (int i = 0; i < 5; i++) balls[p].compute(d);
			newforce += (balls[p].pos - d) * 10.0f;
			nForces++;
		}*/
		
		

		/*
		long long int i;
		for (i = 0; i < 100000000; i++);
		printf("%lli\n", i);
		return;
		*/

		auto &seg = segments.read();
		auto &pa = particles.read();
		if (!pa.size()) return;
		for (auto &s : seg){
			a = Transform(matrix, s.second.first);
			b = Transform(matrix, s.second.second);
			float radius = s.first*0.8f + g_params.mSolidRestDistance * 0.5f * g_pointScale;
			for (int i = 0; i < pa.size(); i++){
				Vec3 p = pa[i];
				Vec3 c;
				float l = DistSqPointSegment(a, b, p, c);
				if (l < radius*radius){
					newforce += Normalize(c - p) * (radius - sqrt(l));
					nForces++;
				}
			}
		}
		newforce *= 1.0f;
		//Debug::addLine(b, b+newforce);
		
		if (nForces) newforce /= (float)nForces;
		

		Mat44 WordToDevice = hduToMat44(DeviceToWorld.getInverse());
		newforce = WordToDevice*newforce;

		float l = Length(newforce);
		if (l >5.0f) newforce = newforce / l * 5.0f;
		force = force * 0.9f + newforce * 0.1f;
		//Debug::addLine(a, a+force);

		/*for (auto &t : triangles[trianglesPos]){

			const Vec3 aR = t.a;
			const Vec3 bR = t.b;
			const Vec3 cR = t.c;
			const Vec3 pAR = t.m * collisionSegment[0];
			const Vec3 pBR = t.m * collisionSegment[1];

			float dist = FLT_MAX, f;

			if (PointInTriangle((Vec2)pAR, (Vec2)aR, (Vec2)bR, (Vec2)cR)){
				f = pAR.z - aR.z;
				if (f > -0.1f && f < dist) dist = f;
			}
			if (PointInTriangle((Vec2)pBR, (Vec2)aR, (Vec2)bR, (Vec2)cR)){
				f = pBR.z - aR.z;
				if (f > -0.1f && f < dist) dist = f;
			}
			float sf;
			if (SegmentsIntersection((Vec2)pAR, (Vec2)pBR, (Vec2)aR, (Vec2)bR, sf)){
				Vec3 p = pAR + (pBR - pAR)*sf;
				f = p.z - aR.z;
				if (f > -0.1f && f < dist) dist = f;
			}
			if (SegmentsIntersection((Vec2)pAR, (Vec2)pBR, (Vec2)bR, (Vec2)cR, sf)){
				Vec3 p = pAR + (pBR - pAR)*sf;
				f = p.z - aR.z;
				if (f > -0.1f && f < dist) dist = f;
			}
			if (SegmentsIntersection((Vec2)pAR, (Vec2)pBR, (Vec2)cR, (Vec2)aR, sf)){
				Vec3 p = pAR + (pBR - pAR)*sf;
				f = p.z - aR.z;
				if (f > -0.1f && f < dist) dist = f;
			}

			if (dist < 0.15f){
				force += t.n*(0.15f - dist);
				nForces++;
			}
			//if(dist < 9999999) Debug::addLine((a + b + c) / 3.0f, (a + b + c) / 3.0f + n * dist * 1.0f);
		}

		if (nForces) force /= (float)nForces;
		force *= 6.0f;*/

		///float l = Length(force);
		//if (l > 5.0f) force = force / l * 5.0f;
		
		//Debug::addLine(pB, pB + force*3.0f);
		
		f[0] = force.x;
		f[1] = force.y;
		f[2] = force.z;

	}


	static void initHL()
	{
		ghHD = HD_INVALID_HANDLE;
		HHLRC ghHLRC = 0;

		HDErrorInfo error;

		ghHD = hdInitDevice(HD_DEFAULT_DEVICE);
		if (HD_DEVICE_ERROR(error = hdGetError()))
		{
			hduPrintError(stderr, &error, "Failed to initialize haptic device");
			fprintf(stderr, "Press any key to exit");
			getchar();
			exit(-1);
		}

		ghHLRC = hlCreateContext(ghHD);
		hlMakeCurrent(ghHLRC);

		hlEnable(HL_HAPTIC_CAMERA_VIEW);

		gShapeId = hlGenShapes(1);

		hlTouchableFace(HL_FRONT);

		hlAddEventCallback(HL_EVENT_MOTION, HL_OBJECT_ANY, HL_CLIENT_THREAD, &motionCallback, NULL);
		hlAddEventCallback(HL_EVENT_1BUTTONDOWN, HL_OBJECT_ANY, HL_CLIENT_THREAD, &button1DownCallback, NULL);
		hlAddEventCallback(HL_EVENT_1BUTTONUP, HL_OBJECT_ANY, HL_CLIENT_THREAD, &button1UpCallback, NULL);
		hlAddEventCallback(HL_EVENT_2BUTTONDOWN, HL_OBJECT_ANY, HL_CLIENT_THREAD, &button2DownCallback, NULL);
		hlAddEventCallback(HL_EVENT_2BUTTONUP, HL_OBJECT_ANY, HL_CLIENT_THREAD, &button2UpCallback, NULL);

		HLuint effect = hlGenEffects(1);

		hlBeginFrame();
		hlCallback(HL_EFFECT_COMPUTE_FORCE, (HLcallbackProc)computeForceCB, NULL);
		hlStartEffect(HL_EFFECT_CALLBACK, effect);
		hlEndFrame();

		transform = Mat44::kIdentity;
		transformPrev = transform;
	}

	static float distanceSq(Vec3 v){
		return LengthSq(v - position);
	}
	static float distance(Vec3 v){
		return Length(v - position);
	}
	
};

double Phantom::matrix[16];
Vec3 Phantom::position;
Vec3 Phantom::positionPrev;
Vec3 Phantom::up;
Vec3 Phantom::right;
Vec3 Phantom::direction;
Vec3 Phantom::force;
Vec3 Phantom::forceAdd;
Vec3 Phantom::forcePrev;
Mat44 Phantom::transform;
Mat44 Phantom::transformPrev;
bool Phantom::button1Down;
bool Phantom::button2Down;
bool Phantom::button1Up;
bool Phantom::button2Up;
bool Phantom::button1Press;
bool Phantom::button2Press;
Quat Phantom::rotation;
Quat Phantom::rotationPrev;

Vec3 Phantom::planeNormal;
Vec3 Phantom::planePoint;
int Phantom::threadCount = 0;

vector<Phantom::Triangle> Phantom::triangles[2];
int Phantom::trianglesPos=0;
Vec3 Phantom::collisionSegment[2];

HHD Phantom::ghHD;
HHLRC Phantom::ghHLRC;
HLuint Phantom::gShapeId;



hduMatrix Phantom::WorldToDevice;
hduMatrix Phantom::DeviceToWorld;
CollisionBall Phantom::balls[100];

DoubleBuffering<vector<pair<float, pair<Vec3, Vec3>>>> Phantom::segments;
DoubleBuffering<vector<Vec3>> Phantom::particles;