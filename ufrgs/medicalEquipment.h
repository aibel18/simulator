
class MedicalEquipment{
public:

	vector<pair<float, pair<Vec3, Vec3>>> electrodes;
	vector<pair<float, pair<Vec3, Vec3>>> hapticSegments;
	float actionMargin;
	int type = 0;
	float power;
	float regulation = 0.0f;

	BufferMesh mesh[13];
	Mat44 transform;
	Mat44 modelMatrix[13];
	vector<pair<Vec3, Vec3>> modelSegments[13];
	vector<pair<Vec3, Vec3>> modelSegmentsPrev[13];
	bool resetPrev = true;
	vector<float> segmentRadius[13];
	vector<bool> segmentElectrode[13];
	vector<bool> segmentHaptic[13];
	vector<bool> segmentMass[13];
	bool drawModel[13];
	Vec3 modelColor[13];

	Mat44 hapticTranform;
	bool hapticButton1;
	bool hapticButton2;
	bool hapticFeedback;


	enum model{
		cylinder1, cylinder2,
		pivot1, pivot2, pivot3, pivot4,
		left, right,
		up, down,
		cut, caute, caute2,
	};

	void addModelSegment(int model, Vec3 a, Vec3 b, float radius, bool electrode = true, bool haptic = true, bool mass = true){
		a = Vec3(a.x, a.z, -a.y);
		b = Vec3(b.x, b.z, -b.y);
		modelSegments[model].push_back(make_pair(a, b));
		modelSegmentsPrev[model].push_back(make_pair(a, b));
		segmentRadius[model].push_back(radius);
		segmentElectrode[model].push_back(electrode);
		segmentHaptic[model].push_back(haptic);
		segmentMass[model].push_back(mass);
	}


	MedicalEquipment(){}
	void initialize(){

		transform = ScaleMatrix(0.4f) * TranslationMatrix(Point3(0, 0, -4));
		
		mesh[cylinder1] = BufferMesh(ImportMesh("../../data/equipment/cylinder1.obj"));
		mesh[cylinder2] = BufferMesh(ImportMesh("../../data/equipment/cylinder2.obj"));
		mesh[pivot1] = BufferMesh(ImportMesh("../../data/equipment/pivot1.obj"));
		mesh[pivot2] = BufferMesh(ImportMesh("../../data/equipment/pivot2.obj"));
		mesh[pivot3] = BufferMesh(ImportMesh("../../data/equipment/pivot3.obj"));
		mesh[pivot4] = BufferMesh(ImportMesh("../../data/equipment/pivot4.obj"));
		mesh[left] = BufferMesh(ImportMesh("../../data/equipment/left.obj"));
		mesh[right] = BufferMesh(ImportMesh("../../data/equipment/right.obj"));
		mesh[up] = BufferMesh(ImportMesh("../../data/equipment/up.obj"));
		mesh[down] = BufferMesh(ImportMesh("../../data/equipment/down.obj"));
		mesh[cut] = BufferMesh(ImportMesh("../../data/equipment/cut.obj"));
		mesh[caute] = BufferMesh(ImportMesh("../../data/equipment/caute.obj"));
		mesh[caute2] = BufferMesh(ImportMesh("../../data/equipment/caute2.obj"));


		addModelSegment(cylinder1, Vec3(0, 0, 0), Vec3(0, -13, 0), 0.1f, false, true);
		addModelSegment(cylinder2, Vec3(0, 0, 0), Vec3(0, -13, 0), 0.1f, false, true);

		addModelSegment(up, Vec3(0, 2.52, 0.12), Vec3(0, -0.33, 0.12), 0.07f, true, true);
		addModelSegment(down, Vec3(0, 2.52, -0.12), Vec3(0, -0.33, -0.12), 0.07f, true, true);

		addModelSegment(left, Vec3(0.15, 2.01, -0.08), Vec3(0.44, 1.21, -0.08), 0.07f, true, false);
		addModelSegment(left, Vec3(0.44, 1.21, -0.08), Vec3(0.12, 0.0, 0.0), 0.07f, true, false);
		addModelSegment(left, Vec3(0.15, 2.04, -0.10), Vec3(0.20, 0.0, 0.0), 0.06f, false, true, false);

		addModelSegment(right, Vec3(-0.15, 2.01, -0.08), Vec3(-0.44, 1.21, -0.08), 0.07f, true, false);
		addModelSegment(right, Vec3(-0.44, 1.21, -0.08), Vec3(-0.12, 0.0, 0.0), 0.07f, true, false);
		addModelSegment(right, Vec3(-0.15, 2.04, -0.10), Vec3(-0.20, 0.0, 0.0), 0.06f, false, true, false);

		addModelSegment(caute, Vec3(0.0, 1.56, 0.02), Vec3(0.0, 1.56, -0.20), 0.02f, true, false, true);
		addModelSegment(caute, Vec3(0.0, 1.56, -0.20), Vec3(0.0, 0.96, -0.18), 0.02f, true, false, true);
		addModelSegment(caute, Vec3(0.0, 0.30, -0.20), Vec3(0.0, 0.96, -0.18), 0.02f, true, false, true);
		addModelSegment(caute, Vec3(0.0, 1.56, -0.20), Vec3(0.0, 1.56, 0.02), 0.03f, false, true, false);

		addModelSegment(caute2, Vec3(0.0, 3.52, -0.18), Vec3(0.0, 0.04, -0.18), 0.02f);

		addModelSegment(cut, Vec3(0.0, 2.75, 0.17), Vec3(0.0, -0.39, -0.10), 0.03f);

		for (int j = 0; j < 13; j++){
			modelMatrix[j] = Mat44::kIdentity;
			modelColor[j] = Vec3(0.95f);
		}
		modelColor[cylinder1] = Vec3(0.01f);
		modelColor[cylinder2] = Vec3(0.01f);

		//Vec3 c = Vec3(56, 185, 220) / 255.0f;
		Vec3 c = Vec3(73, 174, 203) / 255.0f;
		modelColor[pivot1] = c;
		modelColor[pivot2] = c;
		modelColor[pivot3] = c;
		modelColor[pivot4] = c;

	}

