#define min(a, b) (a<b?a:b)

float GRAVITY = 10.0;

struct SpringMass{

	float const radius = 0.2f;

	struct State{
		Vec3 p;
		Vec3 v;
		Vec3 f;
		State() : p(0.0f), v(0.0f), f(0.0f){};
		State(Vec3 _p, Vec3 _v) : p(_p), v(_v), f(0.0f){};
	};

	struct Particle{
		State s[8];

		float m;
		Particle(){};
		Particle(Vec3 _p, Vec3 _v, float _m = 1.0f) : m(1.0f / _m){
			s[0] = State(_p, _v);
			s[1] = State(_p, _v);
			s[2] = State(_p, _v);
			s[3] = State(_p, _v);
			s[4] = State(_p, _v);
			s[5] = State(_p, _v);
			s[6] = State(_p, _v);
			s[7] = State(_p, _v);
		};

	};
	struct Spring{
		int a, b;
		float k;
		float l;
		Spring(){};
		Spring(int _a, int _b, float _l = 1.0f, float _k = 1.0f) : a(_a), b(_b), k(_k), l(_l){};
	};

	vector<Particle> particles;
	vector<Spring> springs;
	float dt;
	float damping;
	float resistance;

	// simples
	//dt = 0.05;
	//damping = 0.001;
	//dt = 0.005;
	//damping = 0.5;

	//dt = 0.01;
	//damping = 0.01;
	//resistance = 0.01;
	SpatianHashing hash;

	SpringMass(){
		dt = 0.03;
		damping = 0.4;
		resistance = 0.2;
		hash = SpatianHashing(10);
	}

	int addParticle(Particle p){
		particles.push_back(p);
		return particles.size() - 1;
	}
	int addParticle(Vec3 p, float m = 1.0f){
		particles.push_back(Particle(p, Vec3(0.0f), m));
		return particles.size() - 1;
	}
	int addSpring(Spring s){
		springs.push_back(s);
		return springs.size() - 1;
	}
	int addSpring(int a, int b, float k = 10.0f){
		springs.push_back(Spring(a, b, Length(particles[a].s[0].p - particles[b].s[0].p), k));
		return springs.size() - 1;
	}



	void resetForces(int state){

#pragma omp parallel for
		for (int i = 0; i < particles.size(); i++){
			particles[i].s[state].f = 0.0f;
		}
	}

	void computeForces(int state){

		resetForces(state);

#pragma omp parallel for
		for (int i = 0; i < springs.size(); i++){
			Spring &s = springs[i];
			State &a = particles[s.a].s[state];
			State &b = particles[s.b].s[state];

			float dist = Length(b.p - a.p);
			Vec3 dir = (b.p - a.p) / dist;

			Vec3 f = dir * s.k * (dist - s.l) / 2.0f;
			f += dir*damping*Dot(b.v - a.v, dir);

			a.f += f;
			b.f -= f;

		}

		for (int i = 0; i < particles.size(); i++){
			auto &p = particles[i];
			p.s[state].f -= p.s[state].v*resistance;
			p.s[state].f += Vec3(0.0, -1.0, 0.0)*GRAVITY*dt;
		}
	}

	void computeRigid(int n){

		resetForces(0);
		resetForces(1);

//#pragma omp parallel for
		for (int i = 0; i < springs.size(); i++){
			Spring &s = springs[i];
			State &a = particles[s.a].s[0];
			State &b = particles[s.b].s[0];

			float dist = Length(b.p - a.p);
			Vec3 dir = (b.p - a.p) / dist;
			Vec3 f = dir * s.l;
			a.f += (b.p - f) * s.k;
			b.f += (a.p + f) * s.k;

			particles[s.a].s[1].f += s.k;
			particles[s.b].s[1].f += s.k;
		}
		
#pragma omp parallel for
		for (int i = 0; i < n; i++){
			auto &p = particles[i];
			p.s[0].p = p.s[0].f / p.s[1].f;
		}

	}

