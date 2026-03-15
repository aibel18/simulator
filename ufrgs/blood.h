class Blood
{
public:

	static void initialize(int n){
		size = 0;
		start = g_positions.size();
		g_numSolidParticles = g_positions.size();
		phase = flexMakePhase(2, eFlexPhaseSelfCollide | eFlexPhaseFluid);


		for (int i = 0; i < n; i++){
			Particle p;
			trash.push_back(i);
			particles.push_back(p);

			g_positions.push_back(Vec4(0.0f, 0.0f, 0.0f, 1.0f));
			g_velocities.push_back(Vec3(0.0f));
			g_phases.push_back(phase);
		}

	}
	
	/*static void setGrid(Vec3 lower, int dimx, int dimy, int dimz, float radius, float jitter = 0.0f){
		for (int x = 0; x < dimx; ++x)
		{
			for (int y = 0; y < dimy; ++y)
			{
				for (int z = 0; z < dimz; ++z)
				{
					Vec3 position = lower + Vec3(float(x), float(y), float(z))*radius + RandomUnitVector()*jitter;
					particles.push_back(position);
				}
			}
		}
	}*/

	static void insert(Vec3 p, float jitter = 0.0f){
		if (!trash.size()) return;
		int i = trash[trash.size() - 1];
		trash.pop_back();

		p += RandomUnitVector()*jitter;
		particles[i].active = true;
		particles[i].life = 1.0f;
		particles[i].position = p;
		particles[i].velocity = Vec3(0.0f);
	}

	/*static void remove(int i){
		g_positions[start + i] = Vec4(4, 0.1, 3, 1.0f);
		g_velocities[start + i] = Vec3(0.0f);
	}*/

	static void update(){

		for (auto &i : indices){
			particles[i].position = (Vec3)g_positions[particles[i].index];
			particles[i].velocity = g_velocities[particles[i].index];
		}

		size = 0;
		indices.clear();
		int i = 0;
		for (auto &p : particles){
			if (p.life > 0){
				p.life -= 0.0005f;
				p.index = start + size;
				g_positions[start + size] = Vec4(p.position, 1.0f);
				g_velocities[start + size] = p.velocity;
				indices.push_back(i);
				size++;
			}
			else{
				if (p.active){
					trash.push_back(i);
					p.active = false;
				}
			}
			i++;
		}
	}

	static void setActives(){
		g_numSolidParticles = g_activeIndices.size();
		for (int i = 0; i < size; i++) g_activeIndices.push_back(start + i);
	}
	struct Particle{
		int index;
		float life = 0.0f;
		Vec3 position;
		Vec3 velocity;
		bool active = false;
	};
	static int start;
	static int size;
	static int phase;
	static vector < Particle > particles;
	static vector <int> trash;
	static vector <int> indices;
};
int Blood::start = -1;
int Blood::size = 0;
int Blood::phase;
vector < Blood::Particle > Blood::particles;
vector <int> Blood::trash;
vector <int> Blood::indices;