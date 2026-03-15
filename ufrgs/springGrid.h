vector<Vec3> positionInCluster;

#include <omp.h>

#define ALLOC_X 70
#define ALLOC_Y 50
#define ALLOC_Z 60

class SpringGrid
{
public:

	enum Material{
		artery1,
		artery2,
		artery3,
		artery4,
		artery5,
		empty,
		fat,
		bone,
		muscle,
		stomach,
		lung1,
		lung2,
		liver,
		heart,
		size
	};

	int index;
	int sizeX, sizeY, sizeZ;

	Material mat[ALLOC_X][ALLOC_Y][ALLOC_Z];
	
	DoubleBuffering<Mesh> mesh;
	Texture3D texture;
	Texture3D textureMaterial;

	ParticleEffect smoke;
	ElectricEffect rays;

	bool updateFlexSprings = true;
	bool updateFlexActives = true;


	struct Orientation{
		Vec3 x, y, z;
		
		Orientation(){
			x = Vec3(1, 0, 0);
			y = Vec3(0, 1, 0);
			z = Vec3(0, 0, 1);
		}
		Orientation(Vec3 vx, Vec3 vy, Vec3 vz) : x(vx), y(vy), z(vz) {}
		
		void normalize(){
			x = Normalize(x);
			y = Normalize(y);
			z = Normalize(z);
		}

		inline Orientation operator+(Orientation a) {
			return{ a.x + x, a.y + y, a.z + z };
		}
		inline Orientation operator*(float a) {
			return{ x*a, y*a, z*a };
		}
		inline Orientation & operator+=(Orientation a) {
			x += a.x;
			y += a.y;
			z += a.z;
			return *this;
		}
		//CUDA_CALLABLE inline XVector3<T>& operator +=(const XVector3<T>& v) { x += v.x; y += v.y; z += v.z; VEC3_VALIDATE(); return *this; }

	};
	struct Particle;
	static Particle particles[ALLOC_X][ALLOC_Y][ALLOC_Z];
	vector<Particle*> actives;

	struct Particle{

		Particle *neighbors[6];
		int index;
		bool active = false;
		bool draw;
		float heat;
		float newHeat;
		vector<int> springs;
		int x, y, z;
		Orientation orientation;
		int vertices[6];
		float burnt = 0.0f;
		float coagulation = 0.0f;
		Vec3 textureCoord;
		int cluster = -1;
		float resistance;
		float heatConduction;
		Material material;
		SpringGrid *sg;

		Particle(){}
		Particle(Vec3 p, int phase, int x, int y, int z, Material material){
			index = g_positions.size();
			g_positions.push_back(Vec4(p, 1.0f));
			g_velocities.push_back(Vec3(0.0f));
			g_phases.push_back(phase);
			active = true;
			heat = 0.0f;
			this->x = x;
			this->y = y;
			this->z = z;
			orientation = orientation + orientation;
			for (int i = 0; i < 6; i++) vertices[i] = -1;
			this->material = material;
			
			switch (material)
			{
			case Material::artery1:
			case Material::artery2:
			case Material::artery3:
			case Material::artery4:
			case Material::artery5:
				resistance = 60.0f;
				heatConduction = 1.0f;
				break;
			case Material::bone:
				resistance = 100.0f;
				heatConduction = 0.2f;
				break;
			case Material::fat:
				resistance = 40.0f;
				heatConduction = 1.0f;
				break;
			case Material::empty:
			case Material::muscle:
			case Material::lung1:
			case Material::lung2:
			case Material::heart:
			case Material::stomach:
			case Material::liver:
				resistance = 80.0f;
				heatConduction = 0.9f;
				break;
			}
		}

		Vec3 getPosition(){
			return (Vec3)atomicPositions[index];
		}

	};

	template <Material m>
	struct MaterialList{
		vector < Particle* > particles;
		void initialize(SpringGrid *sg){
			for (auto &i : sg->actives){
				if (i->material == m) particles.push_back(i);
			}
		}
		void update(){
			int j = 0;
			for (int i = 0; i < particles.size(); i++){
				if (particles[i]->active) particles[j++] = particles[i];
			}
			particles.resize(j);
		}
	};

