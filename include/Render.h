#pragma once

#include <glad/glad.h>
#include <vector>

#include <IRender.h>
#include <stb_truetype.h>
#include <glm/glm.hpp>
#include <string>

#define codePointOfFirstChar  32   // ASCII of ' '(Space)
#define charsToIncludeInFontAtlas  95 // Include 95 charecters

class Font
{

public:



	unsigned int m_atlas;

	stbtt_pack_context ctx;
	stbtt_packedchar packedChars[charsToIncludeInFontAtlas];
	stbtt_aligned_quad alignedQuads[charsToIncludeInFontAtlas];

	Font(IRender2d* r, std::string fileName, int size);

	void getVerticesOfChar(char ch, float size, float* posX, float posy, glm::vec2* vPos, glm::vec2* texCoords);

};

class Shader
{

public:


	GLuint m_program;
	GLuint m_vs;
	GLuint m_fs;

	Shader(std::string vs, std::string fs);
	GLuint loadShader(std::string src, GLuint type);
	void bind();
	void unbind();

	void setProjectionMatrix(float left, float right, float bottom, float top, float zNear, float zFar);

};


struct Vertex
{
	float m_x, m_y;
	float m_u, m_v;
	unsigned char m_r, m_g, m_b, m_a;

	Vertex(float x, float y)
	{
		m_x = x; m_y = y; m_u = x / 500.0f; m_v = y / 700.0f; m_r = 255; m_g = 255; m_b = 255; m_a = 255;
	}

	Vertex(float x, float y, float u, float v)
	{
		m_x = x; m_y = y; m_u = u; m_v = v; m_r = 255; m_g = 255; m_b = 255; m_a = 255;
	}

	Vertex(float x, float y, float u, float v, unsigned char r, unsigned char g, unsigned char b)
	{
		m_x = x; m_y = y; m_u = u; m_v = v; m_r = r; m_g = g; m_b = b; m_a = 255;
	}

	Vertex(float x, float y, unsigned char r, unsigned char g, unsigned char b)
	{
		m_x = x; m_y = y; m_u = x / 500.0f; m_v = y / 700.0f; m_r = r; m_g = g; m_b = b; m_a = 255;
	}

};


struct DrawCmd
{
	GLuint texture;
	GLuint drawMode;
	GLuint first;
	GLuint count;
};


class Render : public IRender2d
{

public:
	Shader* shader;
	GLuint m_vao;
	GLuint m_vbo;
	GLuint m_ibo;
	GLuint m_whiteTexture;
	GLuint m_fontAtlas;
	int m_fontId;
	std::vector<Font> m_fonts;
	std::vector<DrawCmd> cmds;
	std::vector<Vertex> m_vertices;
	std::vector<unsigned int> m_indices;
	int m_posX, m_posY;

	int m_indicesCapacity;
	int m_verticesCapacity;

	unsigned char m_r, m_g, m_b;
	unsigned int lineWidth;

	void initalize(int width, int height);


	void drawTriangle(float x0, float y0, float x1, float y1, float x2, float y2);
	void drawLine(int x0, int y0, int x1, int y2);
	void drawRect(int x, int y, int width, int height);
	void drawString(int x, int y, std::string str);

	unsigned int loadImage(std::string fileName);
	unsigned int loadFont(std::string fileName, int size);

	unsigned int loadImage(unsigned char* pixels, int width, int height, int nComps);

	void drawImage(int id, int x, int y, int width, int height);

	void fillRect(int x, int y, int width, int height);
	void fillCircle(int x, int y, int r);

	void setFont(int fontId);
	void setColor(unsigned char r, unsigned char g, unsigned char b);
	void setLineWidth(int s);
	void setPos(int x, int y);

	void endFrame();

	void deleteBuffers();
	void allocateBuffers(int verticesCount, int indicesCount);
	int getStringLength(std::string str, int length);


private:

	void allocateBuffer(GLuint buffer, GLuint target, GLuint usage, void* data, unsigned int size);
	GLuint loadTexture(std::string fileName);
};