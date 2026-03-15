

class Texture3D
{
public:
	uint32_t* data = NULL;
	GLuint id = -1;
	int width;
	int height;
	int depth;
	Texture3D(){}
	Texture3D(char *dir, int start, int end, char *format = "%s/%d.tga"){
		depth = (end - start + 1);
		char file[50];
		TgaImage image;
		for (int i = start; i <= end; i++){
			sprintf(file, format, dir, i);
			TgaLoad(file, image);

			if (!data){
				width = image.m_width;
				height = image.m_height;
				print(width*height*depth);
				data = new uint32_t[width*height*depth];
			}
			
			memcpy(&data[(i - start)*width*height], image.m_data, width*height*sizeof(uint32_t));
			TgaFree(image);

		}
	}

	Texture3D(char *dir, int start, int end, int CropX, int CropY, int width, int height, char *format = "%s/%d.tga"){
		depth = (end - start + 1);
		char file[50];
		TgaImage image;
		TgaImage imageCrop;
		for (int i = start; i <= end; i++){
			sprintf(file, format, dir, i);
			TgaLoad(file, image);

			if (!data){
				width = image.m_width;
				height = image.m_height;
				print(width*height*depth);
				data = new uint32_t[width*height*depth];
			}
			CropImage(&image, &imageCrop, CropX, CropY, width, height);
			memcpy(&data[(i - start)*width*height], imageCrop.m_data, width*height*sizeof(uint32_t));
			TgaFree(image);
			TgaFree(imageCrop);

		}
	}

	uint32_t SampleClamp(float x, float y, float z) const
	{
		int tx = x * width;
		int ty = y * height;
		int tz = z * depth;

		uint32_t ix = min(max(0, tx), int(width - 1));
		uint32_t iy = min(max(0, ty), int(height - 1));
		uint32_t iz = min(max(0, tz), int(depth - 1));
		return data[iz*width*height + iy*width + ix];
	}

	GLuint getId(){
		if (id == -1){
			glVerify(glActiveTexture(GL_TEXTURE10));
			glVerify(glGenTextures(1, &id));
			glVerify(glBindTexture(GL_TEXTURE_3D, id));
			glVerify(glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_MAG_FILTER, GL_LINEAR));
			glVerify(glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_MIN_FILTER, GL_LINEAR));
			glVerify(glTexImage3D(GL_TEXTURE_3D, 0, GL_RGBA, width, height, depth, 0, GL_RGBA, GL_UNSIGNED_BYTE, data));
		}
		return id;
	}



};