	void remove(Particle *p){
		updateFlexSprings = true;
		updateFlexActives = true;
		for (int i = 0; i < 2; i++){
			for (int j = 0; j < 2; j++){
				for (int k = 0; k < 2; k++){
					cubesChanged[0].push_back(p->x - i);
					cubesChanged[1].push_back(p->y - j);
					cubesChanged[2].push_back(p->z - k);
				}
			}
		}
		for (int i : p->springs) g_springStiffness[i] = 0.0f;
		p->active = false;
	}

	


	Vec3 getTextureCoord(int x, int y, int z){
		/*return Vec3(
			((x-1) / (float)sizeX)*Options::Texture3DScale + Options::Texture3DX,
			((z-1) / (float)sizeZ)*Options::Texture3DScale + Options::Texture3DZ,
			((y-1) / (float)sizeY)*Options::Texture3DScale + Options::Texture3DY
		);*/
		return Vec3(
			((x - 1) / (float)sizeX)*Options::Texture3DScale + Options::Texture3DX,
			((y - 1) / (float)sizeY)*Options::Texture3DScale + Options::Texture3DY,
			((z - 1) / (float)sizeZ)*Options::Texture3DScale + Options::Texture3DZ
			);
	}

	Material getMaterial(int x, int y, int z){

		Vec3 materialColour[Material::size];
		materialColour[Material::bone] = Vec3(0, 0, 0) / 254.0f;
		materialColour[Material::artery1] = Vec3(0, 0, 254) / 254.0f;
		materialColour[Material::artery2] = Vec3(0, 0, 152) / 254.0f;
		materialColour[Material::artery3] = Vec3(0, 153, 203) / 254.0f;
		materialColour[Material::artery4] = Vec3(0, 0, 102) / 254.0f;
		materialColour[Material::artery5] = Vec3(0, 52, 102) / 254.0f;

		materialColour[Material::fat] = Vec3(254, 254, 254) / 254.0f;
		materialColour[Material::muscle] = Vec3(254, 0, 0) / 254.0f;
		

		materialColour[Material::liver] = Vec3(0, 255, 0) / 254.0f;
		materialColour[Material::heart] = Vec3(152, 102, 153) / 254.0f;
		materialColour[Material::stomach] = Vec3(51, 102, 103) / 254.0f;
		materialColour[Material::lung1] = Vec3(255, 255, 0) / 254.0f;
		materialColour[Material::lung2] = Vec3(154, 154, 0) / 254.0f;

		materialColour[Material::empty] = Vec3(255, 127, 39) / 254.0f;
		

		Vec3 coord = getTextureCoord(x, y, z);

		Colour c(textureMaterial.SampleClamp(coord.x, coord.y, coord.z), true);
		Vec3 color(c.r, c.g, c.b);
		int material;
		float min = FLT_MAX;
		for (int m = 0; m < Material::size; m++){
			float l = LengthSq(materialColour[m] - color);
			if (l < min){
				material = m;
				min = l;
			}
		}
		return (Material)material;
	}

	bool inline check(int x, int y, int z){
		return particles[x][y][z].active;
	}

#define getNeighbor0(x,y,z) particles[x-1][y][z]
#define getNeighbor1(x,y,z) particles[x+1][y][z]
#define getNeighbor2(x,y,z) particles[x][y-1][z]
#define getNeighbor3(x,y,z) particles[x][y+1][z]
#define getNeighbor4(x,y,z) particles[x][y][z-1]
#define getNeighbor5(x,y,z) particles[x][y][z+1]
	
