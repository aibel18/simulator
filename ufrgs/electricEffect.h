class ElectricEffect {
public:

	struct Segment{
		Vec3 pos, dir;
		int prev;
		float power;
		Segment(Vec3 p, Vec3 d, int prev, float power){
			pos = p;
			dir = d;
			this->prev = prev;
			this->power = power;
		}
		Segment(){}
	};

	struct Ray{
		vector<Segment> segments;
		Vec3 a, b;

		void recursiveAdd(int prev, float power, Vec3 dest){
			if (power < 0.1f) return;

			if (power >= 1.0f) power = 1.0f;
			else{
				power = power * Randf(0.95f, 0.7f);
				dest = dest += RandVec3()*0.2f;
			}

			Vec3 dir = Normalize(dest - segments[prev].pos) * Randf(0.01f, 0.1f) + RandVec3()*0.04f + segments[prev].dir * 0.1f;
			Vec3 p = segments[prev].pos + dir;

			segments.push_back(Segment(p, dir, prev, power));
			int i = segments.size() - 1;

			if (LengthSq(b - p) > 0.01f){
				recursiveAdd(i, power, dest);
				if (rand() % 5 == 0) recursiveAdd(i, power * Randf(0.9f, 0.8f), dest);
			}

		}

		Ray(Vec3 a, Vec3 b){

			this->a = a;
			this->b = b;

			segments.push_back(Segment(a, Vec3(0.0f), -1, 1.0f));

		}


	};

	static void compute(){
		for (auto &i : rays){
			i.recursiveAdd(0, 1.0f, i.b);
		}
	}

	static vector<Ray> rays;


	void create(Vec3 a, Vec3 b){
		rays.push_back(Ray(a, b));
	}

	static void draw(){
		Debug::Time timeEletric("Eletric Effect");
		compute();
		glEnable(GL_BLEND);
		glBlendFunc(GL_SRC_ALPHA, GL_ONE);

		for (auto &i : rays){
			for (auto j = 1; j < i.segments.size(); j++){
				glLineWidth(i.segments[j].power * 2.0f);
				glColor4f(1.0f, 1.0f, 1.0f, i.segments[j].power*0.5f);
				glBegin(GL_LINES);
				glVertex3fv(&i.segments[j].pos.x);
				glVertex3fv(&i.segments[i.segments[j].prev].pos.x);
				glEnd();
			}
		}
		glDisable(GL_BLEND);
		rays.clear();
		timeEletric.end();
	}
};

vector<ElectricEffect::Ray> ElectricEffect::rays;
