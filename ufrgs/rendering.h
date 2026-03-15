static GLuint GetProgramParticleEffect(){
	static GLuint id = -1;
	if (id == GLuint(-1)) id = CompileProgram(vertexShaderParticle, fragmentShaderParticle);
	return id;
}

void EnableCustomSpecular(float p, float f, float s = 1.0f){

	GLint program;
	glGetIntegerv(GL_CURRENT_PROGRAM, &program);
	glVerify(glUniform1i(glGetUniformLocation(program, "customSpecular"), 1));
	glVerify(glUniform1f(glGetUniformLocation(program, "specularP"), p));
	glVerify(glUniform1f(glGetUniformLocation(program, "specularF"), f));
	glVerify(glUniform1f(glGetUniformLocation(program, "specularS"), s));

}

void DisableCustomSpecular(){
	GLint program;
	glGetIntegerv(GL_CURRENT_PROGRAM, &program);
	glVerify(glUniform1i(glGetUniformLocation(program, "customSpecular"), 0));
}


void DrawTextureMesh(const Mesh* m, Vec3 color, GLuint textureId)
{
	if (m)
	{
		glActiveTexture(GL_TEXTURE11);
		glBindTexture(GL_TEXTURE_2D, textureId);

		GLint program;
		glGetIntegerv(GL_CURRENT_PROGRAM, &program);

		glVerify(glUniform1i(glGetUniformLocation(program, "tex"), 11));
		glVerify(glUniform1i(glGetUniformLocation(program, "texture"), 1));
		glVerify(glUniform1i(glGetUniformLocation(program, "mode"), 2));


		glVerify(glColor3fv(color));
		glVerify(glSecondaryColor3fv(color));

		glVerify(glBindBuffer(GL_ARRAY_BUFFER, 0));
		glVerify(glEnableClientState(GL_NORMAL_ARRAY));
		glVerify(glEnableClientState(GL_VERTEX_ARRAY));
		glVerify(glEnableClientState(GL_TEXTURE_COORD_ARRAY));

		glVerify(glNormalPointer(GL_FLOAT, sizeof(float) * 3, &m->m_normals[0]));
		glVerify(glVertexPointer(3, GL_FLOAT, sizeof(float) * 3, &m->m_positions[0]));
		glVerify(glTexCoordPointer(2, GL_FLOAT, sizeof(float) * 2, &m->m_texcoords[0][0]));

		if (m->m_colours.size())
		{
			glVerify(glEnableClientState(GL_COLOR_ARRAY));
			glVerify(glColorPointer(4, GL_FLOAT, 0, &m->m_colours[0]));
		}


		glVerify(glDrawElements(GL_TRIANGLES, m->GetNumFaces() * 3, GL_UNSIGNED_INT, &m->m_indices[0]));




		glVerify(glDisableClientState(GL_VERTEX_ARRAY));
		glVerify(glDisableClientState(GL_NORMAL_ARRAY));
		glVerify(glDisableClientState(GL_TEXTURE_COORD_ARRAY));

		if (m->m_colours.size())
			glVerify(glDisableClientState(GL_COLOR_ARRAY));

		glVerify(glUniform1i(glGetUniformLocation(program, "texture"), 0));
		glVerify(glUniform1i(glGetUniformLocation(program, "mode"), 0));
		glActiveTexture(GL_TEXTURE0);

	}
}

void Draw3DTextureMesh(const Mesh* m, Vec3 color, GLuint textureId)
{
	if (m)
	{
		glActiveTexture(GL_TEXTURE10);
		glBindTexture(GL_TEXTURE_3D, textureId);

		GLint program;
		glGetIntegerv(GL_CURRENT_PROGRAM, &program);

		glVerify(glUniform1i(glGetUniformLocation(program, "tex3D"), 10));
		glVerify(glUniform1i(glGetUniformLocation(program, "texture"),2));
		glVerify(glUniform1i(glGetUniformLocation(program, "mode"), 3));


		glVerify(glColor3fv(color));
		glVerify(glSecondaryColor3fv(color));

		glVerify(glBindBuffer(GL_ARRAY_BUFFER, 0));
		glVerify(glEnableClientState(GL_NORMAL_ARRAY));
		glVerify(glEnableClientState(GL_VERTEX_ARRAY));
		glVerify(glEnableClientState(GL_TEXTURE_COORD_ARRAY));

		glVerify(glNormalPointer(GL_FLOAT, sizeof(float) * 3, &m->m_normals[0]));
		glVerify(glVertexPointer(3, GL_FLOAT, sizeof(float) * 3, &m->m_positions[0]));
		glVerify(glTexCoordPointer(3, GL_FLOAT, sizeof(float) * 3, &m->m_tex3Dcoords[0]));

		if (m->m_colours.size())
		{
			glVerify(glEnableClientState(GL_COLOR_ARRAY));
			glVerify(glColorPointer(4, GL_FLOAT, 0, &m->m_colours[0]));
		}


		glVerify(glDrawElements(GL_TRIANGLES, m->GetNumFaces() * 3, GL_UNSIGNED_INT, &m->m_indices[0]));


		glVerify(glDisableClientState(GL_VERTEX_ARRAY));
		glVerify(glDisableClientState(GL_NORMAL_ARRAY));
		glVerify(glDisableClientState(GL_TEXTURE_COORD_ARRAY));

		if (m->m_colours.size())
			glVerify(glDisableClientState(GL_COLOR_ARRAY));

		glVerify(glUniform1i(glGetUniformLocation(program, "texture"), 0));
		glVerify(glUniform1i(glGetUniformLocation(program, "mode"), 0));
		glActiveTexture(GL_TEXTURE0);

	}
}

