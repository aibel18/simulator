template <typename Type>
class DoubleBuffering{
public:
	Type v[5];
	int position = 0;
	int nextPosition = 1;

	void swap(){
		position = nextPosition;
		nextPosition = (position + 1) % 5;
	}

	Type &write(){
		return v[nextPosition];
	}

	Type &read(){
		return v[position];
	}


};