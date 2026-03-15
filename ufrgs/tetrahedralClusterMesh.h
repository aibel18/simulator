class TetrahedarlClusterMesh
{
public:

	int index;
	int sizeX, sizeY, sizeZ;
	int nParticles;
	int clusterSize = 2;
	//vector<int> tetrahedronsByParticle;
	Mesh mesh;
	int getIndex(int x, int y, int z){
		return index + x + z * (sizeX + 1) + y * (sizeZ + 1) * (sizeX + 1);
	}

	void addCluster(int x, int y, int z){

		for (int i = 0; i < clusterSize; i++){
			for (int j = 0; j < clusterSize; j++){
				for (int k = 0; k < clusterSize; k++){
					g_rigidIndices.push_back(getIndex(x+i, y+j, z+k));
				}
			}
		}


		g_rigidCoefficients.push_back(1.0f);
		g_rigidOffsets.push_back(g_rigidIndices.size());


	}
	
	TetrahedarlClusterMesh(){};
	TetrahedarlClusterMesh(int _x, int _y, int _z, Vec3 p){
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
				}
			}
		}

		g_rigidOffsets.push_back(0);
		for (int y = 0; y <= sizeY - (clusterSize - 1); y += (clusterSize - 1)){
			for (int z = 0; z <= sizeZ - (clusterSize - 1); z += (clusterSize - 1)){
				for (int x = 0; x <= sizeX - (clusterSize - 1); x += (clusterSize - 1)){
					addCluster(x,y,z);
				}
			}
		}
	}
};