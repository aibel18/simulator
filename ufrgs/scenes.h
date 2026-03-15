#include <thread>
#include <mutex>
#include <atomic>


class Corte : public Scene
{
public:
	//TetrahedarlMesh mesh;
	//TetrahedarlClusterMesh clustersMesh;
	SpringGrid spring;
	CollisionBall ball = CollisionBall(Vec3(3.0f), 0.1f);
	MedicalEquipment equipment[5];
	int equipmentNum = 1;

	Corte(const char* name) :
		Scene(name) {}

	struct Thread{
		static thread t;
		static mutex dataMtx;
		static atomic<bool> updating;
		static void function(Corte *c){
			while (1){
				while (!updating);
				Debug::Time t("Update");
				c->spring.update(c->equipment[c->equipmentNum - 1]);
				t.end();
				updating = false;
			}
		}
		static void update(){
			updating = true;
		}
		static void wait(){
			while (updating);
		}
		static void start(Corte *c){
			updating = false;
			t = thread(function, c);
		}
	};

SpringGrid::MaterialList<SpringGrid::Material::heart> listHeart;
SpringGrid::MaterialList<SpringGrid::Material::lung1> listLung1;
SpringGrid::MaterialList<SpringGrid::Material::lung2> listLung2;
	virtual void Initialize(){

		Options::MeshSmooth.set(0.712f);
		Options::MeshExpand.set(0.0f);
		Options::MCFactor.set(0.026f);


		spring = SpringGrid(60, 45, 50, Vec3(0, 0.01, 0));
		listHeart.initialize(&spring);
		listLung1.initialize(&spring);
		listLung2.initialize(&spring);
		float f = 0.075775 / 0.05f;
		for (auto &p : g_positions) p *= Vec4(f, f, f, 1.0f);
		//spring.createRigids();

		Blood::initialize(10000);
		//spring = SpringGrid(60, 20, 50, Vec3(0, 1.8, 0));

		g_drawMesh = false;

		float radius = 0.12f;

		
		g_lightDistance *= 1.5f;
		

		g_params.mRadius = radius*1.0f*0.9;
		g_params.mDynamicFriction = 1.0;
		g_params.mDissipation = 0.0f;
		g_params.mNumIterations = 8;
		g_params.mViscosity = 0.0f;
		g_params.mDrag = 0.05f;
		g_params.mCollisionDistance = 0.07;
		g_params.mShapeCollisionMargin = 5.0f; //??
		g_params.mRelaxationFactor = 1.3f;
		g_params.mDamping = 1.0f;
		g_params.mSleepThreshold = 0.1f;
		g_params.mShockPropagation = 0.3f;
		g_numSubsteps = 3;


		g_windStrength = 0.0f;

		// draw options
		g_drawPoints = false;
		g_drawSprings = false;
		g_drawEllipsoids = true;
		g_drawDensity = false;
		g_drawDiffuse = false;
		

		/*g_params.mRadius = radius;
		g_params.mDynamicFriction = 0.0f;*/
		g_params.mFluid = true;
		/*g_params.mViscosity = 0.0f;
		g_params.mNumIterations = 3;*/
		g_params.mVorticityConfinement = 40.f;
		g_params.mAnisotropyScale = 70.0f;
		g_params.mFluidRestDistance = 0.06f;
		g_params.mCohesion = 0.005f;
		//g_params.mNumPlanes = 5;
		//g_params.mCohesion = 0.05f;

		//g_maxDiffuseParticles = 128 * 1024;
		//g_diffuseScale = 0.75f;

		//g_waveFloorTilt = -0.025f;
		g_params.mSolidRestDistance = g_params.mRadius;

		for(int i=0; i<5; i++) equipment[i].initialize();
		Thread::start(this);
	}