	void addSpringCube(int x, int y, int z){

		static const int springCube[8][2] = {
			{ 0, 4 }, { 0, 1 }, { 0, 2 }, { 0, 6 }, { 0, 7 }, { 1, 2 }, { 0, 5 }, { 4, 3 }
		};

		Particle *p[8] = {
			&particles[x][y][z],
			&particles[x][y][z + 1],
			&particles[x][y + 1][z],
			&particles[x][y + 1][z + 1],
			&particles[x + 1][y][z],
			&particles[x + 1][y][z + 1],
			&particles[x + 1][y + 1][z],
			&particles[x + 1][y + 1][z + 1]
		};

		for (int i = 0; i < 3; i++){

			Particle *a = p[springCube[i][0]];
			Particle *b = p[springCube[i][1]];

			if (!a->active || !b->active) continue;

			int s = g_springStiffness.size();
			CreateSpring(a->index, b->index, 1.3f);

			a->springs.push_back(s);
			b->springs.push_back(s);
		}
	}

	Material checkArtery(int x, int y, int z, Material m){
		if (m == artery1 || m == artery2 || m == artery3 || m == artery4 || m == artery5){

			for (int i = -1; i < 2; i++){
				for (int j = -1; j < 2; j++){
					for (int k = -1; k < 2; k++){
						if (mat[x + i][y + j][z + k] != m) return m;
					}
				}
			}
			return Material::empty;
		}
		return m;
	}

	Material checkLimits(int x, int y, int z, Material m){
		if (x == 1 || x == sizeX) return Material::bone;
		//if (y == 1 || y == sizeY) return Material::bone;
		if (z == 1 || z == sizeZ) return Material::bone;
		return m;
	}

	Material checkDivision(int x, int y, int z, Material m){
		if (m <= Material::empty) return m;
		int b[Material::size] = { false };
		if (x > 0) b[mat[x - 1][y][z]] = true;
		if (x < sizeX - 1) b[mat[x + 1][y][z]] = true;
		if (y > 0) b[mat[x][y - 1][z]] = true;
		if (y < sizeY - 1) b[mat[x][y + 1][z]] = true;
		if (z > 0) b[mat[x][y][z - 1]] = true;
		if (z < sizeZ - 1) b[mat[x][y][z + 1]] = true;

		for (int i = m + 1; i < Material::size; i++){
			if (b[i]) m = Material::empty;
		}
		return m;
	}

