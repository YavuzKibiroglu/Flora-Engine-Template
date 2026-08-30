#include "Text.h"

TextRenderer::TextRenderer() {}

TextRenderer::TextRenderer(int height) : height(height) {}


bool TextRenderer::loadFont(FT_Library& ft, std::string path)
{
	FT_Face fontFace;

	if (FT_New_Face(ft, path.c_str(), 0, &fontFace))
	{
		return false;
	}
	
	//set height and width
	FT_Set_Pixel_Sizes(fontFace, 0, height);

	//load Textures
	glPixelStorei(GL_UNPACK_ALIGNMENT, 1); // disable byte-alignment restriction, 1 byte for each pixel

	for (unsigned char c = 0; c < 128; c++)
	{
		if (FT_Load_Char(fontFace, c, FT_LOAD_RENDER))
		{
			continue;
		}

		// generate texture
		GLuint texture;
		glGenTextures(1, &texture);
		glBindTexture(GL_TEXTURE_2D, texture);
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RED, fontFace->glyph->bitmap.width, fontFace->glyph->bitmap.rows, 0, GL_RED, GL_UNSIGNED_BYTE, fontFace->glyph->bitmap.buffer);

		// set texture parameters
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

		//store character for later use
		Character character = {
			texture,
			glm::ivec2(fontFace->glyph->bitmap.width,fontFace->glyph->bitmap.rows),
			glm::ivec2(fontFace->glyph->bitmap_left,fontFace->glyph->bitmap_top),
			(unsigned int) fontFace->glyph->advance.x
		};

		chars[c] = character;

	}

	FT_Done_Face(fontFace);

	//setup VAO and VBO
	VAO.generate();
	VAO.bind();

	VAO["VBO"] = BufferObject(GL_ARRAY_BUFFER);
	VAO["VBO"].generate();
	VAO["VBO"].bind();

	// 6 vertices, 4 floats per vertex
	VAO["VBO"].setData<GLfloat>(6 * 4, NULL, GL_DYNAMIC_DRAW);
	VAO["VBO"].setAttPointer<GLfloat>(0, 4, GL_FLOAT, 4, 0);

	VAO["VBO"].clear();

	ArrayObject::clear();

	return true;
}

void TextRenderer::render(Shader shader, std::string text, float x, float y, glm::vec2 scale, glm::vec3 color)
{
	shader.use();
	shader.set3Float("textColor", color);

	glActiveTexture(GL_TEXTURE0);

	VAO.bind();

	// iterate through characters
	for (int i = 0, len = text.size(); i < len;i++)
	{
		Character c = chars[text[i]];

		float xPos = x + c.bearing.x * scale.x;
		float yPos = y - (c.size.y - c.bearing.y) * scale.y; //bearing

		float width = c.size.x * scale.x;
		float height = c.size.y * scale.y;


		//new vbo data
		float vertices[6 * 4] = {
		//	x		y		texX texY
			xPos, yPos + height,0.0f, 0.0f,
			xPos, yPos,0.0f, 1.0f,
			xPos + width,yPos,1.0f, 1.0f,

			xPos,yPos + height,	0.0f, 0.0f,
			xPos + width,yPos,1.0f, 1.0f,
			xPos + width,yPos + height,	1.0f, 0.0f
		};

		//setup texture
		glBindTexture(GL_TEXTURE_2D,c.textureId);

		//update vbo data
		VAO["VBO"].bind();
		VAO["VBO"].updateData<GLfloat>(0, 6 * 4, vertices);
		// render quad
		VAO.draw(GL_TRIANGLES, 0, 6);

		// advance cursor
		x += (c.advance >> 6) * scale.x; // why its visible when we divide it by 64 shouldt we multiply it by 64
	}

	ArrayObject::clear();

	glBindTexture(GL_TEXTURE_2D, 0);
}

void TextRenderer::cleanup()
{
	VAO.cleanup();
}