	virtual void PostInitialize(){
		((Vec4&)g_params.mPlanes[1]).w += 1.0f;
		((Vec4&)g_params.mPlanes[2]).w += 1.0f;
		((Vec4&)g_params.mPlanes[3]).w += 1.0f;
		((Vec4&)g_params.mPlanes[4]).w += 1.0f;
		

		for (auto &i : spring.actives){
			if (i->material == SpringGrid::Material::empty) spring.remove(i);

			if (i->material == SpringGrid::Material::bone){
				g_positions[i->index].w = 0.0f;
			}
		}
		spring.updateActives();

	}

	virtual void Update(){
		static int mode = 0;

		static bool keyUp = true;
		if (GetKeyState(VK_INSERT) & 0x8000){
			if (keyUp && equipmentNum != 5){
				equipment[equipmentNum].type = equipment[equipmentNum - 1].type;
				equipment[equipmentNum - 1].hapticFeedback = false;
				equipmentNum++;
			}
			keyUp = false;
		}
		else{
			keyUp = true;
		}

		equipment[equipmentNum - 1].hapticButton1 = Phantom::button1Press;
		equipment[equipmentNum - 1].hapticButton2 = Phantom::button2Press;
		equipment[equipmentNum - 1].hapticFeedback = true;
		equipment[equipmentNum - 1].hapticTranform = Phantom::transform;


		MedicalEquipment::clearShapes();
		for (int i = 0; i<equipmentNum; i++) equipment[i].update();
		MedicalEquipment::setShapes();

		if (GetKeyState(VK_F7) & 0x8000){
			Options::DrawDensity.set(mode == 0);
			Options::DrawHeat.set(mode == 1);
			Options::DrawOrientation.set(mode == 2);
			Options::DrawMesh.set(mode == 3 || mode == 4);
			g_drawEllipsoids = mode == 3 || mode == 4;
			g_drawPoints = mode == 0 || mode == 1 || mode == 5;
			mode = (mode + 1) % 6;
		}

		if (GetKeyState(VK_F6) & 0x8000){
			for (auto &i : spring.actives){
				if (i->material == SpringGrid::Material::empty) spring.remove(i);

				if (i->material == SpringGrid::Material::bone){
					g_positions[i->index].w = 0.0f;
				}
			}
			spring.updateActives();
		}

		Debug::Time timeAnimation("Animation");
		listHeart.update();
		static int countHeat = 0;
		if ((countHeat++) % 10 == 0){
			Vec3 avg(0.0f);
			int n = 0;
			for (auto &i : listHeart.particles){
				avg += (Vec3)g_positions[i->index];
				n++;
			}
			avg /= (float)n;

			for (auto &i : listHeart.particles){
				g_velocities[i->index] = Normalize((Vec3)g_positions[i->index] - avg)*2.0f;
			}
		}

		/*listLung.update();
		static int countStomach = 0;
		{
			countStomach++;
			Vec3 avg(0.0f);
			int n = 0;
			for (auto &i : listLung.particles){
				avg += (Vec3)g_positions[i->index];
				n++;
			}
			avg /= (float)n;

			for (auto &i : listLung.particles){
				float sign = (g_positions[i->index].z - avg.z) / abs(g_positions[i->index].z - avg.z);
				g_velocities[i->index].z += sign*sinf(countStomach*0.1f)*0.5f;
			}
		}*/

		timeAnimation.end();

		
		//for(int i=0;i <; i++) ball.compute(Phantom::position);
		static Vec3 BloodEmitter(0.0f, -1.0f, 0.0f);
		if (GetKeyState(VK_RSHIFT) & 0x8000){
			BloodEmitter = g_camPos;
		}
		if (BloodEmitter.y > 0.0f){
			Blood::insert(BloodEmitter, 0.01f);
			Blood::insert(BloodEmitter, 0.01f);
			spring.updateFlexActives = true;
		}
		Blood::update();

		static int lastCount = 0;
		static int lastTime = 0;
		int deltaTime = glutGet(GLUT_ELAPSED_TIME) - lastTime;
		lastTime = glutGet(GLUT_ELAPSED_TIME);
		Debug::Time t("Haptic Frequency");
		t.t = ((float)(Phantom::threadCount - lastCount)) / (float)deltaTime * 1000.0f;
		Debug::times.push_back(t);

		lastCount = Phantom::threadCount;
		//Thread::waitMtx.unlock();
		//Thread::waitMtx.unlock();

		//spring.update(equipment);
		atomicPositions = g_positions;

		if (Options::FixRigidsPosition){

			for (auto &i : spring.actives){
				if (i->cluster >= 0) g_positions[i->index].w = 0.0f;
			}
			g_rigidCoefficients.clear();
			g_rigidOffsets.clear();
			g_rigidIndices.clear();
			g_rigidLocalNormals.clear();
			g_rigidTranslations.clear();
			flexSetRigids(g_flex, &g_rigidOffsets[0], &g_rigidIndices[0], (float*)&g_rigidLocalPositions[0], g_rigidLocalNormals.size() ? (float*)&g_rigidLocalNormals[0] : NULL, &g_rigidCoefficients[0], (float*)&g_rigidRotations[0], (float*)&g_rigidTranslations[0], g_rigidTranslations.size(), eFlexMemoryHost);
		}

	}
	virtual void AnsyncUpdate(){

		Thread::update();
	}
	virtual void WaitUpdate(){
		Thread::wait();
	}

