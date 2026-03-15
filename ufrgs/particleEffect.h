class ParticleEffect{
public:

	struct Particle{
		Vec3 pos;
		Vec3 posV;
		Vec3 posA;
		float rot;
		float rotV;
		float scale;
		float scaleV;
		float alpha;
		float life = 0;
		float lifeV;
		float damping;
	};
	vector<Particle> particles;

	int size;
	int startIndex = 0;
	int endIndex = 0;
	int limitFrameAdd = 10;
	int totalFrameAdd;
	BufferMesh mesh;

	Texture texture;

	ParticleEffect(){}
	ParticleEffect(char *textureFile, int s = 1000){
		texture = Texture(textureFile);
		size = s;
		particles.resize(size);
		
		Mesh *m = CreateQuadMesh(1.0f);
		m->m_texcoords[0].push_back(Vec2(0, 0));
		m->m_texcoords[0].push_back(Vec2(1, 0));
		m->m_texcoords[0].push_back(Vec2(1, 1));
		m->m_texcoords[0].push_back(Vec2(0, 1));
		mesh = BufferMesh(m);
	}

	void compute(float dt = 0.01f){
		for (int i = startIndex; i != endIndex; i = (i + 1) % size){
			Particle &p = particles[i];
			p.life += dt*p.lifeV;
			if (p.life <= 0.1f){
				p.life = 0.0f;
				if (i == startIndex) startIndex = (i + 1) % size;
				continue;
			}
			p.pos += p.posV * dt * p.damping;
			p.posV += p.posA * dt;
			p.rot += p.rotV * dt;
			p.scale += p.scaleV * dt;
		}
		totalFrameAdd = 0;
	}

	void addParticle(
		Vec3 pos, Vec3 vel, Vec3 acel = Vec3(0.0f),
		float scale = 1.0f, float scaleV = 0.0f,
		float rot = 0.0f, float rotV = 0.0f,
		float alpha = 1.0f, float life = 1.0f, float lifeV = -1.0f, float damping = 1.0f){
		if (totalFrameAdd > limitFrameAdd) return;
		Particle &p = particles[endIndex];
		Particle &p2 = particles[(endIndex + 1) % size];
		if (p.life > 0.0f || p2.life > 0.0f) return;
		totalFrameAdd++;
		p.pos = acel;
		p.posV = vel;
		p.pos = pos;
		p.scale = scale;
		p.scaleV = scaleV;
		p.rot = rot;
		p.rotV = rotV;
		p.alpha = alpha;
		p.life = life;
		p.lifeV = lifeV;
		p.damping = damping;
		endIndex = (endIndex + 1) % size;
	}

	void draw(){
		Debug::Time time("Particle Effect");

		glMatrixMode(GL_MODELVIEW);
		Mat44 mv;
		glGetFloatv(GL_MODELVIEW_MATRIX, mv);

		mv.SetCol(3, Vec4(0, 0, 0, 1));
		mv = Transpose(mv);

		GLint lastProgram;
		glGetIntegerv(GL_CURRENT_PROGRAM, &lastProgram);

		GLuint program = GetProgramParticleEffect();
		glUseProgram(program);

		glEnable(GL_BLEND);
		glBlendFunc(GL_SRC_ALPHA, GL_ONE);
		glDepthMask(GL_FALSE);
		mesh.enable();

		glActiveTexture(GL_TEXTURE11);
		glBindTexture(GL_TEXTURE_2D, texture.getId());
		
		glVerify(glUniform1i(glGetUniformLocation(program, "tex"), 11));

		for (int i = startIndex; i != endIndex; i = (i + 1) % size){
			Particle &p = particles[i];
			if (p.life <= 0.0f) continue;
			mesh.draw(Vec4(1.0f, 1.0f, 1.0f, p.alpha*p.life),
				TranslationMatrix((Point3)p.pos)*
				mv*RotationMatrix(p.rot, Vec3(0,0,1))*
				RotationMatrix(M_PI*0.5f, Vec3(1,0,0))*
				ScaleMatrix(p.scale)
			);
		}
		glActiveTexture(GL_TEXTURE0);
		mesh.disable();
		glDisable(GL_BLEND);
		glDepthMask(GL_TRUE);

		glUseProgram(lastProgram);

		time.end();
	};


};