	SpringGrid(){};
	SpringGrid(int _x, int _y, int _z, Vec3 p){

		smoke = ParticleEffect("../../data/textures/smoke/smoke.tga");

		texture = Texture3D("../../data/textures/human3", 1000, 1464);
		textureMaterial = Texture3D("../../data/textures/human3/material", 1, 464, "%s/i%04d.tga");
		//texture = Texture3D("../../data/textures/human", 900, 1000);
		//textureMaterial = Texture3D("../../data/textures/human/material", 1, 101, "%s/i%04d.tga");
		//texture = Texture3D("../../data/textures/human2", 1164, 1464);
		//textureMaterial = Texture3D("../../data/textures/human2/material", 1, 301, "%s/i%04d.tga");

		Options::Texture3DScale.set(1.0f);
		Options::Texture3DX.set(0.0f);
		Options::Texture3DY.set(0.0f);
		Options::Texture3DZ.set(0.0f);

		Options::MeshSmooth.set(1.0f);
		Options::MeshExpand.set(0.003f);
		Options::ExtraPower.set(0.05f);
		Options::Coagulation.set(0.05f);

		/*Options::Texture3DScale.set(0.663f);
		Options::Texture3DX.set(0.0f);
		Options::Texture3DY.set(0.0f);
		Options::Texture3DZ.set(0.341f);*/

		sizeX = _x;
		sizeY = _y;
		sizeZ = _z;

		index = g_positions.size();
		int phase = flexMakePhase(0, eFlexPhaseSelfCollide);

		//tetrahedronsByParticle.resize(nParticles);
		for (int y = 0; y <= sizeY; y++){
			for (int z = 0; z <= sizeZ; z++){
				for (int x = 0; x <= sizeX; x++){
					cubesChanged[0].push_back(x);
					cubesChanged[1].push_back(y);
					cubesChanged[2].push_back(z);
				}
			}
		}

		for (int y = 0; y <= sizeY + 1; y++){
			for (int z = 0; z <= sizeZ + 1; z++){
				for (int x = 0; x <= sizeX + 1; x++){
					mat[x][y][z] = Material::empty;
				}
			}
		}

		for (int y = 1; y <= sizeY; y++){
			for (int z = 1; z <= sizeZ; z++){
				for (int x = 1; x <= sizeX; x++){
					mat[x][y][z] = getMaterial(x, y, z);
					ASSERT(!particles[x][y][z].active);
				}
			}
		}

		for (int y = 1; y <= sizeY; y++){
			for (int z = 1; z <= sizeZ; z++){
				for (int x = 1; x <= sizeX; x++){

					Vec3 position = Vec3((float)x, (float)y, (float)z)*0.05f + p;

					Material material = mat[x][y][z];

					
					//material = checkArtery(x, y, z, material);
					material = checkDivision(x, y, z, material);
					if (material == Material::bone && y > sizeY - 8) material = empty;
					if (0 && material == Material::empty){
						//Blood::addParticle(position + Vec3(0, 0, 0), 0.01f);
						//Blood::addParticle(position + Vec3(0, 0, 0), 0.01f);
						//Blood::addParticle(position + Vec3(0, 0, 0), 0.01f);
						continue;
					}
					material = checkLimits(x, y, z, material);
					particles[x][y][z] = Particle(position, phase, x, y, z, material);
					particles[x][y][z].textureCoord = getTextureCoord(x, y, z);
					actives.push_back(&particles[x][y][z]);
				}
			}
		}
		for (int y = 1; y <= sizeY; y++){
			for (int z = 1; z <= sizeZ; z++){
				for (int x = 1; x <= sizeX; x++){
					particles[x][y][z].neighbors[0] = &getNeighbor0(x, y, z);
					particles[x][y][z].neighbors[1] = &getNeighbor1(x, y, z);
					particles[x][y][z].neighbors[2] = &getNeighbor2(x, y, z);
					particles[x][y][z].neighbors[3] = &getNeighbor3(x, y, z);
					particles[x][y][z].neighbors[4] = &getNeighbor4(x, y, z);
					particles[x][y][z].neighbors[5] = &getNeighbor5(x, y, z);
				}
			}
		}

		positionInCluster.resize(g_positions.size());


		for (int y = 1; y <= sizeY; y++){
			for (int z = 1; z <= sizeZ; z++){
				for (int x = 1; x <= sizeX; x++){
					addSpringCube(x, y, z);
				}
			}
		}
	}

	void createRigids(){
		g_rigidCoefficients.clear();
		g_rigidOffsets.clear();
		g_rigidIndices.clear();
		g_rigidOffsets.push_back(0);
		vector<Particle*> search;
		int clusterId = -1;

		for (auto &p : actives){
			if (p->material == Material::bone && p->cluster == -1){

				search.clear();
				search.push_back(p);
				p->cluster = ++clusterId;

				g_rigidCoefficients.push_back(0.5f);
				g_rigidIndices.push_back(p->index);

				while (search.size()){
					Particle *i = search[search.size() - 1];
					search.pop_back();
					for (int j = 0; j < 6; j++){
						Particle *n = i->neighbors[j];
						if (n && n->material == Material::bone && n->cluster == -1){
							search.push_back(n);
							n->cluster = clusterId;
							g_rigidIndices.push_back(n->index);

						}
					}
				}
				g_rigidOffsets.push_back(g_rigidIndices.size());
			}
		}
	}

	void updateActives(){
		Debug::Time time("Update Actives");
		int j = 0;
		for (int i = 0; i < actives.size(); i++){
			if (actives[i]->active) actives[j++] = actives[i];
		}
		actives.resize(j);
		time.end();
	}
	vector<Particle*> nearParticles;
	void updateHapticParticles(MedicalEquipment &equipment){
		Debug::Time time("Haptic particles");
		auto &p = Phantom::particles.write();
		p.clear();
		nearParticles.clear();
	omp_set_num_threads(20);
#pragma omp parallel for
		for (int i = 0; i < actives.size(); i++){
			Vec3 pos = atomicPositions[actives[i]->index];
			if (equipment.checkDist((Vec3)pos, 1.0f)){
#pragma omp critical
				{
					p.push_back((Vec3)pos);
					nearParticles.push_back(actives[i]);
				}
			}
		}
		Phantom::particles.swap();
		time.end();
	}

