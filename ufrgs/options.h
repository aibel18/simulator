class Options{
public:

	struct parameterFloat{
		parameterFloat(string label, float v = 0.0f, float min = 0.0f, float max = 1.0f, float inc = 0.001f){
			this->label = label;
			this->v = v;
			this->min = min;
			this->max = max;
			this->inc = inc;
			parametersFloat.push_back(this);
		}
		string label;
		float v, max, min, inc;
		operator float() const{ return v; }
		float get(){ return v; };
		float set(float v){ return this->v = v; };
	};
	static vector<parameterFloat*> parametersFloat;

	struct parameterBool{
		parameterBool(string label, bool v = false){
			this->label = label;
			this->v = v;
			parametersBool.push_back(this);
		}
		string label;
		bool v;;
		operator bool() const{ return v; }
		bool get(){ return v; };
		bool set(bool v){ return this->v = v; };
	};
	static vector<parameterBool*> parametersBool;

	static void drawParameters(){
		if (parametersBool.size() == 0 && parametersFloat.size() == 0) return;
		static int scroll;
		imguiBeginScrollArea("Options", g_screenWidth - 200 - 20, 20, 200, 200, &scroll);
		for (auto &i : parametersBool){
			if (imguiCheck(i->label.c_str(), i->v))i->v = !i->v;
		}
		for (auto &i : parametersFloat){
			imguiSlider(i->label.c_str(), &i->v, i->min, i->max, i->inc);
		}
		imguiEndScrollArea();
	}

	static parameterFloat MCFactor;
	static parameterFloat MeshSmooth;
	static parameterFloat MeshExpand;

	static parameterFloat ExtraPower;
	static parameterFloat ExtraRange;

	static parameterFloat Texture3DX;
	static parameterFloat Texture3DY;
	static parameterFloat Texture3DZ;
	static parameterFloat Texture3DScale;

	static parameterFloat DebugX;
	static parameterFloat DebugY;
	static parameterFloat DebugZ;
	static parameterFloat DebugW;

	static parameterFloat Coagulation;
	static parameterFloat Fulguration;

	static parameterBool DrawMesh;
	static parameterBool DrawHeat;
	static parameterBool DrawDensity;
	static parameterBool DrawCluster;
	static parameterBool DrawMaxTemp;
	static parameterBool DrawOrientation;
	static parameterBool FixRigidsPosition;
	

};
Options::parameterFloat Options::MCFactor("MC Factor", 0.05f, 0.0f, 0.1f);
Options::parameterFloat Options::MeshSmooth("Mesh Smooth", 0.70f, 0.0f, 1.0f);
Options::parameterFloat Options::MeshExpand("Mesh Expand", 0.00f, -1.0f, 1.0f);

Options::parameterFloat Options::ExtraPower("Extra Power", 0.00f, -140.0f, 1000.0f);
Options::parameterFloat Options::ExtraRange("Extra Range", 0.00f, -1.0f, 20.0f);

Options::parameterFloat Options::Coagulation("Coagulation", 0.00f, 0.0f, 2.0f);
Options::parameterFloat Options::Fulguration("Fulguration", 0.00f, 0.0f, 2.0f);



Options::parameterFloat Options::Texture3DX("Texture X", 0.00f, 0.0f, 3.0f);
Options::parameterFloat Options::Texture3DY("Texture Y", 0.00f, 0.0f, 3.0f);

//Options::parameterFloat Options::Texture3DZ("Texture Z", 0.00f, 0.0f, 3.0f);
//Options::parameterFloat Options::Texture3DScale("Texture Scale", 1.0f, 0.0f, 2.0f);

Options::parameterFloat Options::Texture3DZ("Texture Z", 0.341f, 0.0f, 3.0f);
Options::parameterFloat Options::Texture3DScale("Texture Scale", 0.663f, 0.0f, 2.0f);


/*Options::parameterFloat Options::Texture3DX("Texture X", 0.145f, 0.0f, 3.0f);
Options::parameterFloat Options::Texture3DY("Texture Y", 1.229f, 0.0f, 3.0f);
Options::parameterFloat Options::Texture3DZ("Texture Z", 0.577f, 0.0f, 3.0f);
Options::parameterFloat Options::Texture3DScale("Texture Scale", 0.423f, 0.0f, 2.0f);*/

Options::parameterFloat Options::DebugX("Debug X", 1.00f, -1.0f, 2.0f);
Options::parameterFloat Options::DebugY("Debug Y", 1.00f, -1.0f, 2.0f);
Options::parameterFloat Options::DebugZ("Debug Z", 1.00f, -1.0f, 2.0f);
Options::parameterFloat Options::DebugW("Debug W", 1.00f, -1.0f, 2.0f);

Options::parameterBool Options::DrawMesh("Draw Mesh", true);
Options::parameterBool Options::DrawHeat("Draw Heat");
Options::parameterBool Options::DrawMaxTemp("Draw Max Temp");
Options::parameterBool Options::DrawDensity("Draw Density");
Options::parameterBool Options::DrawCluster("Draw Cluster");
Options::parameterBool Options::DrawOrientation("Draw Orientation");
Options::parameterBool Options::FixRigidsPosition("Fix Rigids Position");

vector<Options::parameterFloat*> Options::parametersFloat;
vector<Options::parameterBool*> Options::parametersBool;