	void computeMidpoint(){

		computeForces(0); // f(n)
#pragma omp parallel for
		for (int i = 0; i < particles.size(); i++){
			auto &p = particles[i];
			p.s[1].p = p.s[0].p + p.s[0].v * (dt / 2.0f); // x(n+dt/2)
			p.s[1].v = p.s[0].v + p.s[0].f * p.m * (dt / 2.0f); // v(n+dt/2)
		}

		computeForces(1); // f(n+dt/2)
#pragma omp parallel for
		for (int i = 0; i < particles.size(); i++){
			auto &p = particles[i];
			p.s[0].p = p.s[0].p + p.s[1].v * dt; // x(n+dt)
			p.s[0].v = p.s[1].v + p.s[1].f * p.m * (dt / 2.0f); // v(n+dt)
		}
	}

	void computeRK4(){

		computeForces(0); //f(n)

#pragma omp parallel for
		for (int i = 0; i < particles.size(); i++){
			auto &p = particles[i];
			p.s[1].p = p.s[0].v; //x'(n)
			p.s[1].v = p.s[0].f * p.m; //v'(n)
		}

#pragma omp parallel for
		for (int i = 0; i < particles.size(); i++){
			auto &p = particles[i];
			p.s[2].p = p.s[0].p + p.s[1].p * (dt / 2.0f); //x(n+dt/2)
			p.s[2].v = p.s[0].v + p.s[1].v * (dt / 2.0f); //v(n+dt/2)
		}
		computeForces(2);
#pragma omp parallel for
		for (int i = 0; i < particles.size(); i++){
			auto &p = particles[i];
			p.s[3].p = p.s[2].v; //x'(n+dt/2)
			p.s[3].v = p.s[2].f * p.m; //v'(n+dt/2)
		}

#pragma omp parallel for
		for (int i = 0; i < particles.size(); i++){
			auto &p = particles[i];
			p.s[4].p = p.s[0].p + p.s[3].p * (dt / 2.0f); //x2(n+dt/2)
			p.s[4].v = p.s[0].v + p.s[3].v * (dt / 2.0f); //v2(n+dt/2)
		}
		computeForces(4);
#pragma omp parallel for
		for (int i = 0; i < particles.size(); i++){
			auto &p = particles[i];
			p.s[5].p = p.s[4].v; //x2'(n+dt/2)
			p.s[5].v = p.s[4].f * p.m; //v2'(n+dt/2)
		}

#pragma omp parallel for
		for (int i = 0; i < particles.size(); i++){
			auto &p = particles[i];
			p.s[6].p = p.s[0].p + p.s[5].p * dt; //x(n+dt)
			p.s[6].v = p.s[0].v + p.s[5].v * dt; //v(n+dt)
		}
		computeForces(6);
#pragma omp parallel for
		for (int i = 0; i < particles.size(); i++){
			auto &p = particles[i];
			p.s[7].p = p.s[6].v; //x'(n+dt)
			p.s[7].v = p.s[6].f * p.m; //v'(n+dt)
		}

#pragma omp parallel for
		for (int i = 0; i < particles.size(); i++){
			auto &p = particles[i];
			p.s[0].p = p.s[0].p + dt*(p.s[1].p / 6.0f + p.s[3].p / 3.0f + p.s[5].p / 3.0f + p.s[7].p / 6.0f);
			p.s[0].v = p.s[0].v + dt*(p.s[1].v / 6.0f + p.s[3].v / 3.0f + p.s[5].v / 3.0f + p.s[7].v / 6.0f);

		}
	}