	void updatePositionInCluster(){
		Debug::Time time("Cluster position");
		for (int i = 0; i < g_rigidTranslations.size(); i++){
			for (int j = g_rigidOffsets[i]; j < g_rigidOffsets[i + 1]; j++){
				int p = g_rigidIndices[j];
				positionInCluster[p] = g_rigidRotations[i] * g_rigidLocalPositions[j] + g_rigidTranslations[i];
			}
		}
		time.end();
	}

	void updateHeat(MedicalEquipment &equipment){
		Debug::Time timeHeat("Heat propagation");
		bool ctrlDown = GetKeyState(VK_LCONTROL) & 0x8000;

		if (ctrlDown) for(auto &i : Blood::indices){
			Vec3 c;
			Blood::Particle &p = Blood::particles[i];
			if (equipment.checkElectrodesCollision(p.position, c, g_params.mFluidRestDistance*2.0f)){
				p.life -= 0.2f;
				if (p.life < 0.0f){
					smoke.addParticle(
						p.position,
						Vec3(Randf(-0.5, 0.5), Randf(0.5, 1.5), Randf(-0.5, 0.5))*2.0f,
						Vec3(0.0f, -0.0f, 0.0f),
						0.05f, Randf(0.5f, 1.0f),
						Randf()*M_PI, Randf(-2.0f, 2.0f),
						0.1f, 1.0f, -2.0f, 0.9f
						);
				}
			}
		}


		float min = FLT_MAX;
		float min2 = FLT_MAX;
		Vec3 minA;
		Vec3 minB;
		Vec3 min2A;
		Vec3 min2B;

		for (auto &i : nearParticles){
			if (ctrlDown){
				Vec3 collision;
				if (equipment.checkElectrodesCollision(i->getPosition(), collision)){
					i->heat = i->heat * 0.9f + 0.1f * equipment.power;
					for (int j = 0; j < 1; j++) smoke.addParticle(
						i->getPosition() + Vec3(Randf(-0.2, 0.2), Randf(-0.2, 0.2), Randf(-0.2, 0.2)),
						Vec3(Randf(-0.5, 0.5), Randf(0.5, 1.5), Randf(-0.5, 0.5))*2.0f - Normalize(i->getPosition() - collision)*2.0f,
						Vec3(0.0f, -0.0f, 0.0f),
						0.05f, Randf(0.5f, 1.0f),
						Randf()*M_PI, Randf(-2.0f, 2.0f),
						0.05f, 1.0f, -4.0f, 0.9f
						);
					float l = LengthSq(collision - i->getPosition());
					if (l < min){
						min2 = min;
						min2A = minA;
						min2B = minB;
						min = l;
						minA = collision;
						minB = i->getPosition();
					}
				}
			}
			i->textureCoord = getTextureCoord(i->x, i->y, i->z);
		}

		if (min < FLT_MAX) rays.create(minA, minB);
		if (min2 < FLT_MAX) rays.create(min2A, min2B);


		updateActives();

		omp_set_num_threads(20);
#pragma omp parallel for
		for (int j = 0; j < actives.size(); j++){
			Particle *i = actives[j];

			if (i->heat > 15.0f){
				i->burnt += (0.04f*(i->heat - 15.0f) + 0.05f) * Options::Fulguration;
				if (i->burnt > 1) i->burnt = 1;
			}
			if (Options::Coagulation > 0.0f && i->heat > i->coagulation * 10.0f / Options::Coagulation){
				i->coagulation = i->heat / 10.0f * Options::Coagulation;
				if (i->coagulation > 1) i->coagulation = 1;
			}
			if (i->heat > i->resistance){
				for (int j = 0; j < 6; j++) i->neighbors[j]->burnt += Options::Fulguration*2.0f;
				remove(i);
			}

		
			float h = i->heat;
			float c = i->heatConduction;
			float n = 0.0f;
			for (int k = 0; k < 6; k++){
				if (i->neighbors[k]->active) n += (i->neighbors[k]->heat - h) * (i->neighbors[k]->heatConduction + c) / 2.0f;
			}
			
			i->newHeat = h * 0.98f + n * 0.16f;
		}


		for (auto &i : actives) i->heat = i->newHeat;
		timeHeat.end();

	}