	void inline addSegment(int m, int s){

		Mat44 t = transform * modelMatrix[m];
		float radius = segmentRadius[m][s];

		Vec3 a = Transform(t, modelSegments[m][s].first);
		Vec3 b = Transform(t, modelSegments[m][s].second);

		if (segmentHaptic[m][s]) hapticSegments.push_back(make_pair(radius, make_pair(a, b)));

		a = Transform(hapticTranform, a);
		b = Transform(hapticTranform, b);

		Quat q = QuatTwoVectors(AXIS_X, b - a);

		if (segmentElectrode[m][s]) electrodes.push_back(make_pair(radius, make_pair(a, b)));

		if (segmentMass[m][s]){


			CreateCapsule(radius, Length(b - a) * 0.5f, (a + b) * 0.5f, q);

			Vec3 aPrev, bPrev;
			if (resetPrev){
				aPrev = a;
				bPrev = b;
			}
			else{
				aPrev = modelSegmentsPrev[m][s].first;
				bPrev = modelSegmentsPrev[m][s].second;
			}
			modelSegmentsPrev[m][s].first = a;
			modelSegmentsPrev[m][s].second = b;

			g_shapePrevPositions[g_shapePrevPositions.size() - 1] = Vec4((aPrev + bPrev)*0.5f, 1.0f);
			g_shapePrevRotations[g_shapePrevRotations.size() - 1] = QuatTwoVectors(AXIS_X, bPrev - aPrev);
		}
	}

	void enableModel(int model){

		if (model == left) modelMatrix[left] = RotationMatrix(regulation*-0.8f, AXIS_Y);
		if (model == right) modelMatrix[right] = RotationMatrix(regulation*0.8f, AXIS_Y);
		if (model == up) modelMatrix[up] = RotationMatrix(regulation*0.8f, AXIS_X);
		if (model == down) modelMatrix[down] = RotationMatrix(regulation*-0.8f, AXIS_X);

		drawModel[model] = true;
		for (int i = 0; i < modelSegments[model].size(); i++){
			addSegment(model, i);
		}

	}
	