void DrawMesh(GLvoid *V, GLvoid *N, GLsizei nF, GLvoid *F, Vec3 color)
{
	glVerify(glColor3fv(color));
	glVerify(glSecondaryColor3fv(color));

	glVerify(glBindBuffer(GL_ARRAY_BUFFER, 0));
	glVerify(glEnableClientState(GL_NORMAL_ARRAY));
	glVerify(glEnableClientState(GL_VERTEX_ARRAY));

	glVerify(glNormalPointer(GL_FLOAT, sizeof(float) * 3, N));
	glVerify(glVertexPointer(3, GL_FLOAT, sizeof(float) * 3, V));

	/*if (m->m_colours.size())
	{
		glVerify(glEnableClientState(GL_COLOR_ARRAY));
		glVerify(glColorPointer(4, GL_FLOAT, 0, &m->m_colours[0]));
	}*/

	glVerify(glDrawElements(GL_TRIANGLES, nF, GL_UNSIGNED_INT, F));

	glVerify(glDisableClientState(GL_VERTEX_ARRAY));
	glVerify(glDisableClientState(GL_NORMAL_ARRAY));

	/*if (m->m_colours.size())
		glVerify(glDisableClientState(GL_COLOR_ARRAY));*/
}



Mesh *tmpFlatMesh = NULL;
void DrawFlatMesh(const Mesh* m, Vec3 color)
{

	if (!tmpFlatMesh) tmpFlatMesh = new Mesh();
	Mesh *tmp = tmpFlatMesh;
	if (m)
	{
		tmp->m_indices.clear();
		tmp->m_positions.clear();
		tmp->m_normals.clear();

		for (int i = 0; i < m->m_indices.size() / 3; i++){
			tmp->m_positions.push_back(m->m_positions[m->m_indices[i * 3 + 0]]);
			tmp->m_positions.push_back(m->m_positions[m->m_indices[i * 3 + 1]]);
			tmp->m_positions.push_back(m->m_positions[m->m_indices[i * 3 + 2]]);

			tmp->m_indices.push_back(i * 3 + 0);
			tmp->m_indices.push_back(i * 3 + 1);
			tmp->m_indices.push_back(i * 3 + 2);

			Vec3 normal = TriangleNormal((Vec3)tmp->m_positions[i * 3 + 0], (Vec3)tmp->m_positions[i * 3 + 1], (Vec3)tmp->m_positions[i * 3 + 2]);

			tmp->m_normals.push_back(normal);
			tmp->m_normals.push_back(normal);
			tmp->m_normals.push_back(normal);
		}
		m = tmp;

		glVerify(glColor3fv(color));
		glVerify(glSecondaryColor3fv(color));

		glVerify(glBindBuffer(GL_ARRAY_BUFFER, 0));
		glVerify(glEnableClientState(GL_NORMAL_ARRAY));
		glVerify(glEnableClientState(GL_VERTEX_ARRAY));

		glVerify(glNormalPointer(GL_FLOAT, sizeof(float) * 3, &m->m_normals[0]));
		glVerify(glVertexPointer(3, GL_FLOAT, sizeof(float) * 3, &m->m_positions[0]));

		if (m->m_colours.size())
		{
			glVerify(glEnableClientState(GL_COLOR_ARRAY));
			glVerify(glColorPointer(4, GL_FLOAT, 0, &m->m_colours[0]));
		}

		glVerify(glDrawElements(GL_TRIANGLES, m->GetNumFaces() * 3, GL_UNSIGNED_INT, &m->m_indices[0]));

		glVerify(glDisableClientState(GL_VERTEX_ARRAY));
		glVerify(glDisableClientState(GL_NORMAL_ARRAY));

		if (m->m_colours.size())
			glVerify(glDisableClientState(GL_COLOR_ARRAY));
	}
}