	void computeRK2(){

		computeForces(0);

#pragma omp parallel for
		for (int i = 0; i < particles.size(); i++){
			auto &p = particles[i];
			p.s[1].p = p.s[0].p + p.s[0].v * dt;
			p.s[1].v = p.s[0].v + (p.s[0].f * p.m) * dt;
		}
		computeForces(1);

#pragma omp parallel for
		for (int i = 0; i < particles.size(); i++){
			auto &p = particles[i];
			p.s[0].p = p.s[0].p + (p.s[0].v + p.s[1].v) * 0.5f * dt;
			p.s[0].v = p.s[0].v + (p.s[0].f * p.m + p.s[1].f * p.m) * 0.5f * dt;
		}
	}

	void computeEuler(){

		computeForces(0);

#pragma omp parallel for
		for (int i = 0; i < particles.size(); i++){
			auto &p = particles[i];
			p.s[0].p = p.s[0].p + p.s[0].v * dt;
			p.s[0].v = p.s[0].v + p.s[0].f * p.m * dt;
		}

	}

	KdTree kdtree;

	void computeCollision(){

		kdtree.cloud.pts.resize(particles.size());
		//hash.clear();

#pragma omp parallel for
		for (int i = 0; i < particles.size(); i++){
			auto &p = particles[i];
			p.s[1].p = p.s[0].p;
			p.s[1].v = p.s[0].v;
			kdtree.cloud.pts[i] = p.s[0].p;
			//print(kdtree.cloud.pts[i]);
		}

		/*for (int i = 0; i < particles.size(); i++){
			auto &p = particles[i];
			hash.add(i, p.s[0].p, radius);
		}*/


		kdtree.construct();

		for (int i = 0; i < particles.size(); i++){
			auto &a = particles[i];
			//kdtree.result.clear();
			//kdtree.radiusSearch(a.s[0].p, radius + radius);
			int asd = kdtree.radiusSearch(a.s[0].p, radius + radius);
			//kdtree.result.resize(0);

			//vector<int> & result = hash.get(a.s[0].p);

			if (i == 0){
				//print(">", a.s[0].p);
				//printf("%d %d\n", kdtree.result.size(), asd);
				//printf("%d\n", result.size());
			}

			/*for (auto j : result){

				if (i == j) continue;

				auto &b = particles[j];

				Vec3 v = a.s[0].p - b.s[0].p;
				float l = LengthSq(v);

				if (l < (radius + radius) * (radius + radius)){
					l = sqrt(l);
					v /= l;
					float in = radius + radius - l;
					a.s[0].p = a.s[0].p + in * v * 0.5f;
					b.s[0].p = b.s[0].p - in * v * 0.5f;
					//a.s[0].v = l * v / dt;

					resolveCollision(a, b);
				}
			}*/

			for (int j = 0; j < kdtree.result.size(); j++){

				if (kdtree.result[j].first >= i) continue;

				auto &b = particles[kdtree.result[j].first];

				Vec3 v = a.s[0].p - b.s[0].p;
				float l = LengthSq(v);

				if (l < (radius + radius) * (radius + radius)){
					l = sqrt(l);
					v /= l;
					float in = radius + radius - l;
					a.s[0].p = a.s[0].p + in * v * 0.5f;
					b.s[0].p = b.s[0].p - in * v * 0.5f;
					//a.s[0].v = l * v / dt;

					resolveCollision(a, b);
				}
			}



			constraint(a.s[0].p.x, a.s[0].v.x, -3.0, 3.0);
			constraint(a.s[0].p.y, a.s[0].v.y, radius, 10.0);
			constraint(a.s[0].p.z, a.s[0].v.z, -3.0, 3.0);
			//a.s[0].v *= 0.0f;
		}
		particles[0].s[0].p = Phantom::position;
		/*particles[1].s[0].p = Vec3(0, 1, 0);
		particles[2].s[0].p = Vec3(0, 1.5, 0);
		particles[3].s[0].p = Vec3(1, 1.5, 0);
		particles[4].s[0].p = Vec3(1.5, 1.5, 0);*/
	}

	void constraint(float &p, float &v, float min, float max){
		if (p < min){
			p = min;
			v *= -0.9;
			return;
		}
		if (p > max){
			p = max;
			v *= -0.9;
			return;
		}
	}

