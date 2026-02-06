#pragma once

class Texutres {
	GLuint handle;
public:

	Texutres();
	Texutres(std::string img_path);
	~Texutres();

	void bind();
	void unbind();

	void add_data(unsigned char* data, int width, int height);

	GLuint getHandle();
};