	virtual void Draw(int pass){
		//Thread::wait();
		//Debug::Time timeWait("Wait Update");
		//timeWait.end();
		//mesh.draw();
		spring.draw(pass);
		for (int i = 0; i<equipmentNum; i++) equipment[i].draw();
	}
	virtual void Sync(){
		if (spring.updateFlexActives){

			g_activeIndices.resize(0);
			for (auto &i : spring.actives){
				g_activeIndices.push_back(i->index);
			}

			Blood::setActives();
			flexSetActive(g_flex, &g_activeIndices[0], g_activeIndices.size(), eFlexMemoryHost);
			spring.updateFlexActives = false;
		}
		if (spring.updateFlexSprings){
			flexSetSprings(g_flex, &g_springIndices[0], &g_springLengths[0], &g_springStiffness[0], g_springLengths.size(), eFlexMemoryHost);
			spring.updateFlexSprings = false;
		}
	}
};
thread Corte::Thread::t;
mutex Corte::Thread::dataMtx;
atomic<bool> Corte::Thread::updating;



class Livers : public Scene
{
public:


	Livers(const char* name) :
		Scene(name),
		mFile("../../data/cube.obj"),
		mScale(5.0f),
		mOffset(0.0f, 1.0f, 0.0f),
		mRadius(0.1f),
		mClusterSpacing(2.75f),
		mClusterRadius(3.0f),
		mClusterStiffness(0.15f),
		mLinkRadius(0.0f),
		mLinkStiffness(1.0f),
		mSurfaceSampling(1.0f),
		mVolumeSampling(4.0f),
		mSkinningFalloff(2.0f),
		mSkinningMaxDistance(100.0f)
	{
	}

	