	void updateOrientation(){
		Debug::Time timeOrientation("Update orientation");
omp_set_num_threads(20);
#pragma omp parallel for
		for (int j = 0; j < actives.size(); j++){
			Particle *i = actives[j];

			Particle *n;
			float fA = 1.0f;
			float fB = 0.1f;
			n = i->neighbors[0];
			Orientation orie = i->orientation;
			if (n->active){
				orie.x -= Normalize(n->getPosition() - i->getPosition()) * fA;
				orie += n->orientation * fB;
			}
			n = i->neighbors[1];
			if (n->active){
				orie.x += Normalize(n->getPosition() - i->getPosition()) * fA;
				orie += n->orientation * fB;
			}
			n = i->neighbors[2];
			if (n->active){
				orie.y -= Normalize(n->getPosition() - i->getPosition()) * fA;
				orie += n->orientation * fB;
			}
			n = i->neighbors[3];
			if (n->active){
				orie.y += Normalize(n->getPosition() - i->getPosition()) * fA;
				orie += n->orientation * fB;
			}
			n = i->neighbors[4];
			if (n->active){
				orie.z -= Normalize(n->getPosition() - i->getPosition()) * fA;
				orie += n->orientation * fB;
			}
			n = i->neighbors[5];
			if (n->active){
				orie.z += Normalize(n->getPosition() - i->getPosition()) * fA;
				orie += n->orientation * fB;
			}
			orie.normalize();
			i->orientation = orie;

		} 
		timeOrientation.end();

		
	}

	void updateExternal(){
		if (Options::DrawHeat || Options::DrawMaxTemp || Options::DrawDensity || Options::DrawCluster){
			Debug::Time timeExternal("Update external");
			for (auto &i : actives){
				int x = i->x;
				int y = i->y;
				int z = i->z;
				i->draw = (
					!check(x - 1, y - 1, z - 1) ||
					!check(x - 1, y - 1, z) ||
					!check(x - 1, y - 1, z + 1) ||
					!check(x - 1, y, z - 1) ||
					!check(x - 1, y, z) ||
					!check(x - 1, y, z + 1) ||
					!check(x - 1, y + 1, z - 1) ||
					!check(x - 1, y + 1, z) ||
					!check(x - 1, y + 1, z + 1) ||
					!check(x, y - 1, z - 1) ||
					!check(x, y - 1, z) ||
					!check(x, y - 1, z + 1) ||
					!check(x, y, z - 1) ||
					//!check(x, y, z) ||
					!check(x, y, z + 1) ||
					!check(x, y + 1, z - 1) ||
					!check(x, y + 1, z) ||
					!check(x, y + 1, z + 1) ||
					!check(x + 1, y - 1, z - 1) ||
					!check(x + 1, y - 1, z) ||
					!check(x + 1, y - 1, z + 1) ||
					!check(x + 1, y, z - 1) ||
					!check(x + 1, y, z) ||
					!check(x + 1, y, z + 1) ||
					!check(x + 1, y + 1, z - 1) ||
					!check(x + 1, y + 1, z) ||
					!check(x + 1, y + 1, z + 1)
					);
			}
			timeExternal.end();
		}
	}


	struct Cube{
		bool p[8];
		vector<int> triangles;
	};
	static Cube cubes[ALLOC_X][ALLOC_Y][ALLOC_Z];
	vector <int> cubesChanged[3];
	
