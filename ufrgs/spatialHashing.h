

class SpatianHashing
{
public:
	vector<vector<int>> hash;
	//vector<Vec3> points;
	SpatianHashing(){};
	SpatianHashing(int size){
		hash.resize(size);
	};

	int f(int u, int v, int w){
		return 0;
		int r = (u * 1234 + v * 123 + w) % hash.size();
		if (r < 0) return -r;
		return r;
	}

	void add(int i, Vec3 p, float radius){
		int u, v, w;
		u = (int)p.x;
		v = (int)p.y;
		w = (int)p.z;
		add(i, u, v, w);
	}

	void add(int i, int u, int v, int w){
		hash[f(u, v, w)].push_back(i);
	}
	
	vector<int> & get(Vec3 p){
		int u, v, w;
		u = (int)p.x;
		v = (int)p.y;
		w = (int)p.z;
		return hash[f(u, v, w)];
	}

	void clear(){
		for (int i = 0; i < hash.size(); i++){
			hash[i].resize(0);
		}
	}
	/*
	void construct(){
		clear();
		for (int i = 0; i < points.size(); i++)
			add(i, 0.2f);
		}
	}*/

};