	virtual void Initialize()
	{
		float radius = mRadius;

		g_params.mRadius = radius;
		g_params.mDynamicFriction = 0.35f;
		g_params.mParticleFriction = 0.25f;
		g_params.mDissipation = 0.0f;
		g_params.mNumIterations = 4;
		g_params.mViscosity = 0.0f;
		g_params.mDrag = 0.0f;
		g_params.mLift = 0.0f;
		g_params.mCollisionDistance = radius*0.75f;

		g_windStrength = 0.0f;

		g_numSubsteps = 2;

		// draw options
		g_drawPoints = false;
		g_wireframe = false;
		g_drawSprings = false;
		g_drawBases = false;

		g_rigidOffsets.push_back(0);

		mInstances.resize(0);

		CreateBodies();

		// fix any particles below the ground plane in place
		for (int i = 0; i < int(g_positions.size()); ++i)
			if (g_positions[i].y < 0.0f)
				g_positions[i].w = 0.0f;

		// plinth
		//CreateBox();

		// expand radius for better self collision
		g_params.mRadius *= 1.5f;

		g_lightDistance *= 10.5f;
		
		if (!TgaLoad("../../data/textures/liver.tga", texture))
		{
			printf("Could not open texture\n");
			return;
		}

		glVerify(glActiveTexture(GL_TEXTURE10));
		glVerify(glGenTextures(1, &textureId));
		glVerify(glBindTexture(GL_TEXTURE_2D, textureId));
		glVerify(glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, texture.m_width, texture.m_height, 0, GL_RGBA, GL_UNSIGNED_BYTE, texture.m_data));
		glVerify(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST));
		glVerify(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST));


		Mesh* m = CreateCube();
		m = CreateSphere(50, 50, 1.0f);
		

		m->Normalize(6.0f);
		print((int)m->m_positions.size());
		mesh = MeshManager(m);
		//cutting = MeshCutting(&mesh);
	}

	virtual void CreateBodies()
	{
		// build soft body 
		for (int x = 0; x < 1; ++x)
		{
			for (int y = 0; y < 1; ++y)
			{
				for (int z = 0; z < 1; ++z)
				{
					CreateSoftBody(mRadius, mOffset + Vec3(x*(mScale.x + 1), y*(mScale.y + 1), z*(mScale.z + 1))*mRadius, mClusterStiffness, mInstances.size());
					printf("%d %d %d\n", x, y, z);
				}
			}
		}


	}

	void CreateSoftBody(float radius, Vec3 position, float clusterStiffness, int group = 0)
	{
		Instance instance;

		Mesh* mesh = ImportMesh(GetFilePathByPlatform(mFile).c_str());
		mesh->Normalize();
		mesh->Transform(TranslationMatrix(Point3(position))*ScaleMatrix(mScale*radius));

		instance.mMesh = mesh;
		instance.mColor = Vec3(0.5f, 0.5f, 1.0f);
		instance.mOffset = g_rigidTranslations.size();

		// create soft body definition
		FlexExtAsset* asset = flexExtCreateSoftFromMesh(
			(float*)&instance.mMesh->m_positions[0],
			instance.mMesh->m_positions.size(),
			(int*)&instance.mMesh->m_indices[0],
			instance.mMesh->m_indices.size(),
			radius,
			mVolumeSampling,
			mSurfaceSampling,
			mClusterSpacing*radius,
			mClusterRadius*radius,
			clusterStiffness,
			mLinkRadius*radius,
			mLinkStiffness);

		// create skinning
		const int maxWeights = 4;

		instance.mSkinningIndices.resize(instance.mMesh->m_positions.size()*maxWeights);
		instance.mSkinningWeights.resize(instance.mMesh->m_positions.size()*maxWeights);

		for (int i = 0; i < asset->mNumShapes; ++i)
			instance.mRigidRestPoses.push_back(Vec3(&asset->mShapeCenters[i * 3]));

		flexExtCreateSoftMeshSkinning(
			(float*)&instance.mMesh->m_positions[0],
			instance.mMesh->m_positions.size(),
			asset->mShapeCenters,
			asset->mNumShapes,
			mSkinningFalloff,
			mSkinningMaxDistance,
			&instance.mSkinningWeights[0],
			&instance.mSkinningIndices[0]);

		const int particleOffset = g_positions.size();
		const int indexOffset = g_rigidOffsets.back();

		// add particle data to solver
		for (int i = 0; i < asset->mNumParticles; ++i)
		{
			g_positions.push_back(&asset->mParticles[i * 4]);
			g_velocities.push_back(0.0f);

			const int phase = flexMakePhase(group, eFlexPhaseSelfCollide | eFlexPhaseSelfCollideFilter);
			g_phases.push_back(phase);
		}

		// add shape data to solver
		for (int i = 0; i < asset->mNumShapeIndices; ++i)
			g_rigidIndices.push_back(asset->mShapeIndices[i] + particleOffset);

		for (int i = 0; i < asset->mNumShapes; ++i)
		{
			g_rigidOffsets.push_back(asset->mShapeOffsets[i] + indexOffset);
			g_rigidTranslations.push_back(Vec3(&asset->mShapeCenters[i * 3]));
			g_rigidRotations.push_back(Quat());
			g_rigidCoefficients.push_back(asset->mShapeCoefficients[i]);
		}

		// add link data to the solver 
		for (int i = 0; i < asset->mNumSprings; ++i)
		{
			g_springIndices.push_back(asset->mSpringIndices[i * 2 + 0]);
			g_springIndices.push_back(asset->mSpringIndices[i * 2 + 1]);

			g_springStiffness.push_back(asset->mSpringCoefficients[i]);
			g_springLengths.push_back(asset->mSpringRestLengths[i]);
		}

		flexExtDestroyAsset(asset);

		mInstances.push_back(instance);
	}


	virtual void Update(){

		//mesh.removeTriangle(mesh.triangles.last);

		/*int count = rand() % mesh.triangles.size;
		auto i = mesh.triangles.first;
		while (i != NULL){
			if (count-- == 0){
				//mesh.splitTriangle(i);
				mesh.splitEdge(i->vertices[0], i->vertices[1]);
				break;
			}
			i = (MeshManager::Triangle*) i->next;
		}*/

		//cutting.compute();
		//mesh.updateMesh();

	}

	virtual void Draw(int pass)
	{
		if (!g_drawMesh)
			return;

		glDisable(GL_CULL_FACE);
		//mesh.updateMesh();
		DrawFlatMesh(mesh.mesh, Vec3(1, 0, 0));
		//if (!cutting.subtraction.mesh.vertices.size) DrawMesh(mesh.mesh, Vec3(1, 0, 0));
		//cutting.draw();
		

		for (int s = 0; s < int(mInstances.size()); ++s)
		{
			const Instance& instance = mInstances[s];

			Mesh m;
			m.m_positions.resize(instance.mMesh->m_positions.size());
			m.m_normals.resize(instance.mMesh->m_normals.size());
			m.m_texcoords[0].resize(instance.mMesh->m_texcoords[0].size());
			m.m_indices = instance.mMesh->m_indices;


			for (int i = 0; i < int(instance.mMesh->m_positions.size()); ++i)
			{
				Vec3 softPos;
				Vec3 softNormal;

				for (int w = 0; w < 4; ++w)
				{
					const int cluster = instance.mSkinningIndices[i * 4 + w];
					const float weight = instance.mSkinningWeights[i * 4 + w];

					if (cluster > -1)
					{
						// offset in the global constraint array
						int rigidIndex = cluster + instance.mOffset;

						Vec3 localPos = Vec3(instance.mMesh->m_positions[i]) - instance.mRigidRestPoses[cluster];

						Vec3 skinnedPos = g_rigidTranslations[rigidIndex] + Rotate(g_rigidRotations[rigidIndex], localPos);
						Vec3 skinnedNormal = Rotate(g_rigidRotations[rigidIndex], instance.mMesh->m_normals[i]);

						softPos += skinnedPos*weight;
						softNormal += skinnedNormal*weight;
					}
				}

				m.m_texcoords[0][i] = instance.mMesh->m_texcoords[0][i];
				m.m_positions[i] = Point3(softPos);
				m.m_normals[i] = softNormal;
			}

			DrawTextureMesh(&m, instance.mColor, textureId);

		}


	}

	struct Instance
	{
		Mesh* mMesh;
		std::vector<int> mSkinningIndices;
		std::vector<float> mSkinningWeights;
		vector<Vec3> mRigidRestPoses;
		Vec3 mColor;
		int mOffset;
	};

	std::vector<Instance> mInstances;

	const char* mFile;
	Vec3 mScale;
	Vec3 mOffset;

	float mRadius;

	float mClusterSpacing;
	float mClusterRadius;
	float mClusterStiffness;

	float mLinkRadius;
	float mLinkStiffness;

	float mSurfaceSampling;
	float mVolumeSampling;

	float mSkinningFalloff;
	float mSkinningMaxDistance;

	TgaImage texture;
	GLuint textureId;

	MeshManager mesh;
	//MeshCutting cutting;

};
