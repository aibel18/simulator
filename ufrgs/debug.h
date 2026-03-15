#include <mutex>
class Debug
{
public:
	static vector<Vec3> lines;
	static vector<Vec3> linesColor;
	static vector<Vec3> points;
	static vector<Vec3> pointsColor;
	static vector<float> pointsSize;
	static vector<Vec3> textsPosition;
	static vector<string> texts;
	static vector<Vec3> textsColor;

	static void addLine(Vec3 a, Vec3 b, Vec3 colorA, Vec3 colorB){
		lines.push_back(a);
		lines.push_back(b);
		linesColor.push_back(colorA);
		linesColor.push_back(colorB);
	}
	static void addLine(Vec3 a, Vec3 b, Vec3 color){
		addLine(a, b, color, color);
	}
	static void addLine(Vec3 a, Vec3 b){
		addLine(a, b, Vec3(1.0f));
	}
	static void addLine(Point3 a, Point3 b, Vec3 colorA, Vec3 colorB){
		addLine((Vec3)a, (Vec3)b, colorA, colorB);
	}
	static void addLine(Point3 a, Point3 b, Vec3 color){
		addLine(a, b, color, color);
	}
	static void addLine(Point3 a, Point3 b){
		addLine(a, b, Vec3(1.0f));
	}
	static void addPoint(Vec3 p, Vec3 color = Vec3(1.0f), float size = 0.02f){
		points.push_back(p);
		pointsColor.push_back(color);
		pointsSize.push_back(size);
	}
	static void addPoint(Point3 p, Vec3 color = Vec3(1.0f), float size = 0.02f){
		addPoint((Vec3)p, color);
	}
	static void addText(string s, Vec3 p, Vec3 color = Vec3(1.0f)){
		texts.push_back(s);
		textsPosition.push_back(p);
		textsColor.push_back(color);
	}
	static void addText(string s, Point3 p, Vec3 color = Vec3(1.0f)){
		addText(s, (Vec3)p, color);
	}
	/*static void addText(string s, Point3 p, Vec3 color = Vec3(1.0f)){
		addText((char*)s.c_str(), (Vec3)p, color);
	}*/

	static void draw(string s, Vec3 p, Vec3 color = Vec3(1.0f)){
		glColor3fv(&color.x);
		glRasterPos3f(p.x, p.y, p.z);
		glutBitmapString(GLUT_BITMAP_HELVETICA_12, (const unsigned char*)s.c_str());
	}
	static void draw(string s, Point3 p, Vec3 color = Vec3(1.0f)){
		draw(s, (Vec3)p, color);
	}
	static void draw(Vec3 a, Vec3 b, Vec3 color = Vec3(1.0f)){
		glLineWidth(2.5);
		glColor3fv(&color.x);
		glBegin(GL_LINES);
		glColor3fv(&a.x);
		glVertex3fv(&b.x);
		glEnd();
	}
	static void draw(Vec3 p, Vec3 color = Vec3(1.0f), float size = 0.02f){
		glColor3fv(&color.x);
		glPushMatrix();
		glTranslatef(p.x, p.y, p.z);
		glutSolidSphere(size, 10, 10);
		glPopMatrix();
	}
	static void draw(Point3 p, Vec3 color = Vec3(1.0f), float size = 0.02f){
		draw((Vec3)p, color, size);
	}

	static void draw(){
		for (unsigned i = 0; i < points.size(); i++){
			draw(points[i], pointsColor[i], pointsSize[i]);
		}

		glLineWidth(3.5);
		glBegin(GL_LINES);
		for (unsigned i = 0; i < lines.size(); i++){
			glColor3fv(&linesColor[i].x);
			glVertex3fv(&lines[i].x);
		}
		glEnd();
		for (unsigned i = 0; i < texts.size(); i++){
			draw(texts[i], textsPosition[i], textsColor[i]);
		}
		clear();

	}
	static void clear(){
		lines.clear();
		linesColor.clear();
		points.clear();
		pointsColor.clear();
		pointsSize.clear();
		textsColor.clear();
	}

	struct Time;
	static vector<Time> times;
	static mutex mtx;

	struct Time{
		int t;
		string label;
		Time(string label){
			this->label = label;
			t = glutGet(GLUT_ELAPSED_TIME);
		}
		void end(){
			t = glutGet(GLUT_ELAPSED_TIME) - t;
			mtx.lock();
			times.push_back(*this);
			mtx.unlock();
		}
	};

	
	static int drawTimes(int x, int y){
		mtx.lock();
		for (unsigned i = 0; i < times.size(); i++){
			y -= 13;
			DrawImguiString(x, y, Vec3(1.0f), IMGUI_ALIGN_RIGHT, "%s: %.2fms", times[i].label.c_str(), (float)times[i].t);
		}
		times.clear();
		mtx.unlock();
		return y - 13;
	}
};

vector<Vec3> Debug::lines;
vector<Vec3> Debug::linesColor;
vector<Vec3> Debug::points;
vector<Vec3> Debug::pointsColor;
vector<float> Debug::pointsSize;
vector<Vec3> Debug::textsPosition;
vector<Vec3> Debug::textsColor;
vector<string> Debug::texts;
vector<Debug::Time> Debug::times;
mutex Debug::mtx;