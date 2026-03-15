class Texture{
public:
	Texture(){};
	TgaImage image;
	GLuint id = -1;
	Texture(char *file){
		TgaLoad(file, image);
	}

	operator GLuint(){ return getId(); }

	GLuint getId(){
		if (id == -1){
			glVerify(glGenTextures(1, &id));
			glVerify(glBindTexture(GL_TEXTURE_2D, id));
			glVerify(glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, image.m_width, image.m_height, 0, GL_RGBA, GL_UNSIGNED_BYTE, image.m_data));
			glVerify(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR));
			glVerify(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR));
		}
		return id;
	}
};