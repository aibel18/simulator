class BufferMesh
{
public:
	GLuint vertexBuffer;
	GLuint normalBuffer;
	GLuint elementBuffer;
	GLuint uvBuffer;
	Mesh *m;
	BufferMesh(){}
	BufferMesh(Mesh *m){

		this->m = m;

		glVerify(glGenBuffers(1, &vertexBuffer));
		glVerify(glBindBuffer(GL_ARRAY_BUFFER, vertexBuffer));
		glVerify(glBufferData(GL_ARRAY_BUFFER, m->m_positions.size() * sizeof(Vec3), &m->m_positions[0], GL_STATIC_DRAW));

		glVerify(glGenBuffers(1, &normalBuffer));
		glVerify(glBindBuffer(GL_ARRAY_BUFFER, normalBuffer));
		glVerify(glBufferData(GL_ARRAY_BUFFER, m->m_normals.size() * sizeof(Vec3), &m->m_normals[0], GL_STATIC_DRAW));

		if (m->m_texcoords[0].size()){
			glVerify(glGenBuffers(1, &uvBuffer));
			glVerify(glBindBuffer(GL_ARRAY_BUFFER, uvBuffer));
			glVerify(glBufferData(GL_ARRAY_BUFFER, m->m_texcoords[0].size() * sizeof(Vec2), &m->m_texcoords[0][0], GL_STATIC_DRAW));
		}

		glVerify(glGenBuffers(1, &elementBuffer));
		glVerify(glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, elementBuffer));
		glVerify(glBufferData(GL_ELEMENT_ARRAY_BUFFER, m->m_indices.size() * sizeof(unsigned int), &m->m_indices[0], GL_STATIC_DRAW));
		glVerify(glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0));

		

	}

	void enable(){
		glVerify(glEnableVertexAttribArray(0));
		glVerify(glBindBuffer(GL_ARRAY_BUFFER, vertexBuffer));
		glVerify(glVertexAttribPointer(
			0,                  // attribute
			3,                  // size
			GL_FLOAT,           // type
			GL_FALSE,           // normalized?
			0,                  // stride
			(void*)0            // array buffer offset
			));
		glVerify(glEnableVertexAttribArray(2));
		glVerify(glBindBuffer(GL_ARRAY_BUFFER, normalBuffer));
		glVerify(glVertexAttribPointer(
			2,                                // attribute
			3,                                // size
			GL_FLOAT,                         // type
			GL_FALSE,                         // normalized?
			0,                                // stride
			(void*)0                          // array buffer offset
			));
		if (m->m_texcoords[0].size()){
			glVerify(glEnableVertexAttribArray(8));
			glVerify(glBindBuffer(GL_ARRAY_BUFFER, uvBuffer));
			glVerify(glVertexAttribPointer(
				8,                                // attribute
				2,                                // size
				GL_FLOAT,                         // type
				GL_FALSE,                         // normalized?
				0,                                // stride
				(void*)0                          // array buffer offset
				));
		}
		glVerify(glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, elementBuffer));
	}
	void bindAndDraw(Vec3 color, Mat44 transform = Mat44::kIdentity){
		enable();
		draw(Vec4(color, 1.0f), transform);
		disable();
	}
	void draw(Vec3 color, Mat44 transform = Mat44::kIdentity){
		draw(Vec4(color, 1.0f), transform);
	}
	void draw(Vec4 color, Mat44 transform = Mat44::kIdentity){

		GLint program;
		glGetIntegerv(GL_CURRENT_PROGRAM, &program);
		//if (s_diffuseProgram == GLuint(-1)) return;

		glVerify(glColor4fv(color));
		glVerify(glSecondaryColor3fv(color));
		//glVerify(glUseProgram(s_diffuseProgram));
		glVerify(glUniformMatrix4fv(glGetUniformLocation(program, "objectTransform"), 1, GL_FALSE, &transform[0]));
		
		glVerify(glDrawElements(
			GL_TRIANGLES,      // mode
			m->m_indices.size(),    // count
			GL_UNSIGNED_INT,   // type
			(void*)0           // element array buffer offset
			));

	}

	void disable(){
		GLint program;
		glGetIntegerv(GL_CURRENT_PROGRAM, &program);
		glVerify(glUniformMatrix4fv(glGetUniformLocation(program, "objectTransform"), 1, GL_FALSE, &Mat44::kIdentity[0]));
		glVerify(glDisableVertexAttribArray(0));
		glVerify(glDisableVertexAttribArray(2));
		if (m->m_texcoords[0].size()) glDisableVertexAttribArray(8);
		glVerify(glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0));

	}

	~BufferMesh(){
		/*glVerify(glDeleteBuffers(1, &vertexBuffer));
		glVerify(glDeleteBuffers(1, &normalBuffer));
		glVerify(glDeleteBuffers(1, &elementBuffer));*/
	}
};