	struct Vertice{
		Particle *p;
		int dir, index, count = -1;
		Vec3 getPosition(){
			Vec3 v;
			switch (dir){
			case 0: v = -p->orientation.x; break;
			case 1: v = p->orientation.x; break;
			case 2: v = -p->orientation.y; break;
			case 3: v = p->orientation.y; break;
			case 4: v = -p->orientation.z; break;
			case 5: v = p->orientation.z; break;
			}
			v = v * Options::MCFactor;
			if (p->cluster < 0) return v + p->getPosition();
			return v + positionInCluster[p->index];
		}
	};
	vector<Vertice> vertices;
	int getVertice(Particle *p, int dir){
		if (p->vertices[dir] < 0){
			Vertice v;
			v.dir = dir;
			v.p = p;
			vertices.push_back(v);
			p->vertices[dir] = vertices.size() - 1;
		}
		return p->vertices[dir];
	}

	int getVertice(int x, int y, int z, int edge, bool flags[]){

		int a = MarchingCubes::vertices[edge][0];
		int b = MarchingCubes::vertices[edge][1];

		ASSERT_(!(flags[a] && flags[b]), "Os dois lados existem");
		ASSERT_(flags[a] || flags[b], "Nao existe nenhum lado");

		int c = a;
		if (!flags[c]) c = b;

		Particle *p;
		switch (c){
		case 0: p = &particles[x][y][z]; break;
		case 1: p = &particles[x + 1][y][z]; break;
		case 2: p = &particles[x + 1][y][z + 1]; break;
		case 3: p = &particles[x][y][z + 1]; break;
		case 4: p = &particles[x][y + 1][z]; break;
		case 5: p = &particles[x + 1][y + 1][z]; break;
		case 6: p = &particles[x + 1][y + 1][z + 1]; break;
		case 7: p = &particles[x][y + 1][z + 1]; break;
		}

		int t;
		switch (edge){
		case 0: t = 1; break;
		case 1: t = 5; break;
		case 2: t = 1; break;
		case 3: t = 5; break;
		case 4: t = 1; break;
		case 5: t = 5; break;
		case 6: t = 1; break;
		case 7: t = 5; break;
		default: t = 3; break;
		}
		if (!flags[a]) t--;
		return getVertice(p, t);

	}
	void computeCubes(){

		if (updateFlexActives){
			cubesChanged[0].clear();
			cubesChanged[1].clear();
			cubesChanged[2].clear();
			for (int y = 0; y <= sizeY; y++){
				for (int z = 0; z <= sizeZ; z++){
					for (int x = 0; x <= sizeX; x++){
						cubesChanged[0].push_back(x);
						cubesChanged[1].push_back(y);
						cubesChanged[2].push_back(z);
					}
				}
			}
		}

		for (int i=0; i < cubesChanged[0].size(); i++){

			int x = cubesChanged[0][i];
			int y = cubesChanged[1][i];
			int z = cubesChanged[2][i];

			Cube *c = &cubes[x][y][z];

			bool *p = c->p;
			p[0] = check(x, y, z);
			p[1] = check(x + 1, y, z);
			p[2] = check(x + 1, y, z + 1);
			p[3] = check(x, y, z + 1);
			p[4] = check(x, y + 1, z);
			p[5] = check(x + 1, y + 1, z);
			p[6] = check(x + 1, y + 1, z + 1);
			p[7] = check(x, y + 1, z + 1);

			c->triangles.clear();
			int const *t = MarchingCubes::getTriangles(p);
			for (int i = 0; t[i] != -1; i += 3) {
				c->triangles.push_back(getVertice(x, y, z, t[i + 0], p));
				c->triangles.push_back(getVertice(x, y, z, t[i + 1], p));
				c->triangles.push_back(getVertice(x, y, z, t[i + 2], p));
			}
		}
		cubesChanged[0].clear();
		cubesChanged[1].clear();
		cubesChanged[2].clear();
	}