	/*void resolveCollision(Particle &a, Particle &b){

		Vec3 pA = a.s[0].p;
		Vec3 pB = b.s[0].p;
		Vec3 vA = a.s[0].v;
		Vec3 vB = b.s[0].v;

		Vec3 un = Normalize(pB - pA);
		Vec3 ut = Normalize(pA - pB);

		Vec3 v1n = Dot(un, vA);
		Vec3 v1t = Dot(un, vA);

	}*/
	

	/*void resolveCollision(Particle &a, Particle &b)
	{
		Vec3 delta = (a.s[1].p - b.s[1].p);
		float d = Length(delta);

		// minimum translation distance to push balls apart after intersecting
		Vec3 mtd = delta * (radius + radius - d) / d;


		// inverse mass quantities
		float im1 = 1.0f / a.m;
		float im2 = 1.0f / b.m;

		// push-pull them apart based off their mass
		a.s[0].p += mtd * (im1 / (im1 + im2));
		b.s[0].p -= mtd * (im2 / (im1 + im2));

		// impact speed
		Vec3 v = a.s[1].v - b.s[1].v;
		float vn = Dot(v, (Normalize(mtd)));

		// sphere intersecting but moving away from each other already
		if (vn > 0.0f) return;

		// collision impulse
		float i = (-(1.0f + 0.0f) * vn) / (im1 + im2);
		Vec3 impulse = mtd * i;

		// change in momentum
		a.s[0].v += impulse * im1;
		b.s[0].v -= impulse * im2;

	}*/

	void resolveCollision(Particle &a, Particle &b){

		Vec3 &pA = a.s[0].p;
		Vec3 &pB = b.s[0].p;
		Vec3 &vA = a.s[0].v;
		Vec3 &vB = b.s[0].v;

		Vec3 n = Normalize(pA - pB);
		float vRel = Dot(vA - vB, n);

		vA -= vRel * n;
		vB += vRel * n;

		return;

		Vec3 collision = a.s[1].p - b.s[1].p;
		float distance = Length(collision);
		if (distance == 0.0) {              // hack to avoid div by zero
			collision = Vec3(1.0, 0.0, 0.0);
			distance = 1.0;
		}
		if (distance > radius*2.0f)
			return;

		// Get the components of the velocity vectors which are parallel to the collision.
		// The perpendicular component remains the same for both fish
		collision = collision / distance;
		float aci = Dot(a.s[1].v, collision);
		float bci = Dot(b.s[1].v, collision);

		// Solve for the new velocities using the 1-dimensional elastic collision equations.
		// Turns out it's really simple when the masses are the same.
		float acf = bci;
		float bcf = aci;

		// Replace the collision velocity components with the new ones
		a.s[0].v += (acf - aci) * collision;
		b.s[0].v += (bcf - bci) * collision;
	}


	void draw(){
		glLineWidth(2.5);
		glColor3f(1.0, 0.0, 0.0);
		glBegin(GL_LINES);
		for (int i = 0; i < springs.size(); i++){
			Vec3 a = particles[springs[i].a].s[0].p;
			Vec3 b = particles[springs[i].b].s[0].p;
			glVertex3fv(&a.x);
			glVertex3fv(&b.x);
		}
		glEnd();

		glColor3f(44 / 255.0, 110 / 255.0, 170 / 255.0);
		for (auto &p : particles){
			glPushMatrix();
			glTranslatef(p.s[0].p.x, p.s[0].p.y, p.s[0].p.z);
			glutSolidSphere(radius, 40, 40);
			glPopMatrix();

			glBegin(GL_LINES);
			glVertex3f(p.s[0].p.x, p.s[0].p.y, p.s[0].p.z);
			Vec3 v = p.s[0].v * 1.0f + p.s[0].p;
			glVertex3fv(&v.x);
			glEnd();
		}
	}

};