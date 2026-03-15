class TetrahedarlMesh
{
public:

	int index;
	int sizeX, sizeY, sizeZ;
	int nParticles;
	//vector<int> tetrahedronsByParticle;
	vector<int> triangleTetrahedron;
	Mesh mesh;

	struct Tetrahedron{

		//TetrahedarlMesh *t;
		int particles[8];
		bool faces[6];
		bool removed;
		TetrahedarlMesh *mesh;
		int x, y, z;
		int springIndex;

		Tetrahedron(int a, int b, int c, int d, int e, int f, int g, int h, int _x, int _y, int _z, TetrahedarlMesh *m){
			x = _x;
			y = _y;
			z = _z;
			mesh = m;
			removed = false;
			particles[0] = a;
			particles[1] = b;
			particles[2] = c;
			particles[3] = d;
			particles[4] = e;
			particles[5] = f;
			particles[6] = g;
			particles[7] = h;

			faces[0] = false;
			faces[1] = false;
			faces[2] = false;
			faces[3] = false;
			faces[4] = false;
			faces[5] = false;

			//for (int i = 0; i < 8; i++) mesh->tetrahedronsByParticle[particles[i] - mesh->index]++;

			float s = 1.0f;

			springIndex = g_springLengths.size();

			CreateSpring(particles[0], particles[1], s);
			CreateSpring(particles[1], particles[3], s);
			CreateSpring(particles[3], particles[2], s);
			CreateSpring(particles[2], particles[0], s);

			CreateSpring(particles[4], particles[5], s);
			CreateSpring(particles[5], particles[7], s);
			CreateSpring(particles[7], particles[6], s);
			CreateSpring(particles[6], particles[4], s);

			CreateSpring(particles[4], particles[0], s);
			CreateSpring(particles[5], particles[1], s);
			CreateSpring(particles[7], particles[3], s);
			CreateSpring(particles[6], particles[2], s);


			CreateSpring(particles[0], particles[3], s);
			CreateSpring(particles[6], particles[5], s);
			CreateSpring(particles[2], particles[4], s);
			CreateSpring(particles[7], particles[1], s);
			CreateSpring(particles[2], particles[7], s);
			CreateSpring(particles[4], particles[1], s);


			CreateSpring(particles[1], particles[6], s);
			CreateSpring(particles[0], particles[7], s);
			CreateSpring(particles[4], particles[3], s);
			CreateSpring(particles[5], particles[2], s);


		}

		void setSprings(){
			g_springIndices[(springIndex + 0) * 2 + 0] = particles[0];
			g_springIndices[(springIndex + 0) * 2 + 1] = particles[1];

			g_springIndices[(springIndex + 1) * 2 + 0] = particles[1];
			g_springIndices[(springIndex + 1) * 2 + 1] = particles[3];

			g_springIndices[(springIndex + 2) * 2 + 0] = particles[3];
			g_springIndices[(springIndex + 2) * 2 + 1] = particles[2];

			g_springIndices[(springIndex + 3) * 2 + 0] = particles[2];
			g_springIndices[(springIndex + 3) * 2 + 1] = particles[0];

			g_springIndices[(springIndex + 4) * 2 + 0] = particles[4];
			g_springIndices[(springIndex + 4) * 2 + 1] = particles[5];

			g_springIndices[(springIndex + 5) * 2 + 0] = particles[5];
			g_springIndices[(springIndex + 5) * 2 + 1] = particles[7];

			g_springIndices[(springIndex + 6) * 2 + 0] = particles[7];
			g_springIndices[(springIndex + 6) * 2 + 1] = particles[6];

			g_springIndices[(springIndex + 7) * 2 + 0] = particles[6];
			g_springIndices[(springIndex + 7) * 2 + 1] = particles[4];

			g_springIndices[(springIndex + 8) * 2 + 0] = particles[4];
			g_springIndices[(springIndex + 8) * 2 + 1] = particles[0];

			g_springIndices[(springIndex + 9) * 2 + 0] = particles[5];
			g_springIndices[(springIndex + 9) * 2 + 1] = particles[1];

			g_springIndices[(springIndex + 10) * 2 + 0] = particles[7];
			g_springIndices[(springIndex + 10) * 2 + 1] = particles[3];

			g_springIndices[(springIndex + 11) * 2 + 0] = particles[6];
			g_springIndices[(springIndex + 11) * 2 + 1] = particles[2];

			g_springIndices[(springIndex + 12) * 2 + 0] = particles[0];
			g_springIndices[(springIndex + 12) * 2 + 1] = particles[3];

			g_springIndices[(springIndex + 13) * 2 + 0] = particles[6];
			g_springIndices[(springIndex + 13) * 2 + 1] = particles[5];

			g_springIndices[(springIndex + 14) * 2 + 0] = particles[2];
			g_springIndices[(springIndex + 14) * 2 + 1] = particles[4];

			g_springIndices[(springIndex + 15) * 2 + 0] = particles[7];
			g_springIndices[(springIndex + 15) * 2 + 1] = particles[1];

			g_springIndices[(springIndex + 16) * 2 + 0] = particles[2];
			g_springIndices[(springIndex + 16) * 2 + 1] = particles[7];

			g_springIndices[(springIndex + 17) * 2 + 0] = particles[4];
			g_springIndices[(springIndex + 17) * 2 + 1] = particles[1];

			g_springIndices[(springIndex + 18) * 2 + 0] = particles[1];
			g_springIndices[(springIndex + 18) * 2 + 1] = particles[6];

			g_springIndices[(springIndex + 19) * 2 + 0] = particles[0];
			g_springIndices[(springIndex + 19) * 2 + 1] = particles[7];

			g_springIndices[(springIndex + 20) * 2 + 0] = particles[4];
			g_springIndices[(springIndex + 20) * 2 + 1] = particles[3];

			g_springIndices[(springIndex + 21) * 2 + 0] = particles[5];
			g_springIndices[(springIndex + 21) * 2 + 1] = particles[2];
		}

		void drop(){
			if (removed) return;
			removed = true;
			for (int i = 0; i < 6; i++) faces[i] = true;
			int activeCount = flexGetActiveCount(g_flex);
			for (int i = 0; i < 8; i++){
				g_positions[activeCount] = g_positions[particles[i]] ;
				g_velocities[activeCount] = Vec3(0.0f);
				g_phases[activeCount] = g_phases[particles[i]];
				particles[i] = activeCount;
				activeCount++;
			}
			print(activeCount);
			flexSetActive(g_flex, &g_activeIndices[0], activeCount, eFlexMemoryHost);
			setSprings();
			updateNeighborsFaces();
		}

		void remove(){
			print(x, y, z);
			if(removed) return;
			removed = true;
			for (int i = 0; i < 22; i++) g_springStiffness[springIndex + i] = 0.0f;
			for (int i = 0; i < 6; i++) faces[i] = false;

			updateNeighborsFaces();

		}

		void updateNeighborsFaces(){
			Tetrahedron *t;
			t = mesh->getTetrahetron(x - 1, y, z);
			if (t && !t->removed){
				t->faces[1] = true;
			}
			t = mesh->getTetrahetron(x + 1, y, z);
			if (t && !t->removed){
				t->faces[0] = true;
			}
			t = mesh->getTetrahetron(x, y - 1, z);
			if (t && !t->removed){
				t->faces[3] = true;
			}
			t = mesh->getTetrahetron(x, y + 1, z);
			if (t && !t->removed){
				t->faces[2] = true;
			}
			t = mesh->getTetrahetron(x, y, z - 1);
			if (t && !t->removed){
				t->faces[5] = true;
			}
			t = mesh->getTetrahetron(x, y, z + 1);
			if (t && !t->removed){
				t->faces[4] = true;
			}
		}

	};

	vector<Vec3> particlesAcceletarion;
	vector<Tetrahedron> tetrahedrons;

	int getIndex(int x, int y, int z){
		return index + x + z * (sizeX + 1) + y * (sizeZ + 1) * (sizeX + 1);
	}

	Tetrahedron *getTetrahetron(int x, int y, int z){
		if (x < 0 || x >= sizeX) return NULL;
		if (y < 0 || y >= sizeY) return NULL;
		if (z < 0 || z >= sizeZ) return NULL;
		return &tetrahedrons[x + z * sizeX + y * sizeZ * sizeX];
	}

	TetrahedarlMesh(){};
	TetrahedarlMesh(int _x, int _y, int _z, Vec3 p){
		sizeX = _x;
		sizeY = _y;
		sizeZ = _z;

		index = g_positions.size();
		int phase = flexMakePhase(0, eFlexPhaseSelfCollide);

		nParticles = (sizeX + 1) * (sizeY + 1) * (sizeZ + 1);
		//tetrahedronsByParticle.resize(nParticles);

		for (int y = 0; y < sizeY + 1; y++){
			for (int z = 0; z < sizeZ + 1; z++){
				for (int x = 0; x < sizeX + 1; x++){
					g_positions.push_back(Vec4(Vec3((float)x, (float)y, (float)z)*0.05f + p, 1.0f));
					g_velocities.push_back(Vec3(0.0f));
					g_phases.push_back(phase);
					particlesAcceletarion.push_back(Vec3(0.0f));
				}
			}
		}

		for (int y = 0; y < sizeY; y++){
			for (int z = 0; z < sizeZ; z++){
				for (int x = 0; x < sizeX; x++){
					tetrahedrons.push_back(Tetrahedron(
						getIndex(x, y, z),
						getIndex(x+1, y, z),
						getIndex(x, y, z+1),
						getIndex(x+1, y, z+1),
						getIndex(x, y+1, z),
						getIndex(x+1, y+1, z),
						getIndex(x, y+1, z+1),
						getIndex(x+1, y+1, z+1),
						x,y,z,this
					));
					Tetrahedron *t = getTetrahetron(x, y, z);
					t->faces[0] = (x == 0);
					t->faces[1] = (x == sizeX - 1);
					t->faces[2] = (y == 0);
					t->faces[3] = (y == sizeY - 1);
					t->faces[4] = (z == 0);
					t->faces[5] = (z == sizeZ - 1);
				}
			}
		}
	}

	vector<int> particlesMeshIndex;
	vector<int> meshParticlesIndex;

	void addTriangle(int a, int b, int c){
		
		//if (tetrahedronsByParticle[a] == 8 && tetrahedronsByParticle[b] == 8 && tetrahedronsByParticle[c] == 8) return;

		if (particlesMeshIndex[a] == -1){
			particlesMeshIndex[a] = mesh.m_positions.size();
			mesh.m_positions.push_back((Point3)g_positions[a]);
			meshParticlesIndex.push_back(a);
		}
		if (particlesMeshIndex[b] == -1){
			particlesMeshIndex[b] = mesh.m_positions.size();
			mesh.m_positions.push_back((Point3)g_positions[b]);
			meshParticlesIndex.push_back(b);
		}
		if (particlesMeshIndex[c] == -1){
			particlesMeshIndex[c] = mesh.m_positions.size();
			mesh.m_positions.push_back((Point3)g_positions[c]);
			meshParticlesIndex.push_back(c);
		}

		mesh.m_indices.push_back(particlesMeshIndex[a]);
		mesh.m_indices.push_back(particlesMeshIndex[b]);
		mesh.m_indices.push_back(particlesMeshIndex[c]);

	};


	void updateMesh(){

		meshParticlesIndex.clear();
		particlesMeshIndex.clear();
		triangleTetrahedron.clear();
		particlesMeshIndex.resize(nParticles + 64 * 1024, -1);

		mesh.m_positions.clear();
		mesh.m_indices.clear();
		int pos = -1;
		for (auto &i : tetrahedrons){
			pos++;
			//if (i.removed) continue;
			if (i.faces[4]){
				triangleTetrahedron.push_back(pos);
				triangleTetrahedron.push_back(pos);
				addTriangle(i.particles[5], i.particles[0], i.particles[4]);
				addTriangle(i.particles[5], i.particles[1], i.particles[0]);
			}
			if (i.faces[5]){
				triangleTetrahedron.push_back(pos);
				triangleTetrahedron.push_back(pos);
				addTriangle(i.particles[7], i.particles[6], i.particles[2]);
				addTriangle(i.particles[7], i.particles[2], i.particles[3]);
			}
			if (i.faces[0]){
				triangleTetrahedron.push_back(pos);
				triangleTetrahedron.push_back(pos);
				addTriangle(i.particles[6], i.particles[4], i.particles[0]);
				addTriangle(i.particles[6], i.particles[0], i.particles[2]);
			}
			if (i.faces[1]){
				triangleTetrahedron.push_back(pos);
				triangleTetrahedron.push_back(pos);
				addTriangle(i.particles[7], i.particles[3], i.particles[1]);
				addTriangle(i.particles[5], i.particles[7], i.particles[1]);
			}
			if (i.faces[2]){
				triangleTetrahedron.push_back(pos);
				triangleTetrahedron.push_back(pos);
				addTriangle(i.particles[3], i.particles[2], i.particles[0]);
				addTriangle(i.particles[3], i.particles[0], i.particles[1]);
			}
			if (i.faces[3]){
				triangleTetrahedron.push_back(pos);
				triangleTetrahedron.push_back(pos);
				addTriangle(i.particles[5], i.particles[4], i.particles[6]);
				addTriangle(i.particles[6], i.particles[7], i.particles[5]);
			}
		}

		/*mesh.m_indices[0] = mesh.m_indices[10 * 3 + 0];
		mesh.m_indices[1] = mesh.m_indices[10 * 3 + 1];
		mesh.m_indices[2] = mesh.m_indices[10 * 3 + 2];

		mesh.m_indices.resize(3);*/
		mesh.CalculateNormals();

	}

	vector<Vec3> collisions;

	void computeCollision(){

		collisions.clear();

		float radius = 0.05f;
		float sumMaxForce = 0;
		Vec3 forceDir;

		for (auto &i : tetrahedrons) i.mesh = this;

		for (int i = 0; i < mesh.m_indices.size() / 3; i++){

			const Vec3 a = mesh.m_positions[mesh.m_indices[i * 3 + 0]];
			const Vec3 b = mesh.m_positions[mesh.m_indices[i * 3 + 1]];
			const Vec3 c = mesh.m_positions[mesh.m_indices[i * 3 + 2]];
			const Vec3 pA = Phantom::position;
			const Vec3 pB = Phantom::position - Phantom::direction;

			if (
				LengthSq((a + b + c) / 3.0f - pA) > 0.4f * 0.3f
				&& LengthSq((a + b + c) / 3.0f - pB) > 0.4f * 0.3f
				&& LengthSq((a + b + c) / 3.0f - (pA + pB) / 2.0f) > 0.4f * 0.3f
				) continue;

			Matrix33 m = TraingleMatrix33(a, b, c);
			Matrix33 mT = Transpose(m);
			const Vec3 n = TriangleNormal(a, b, c);

			const Vec3 aR = m * a;
			const Vec3 bR = m * b;
			const Vec3 cR = m * c;
			const Vec3 pAR = m * pA;
			const Vec3 pBR = m * pB;

			Vec3 collision;
			Vec3 avgCollision;
			float force = 0.0f;
			float maxForce = 0.0f;
			float f;


			//print(pAR.z, aR.z, bR.z, cR.z);

			if (PointInTriangle((Vec2)pAR, (Vec2)aR, (Vec2)bR, (Vec2)cR)){
				f = aR.z + radius - pAR.z;
				if (f > 0 && f < 0.3f){
					//Debug::addLine(mT * Vec3(pAR.x, pAR.y, aR.z), mT * Vec3(pAR.x, pAR.y, aR.z) + n * f * 10.0f);
					avgCollision += pAR * f;
					force += f;
					maxForce = max(force, f);
				}
			}
			if (PointInTriangle((Vec2)pBR, (Vec2)aR, (Vec2)bR, (Vec2)cR)){
				f = aR.z + radius - pBR.z;
				if (f > 0 && f < 0.3f){
					//Debug::addLine(mT * Vec3(pBR.x, pBR.y, aR.z), mT * Vec3(pBR.x, pBR.y, aR.z) + n * f * 10.0f);
					avgCollision += pBR * f;
					force += f;
					maxForce = max(force, f);
				}
			}
			float sf;
			if (SegmentsIntersection((Vec2)pAR, (Vec2)pBR, (Vec2)aR, (Vec2)bR, sf)){
				Vec3 p = pAR + (pBR - pAR)*sf;
				f = aR.z + radius - p.z;
				if (f > 0 && f < 0.3f){
					//Debug::addLine(mT * Vec3(p.x, p.y, aR.z), mT * Vec3(p.x, p.y, aR.z) + n * f * 10.0f);
					avgCollision += p * f;
					force += f;
					maxForce = max(force, f);
				}
			}
			if (SegmentsIntersection((Vec2)pAR, (Vec2)pBR, (Vec2)bR, (Vec2)cR, sf)){
				Vec3 p = pAR + (pBR - pAR)*sf;
				f = aR.z + radius - p.z;
				if (f > 0 && f < 0.3f){
					//Debug::addLine(mT * Vec3(p.x, p.y, aR.z), mT * Vec3(p.x, p.y, aR.z) + n * f * 10.0f);
					avgCollision += p * f;
					force += f;
					maxForce = max(force, f);
				}
			}
			if (SegmentsIntersection((Vec2)pAR, (Vec2)pBR, (Vec2)cR, (Vec2)aR, sf)){
				Vec3 p = pAR + (pBR - pAR)*sf;
				f = aR.z + radius - p.z;
				if (f > 0 && f < 0.3f){
					//Debug::addLine(mT * Vec3(p.x, p.y, aR.z), mT * Vec3(p.x, p.y, aR.z) + n * f * 10.0f);
					avgCollision += p * f;
					force += f;
					maxForce = max(force, f);
				}
			}

			if (force > 0){
				collision = avgCollision /= force;
				collision.z = aR.z;
				//Debug::addLine(mT * collision, mT * collision + n * maxForce * 10.0f);
				
				Vec3 bary = Barycentric((Vec2)collision, (Vec2)aR, (Vec2)bR, (Vec2)cR);
				Vec3 car = Cartesian(bary, a, b, c);


				/*g_positions[meshParticlesIndex[mesh.m_indices[i * 3 + 0]]] += Vec4(bary.x * -n, 0);
				g_positions[meshParticlesIndex[mesh.m_indices[i * 3 + 1]]] += Vec4(bary.y * -n, 0);
				g_positions[meshParticlesIndex[mesh.m_indices[i * 3 + 2]]] += Vec4(bary.z * -n, 0);*/

				g_velocities[meshParticlesIndex[mesh.m_indices[i * 3 + 0]]] += bary.x * -n * 5;
				g_velocities[meshParticlesIndex[mesh.m_indices[i * 3 + 1]]] += bary.y * -n * 5;
				g_velocities[meshParticlesIndex[mesh.m_indices[i * 3 + 2]]] += bary.z * -n * 5;

				/*particlesAcceletarion[meshParticlesIndex[mesh.m_indices[i * 3 + 0]]] = bary.x * -n * 100;
				particlesAcceletarion[meshParticlesIndex[mesh.m_indices[i * 3 + 1]]] = bary.y * -n * 100;
				particlesAcceletarion[meshParticlesIndex[mesh.m_indices[i * 3 + 2]]] = bary.z * -n * 100;
				*/

				collisions.push_back(car);
				forceDir += n*maxForce;
				sumMaxForce += maxForce;

				if (maxForce > 0.2){
					if (Phantom::button1Press) tetrahedrons[triangleTetrahedron[i]].remove();
					if (Phantom::button2Press) tetrahedrons[triangleTetrahedron[i]].drop();
				}

			}

		}

		if (sumMaxForce >= 0.0001f){
			forceDir /= sumMaxForce;
			Phantom::planeNormal = Phantom::planeNormal*0.5f + forceDir * 0.5f;
			Phantom::planePoint = Phantom::planePoint*0.5f + (Phantom::position + forceDir*0.1)*0.5f;
			Debug::addLine(Phantom::planePoint, Phantom::planePoint + Phantom::planeNormal);
		}
		else{
			Phantom::planeNormal = Vec3(0.0f);
		}


		/*for (int i = 0; i < nParticles; i++){
			for (auto &j : collisions){
				g_velocities[i] = particlesAcceletarion[i] * 0.5f + g_velocities[i] * 0.5f;
				particlesAcceletarion[i] *= 0.999f;
			}
		}*/

	}

	void draw(){
		DrawMesh(&mesh, Vec3(1.0f));
	}

};