	void computeMesh(){

		Debug::Time timeCubes("Marching Cubes");

		computeCubes();
		timeCubes.end();

		Debug::Time timeMesh("Generate Mesh");
		static int frame = 0;
		frame++;

		Mesh &m = mesh.write();
		m.m_positions.clear();
		m.m_indices.clear();
		m.m_tex3Dcoords.clear();
		m.m_colours.clear();

		for (int y = 0; y <= sizeY; y++) for (int z = 0; z <= sizeZ; z++) for (int x = 0; x <= sizeX; x++){

			for (auto &i : cubes[x][y][z].triangles){
				if (vertices[i].count != frame){
					vertices[i].count = frame;
					vertices[i].index = m.m_positions.size();
					m.m_positions.push_back((Point3)vertices[i].getPosition());
					m.m_tex3Dcoords.push_back(vertices[i].p->textureCoord);

					float h = vertices[i].p->heat * 0.5f;
					float c = vertices[i].p->coagulation;
					float b = vertices[i].p->burnt;
					if (c > 0.8f) c = 0.8f;
					if (vertices[i].p->material == Material::bone) c = b = 0;
					m.m_colours.push_back(Colour(-h*0.005f, -h*0.01f, -h*0.01f, 1) + Colour(0.2*c, 0.3*c, 0.2*c, b*b*b*-0.7f));
				}
				m.m_indices.push_back(vertices[i].index);
			}

		}

		if (Options::MeshSmooth > 0.00001f) meshSmooth(&m, Options::MeshSmooth);
		if (Options::MeshSmooth > 0.00001f) meshSmooth(&m, Options::MeshSmooth);
		CalculateNormals(&m);
		if (Options::MeshExpand > 0.00001f) meshExpand(&m, Options::MeshExpand);
		mesh.swap();
		timeMesh.end();

	}


	void update(MedicalEquipment &equipment){
		 
		updateHapticParticles(equipment);

		smoke.compute();

		updatePositionInCluster();

		updateHeat(equipment);

		updateExternal();

		updateOrientation();

		computeMesh();

	}

	

	void draw(int pass){
		static Mesh *sphere = CreateSphere(20, 20, g_params.mSolidRestDistance * 0.5f * g_pointScale);
		static BufferMesh buffer = BufferMesh(sphere);

		if (Options::DrawMesh){
			
			EnableCustomSpecular(90, 0.983, 1.0f);
			Draw3DTextureMesh(&mesh.read(), Vec3(0.5f, 0.0f, 0.0f), texture.getId());
			DisableCustomSpecular();
		}

		if (Options::DrawHeat || Options::DrawMaxTemp || Options::DrawDensity || Options::DrawCluster){
			buffer.enable();
			for (auto &i : actives){
				if (!i->draw) continue;
				if (Options::DrawHeat) buffer.draw(Gradient5(i->heat*0.14f, true), TranslationMatrix((Point3)i->getPosition()));
				if (Options::DrawCluster) buffer.draw(Gradient5(i->cluster*0.3f, true), TranslationMatrix((Point3)i->getPosition()));
				if (Options::DrawMaxTemp) buffer.draw(Gradient5(i->coagulation, true), TranslationMatrix((Point3)i->getPosition()));
				if (Options::DrawDensity) buffer.draw(Gradient5(i->material / 10.0f, true), TranslationMatrix((Point3)i->getPosition()));
			}
			buffer.disable();
		}
		if (pass == 0){
			smoke.draw();

			if (Options::DrawOrientation) for (int j = 0; j < actives.size(); j++){
				Particle *i = actives[j];
				Debug::addLine(i->getPosition(), i->getPosition() + i->orientation.x*0.04f, AXIS_X);
				Debug::addLine(i->getPosition(), i->getPosition() + i->orientation.y*0.04f, AXIS_Y);
				Debug::addLine(i->getPosition(), i->getPosition() + i->orientation.z*0.04f, AXIS_Z);
			}

		}

	}


};
SpringGrid::Particle SpringGrid::particles[ALLOC_X][ALLOC_Y][ALLOC_Z];
SpringGrid::Cube SpringGrid::cubes[ALLOC_X][ALLOC_Y][ALLOC_Z];