	void update(){

		if (hapticButton2){
			regulation += g_dt*2;
			if (regulation > 1.0f) regulation = 1.0f;
		}
		if (hapticButton1){
			regulation -= g_dt*2;
			if (regulation < 0.0f) regulation = 0.0f;
		}

		static bool shiftUp = true;
		if (hapticFeedback && GetKeyState(VK_LSHIFT) & 0x8000){
			if (shiftUp){
				type = (type + 1) % 5;
				resetPrev = true;
			}
			shiftUp = false;
		}
		else shiftUp = true;

		
		electrodes.clear();
		hapticSegments.clear();
		
		memset(&drawModel, 0, 13);

		if (type == 0){
			actionMargin = 1.1;
			power = 120.0f;

			enableModel(up);
			enableModel(down);
			enableModel(pivot1);
			enableModel(cylinder2);

		}
		if (type == 1){
			actionMargin = 1.2;
			power = 120.0f;

			enableModel(left);
			enableModel(right);
			enableModel(pivot4);
			enableModel(cylinder2);
		}
		if (type == 2){
			actionMargin = 1.4;
			power = 140.0f;

			enableModel(cut);
			enableModel(pivot2);
			enableModel(cylinder2);
		}
		if (type == 3){
			actionMargin = 1.3;
			power = 180.0f;

			enableModel(caute);
			enableModel(pivot3);
			enableModel(cylinder2);
		}
		if (type == 4){
			actionMargin = 1.2;
			power = 220.0f;

			enableModel(caute2);
			enableModel(pivot3);
			enableModel(cylinder2);
		}
		power *= 2.5f;
		actionMargin += Options::ExtraRange;
		power += Options::ExtraPower;

		if (hapticFeedback){
			Phantom::segments.write().clear();
			Phantom::segments.write() = hapticSegments;
			Phantom::segments.swap();
		}

		resetPrev = false;

	}

	static void clearShapes(){
		g_shapeGeometry.resize(0);
		g_shapeAabbMax.resize(0);
		g_shapeAabbMin.resize(0);
		g_shapeStarts.resize(0);
		g_shapePositions.resize(0);
		g_shapeRotations.resize(0);
		g_shapePrevPositions.resize(0);
		g_shapePrevRotations.resize(0);
		g_shapeStarts.resize(0);
		g_shapeFlags.resize(0);
	}
	static void setShapes(){
		flexSetShapes(
			g_flex,
			&g_shapeGeometry[0],
			int(g_shapeGeometry.size()),
			(float*)&g_shapeAabbMin[0],
			(float*)&g_shapeAabbMax[0],
			(int*)&g_shapeStarts[0],
			(float*)&g_shapePositions[0],
			(float*)&g_shapeRotations[0],
			(float*)&g_shapePrevPositions[0],
			(float*)&g_shapePrevRotations[0],
			&g_shapeFlags[0],
			int(g_shapeStarts.size()),
			eFlexMemoryHost);
	}


	void draw(){

		EnableCustomSpecular(230, 1.05, 0.3);
		Mat44 t = hapticTranform * transform;

		for (int i = 0; i < 13; i++) if (drawModel[i]) mesh[i].bindAndDraw(modelColor[i], t * modelMatrix[i]);

		if (drawModel[cylinder1]) mesh[cylinder2].bindAndDraw(Vec3(0.01f), t);
		if (drawModel[cylinder2]) mesh[cylinder2].bindAndDraw(Vec3(0.01f), t);

		if (drawModel[pivot1]) mesh[pivot1].bindAndDraw(Vec3(0.9f), t);
		if (drawModel[pivot2]) mesh[pivot2].bindAndDraw(Vec3(0.9f), t);
		if (drawModel[pivot3]) mesh[pivot3].bindAndDraw(Vec3(0.9f), t);
		if (drawModel[pivot4]) mesh[pivot4].bindAndDraw(Vec3(0.9f), t);

		DisableCustomSpecular();
		
	}

	bool checkElectrodesCollision(Vec3 p, Vec3 &c, float r = -1){
		if (r < 0) r = g_params.mSolidRestDistance;
		float l;
		for (auto &i : electrodes){
			float radius = actionMargin * i.first + r * 0.5f * g_pointScale;
			radius = radius * radius;
			l = DistSqPointSegment(i.second.first, i.second.second, p, c);
			if (l < radius){
				return true;
			}
		}
		return false;
	}

	float sqDistAction(Vec3 p, Vec3 &c){
		float min = FLT_MAX, l;
		Vec3 collision;

		for (auto &i : electrodes){
			l = DistSqPointSegment(i.second.first, i.second.second, p, collision);
			if (l < min){
				min = l;
				c = collision;
			}
		}
		return min;
	}
	bool checkDist(Vec3 p, float radiusSq){

		float l;
		for (auto &s : hapticSegments){

			Vec3 a = Transform(hapticTranform, s.second.first);
			Vec3 b = Transform(hapticTranform, s.second.second);

			l = DistSqPointSegment(a, b, p);
			if (l < radiusSq){
				return true;
			}
		}
		return false;
	}

};