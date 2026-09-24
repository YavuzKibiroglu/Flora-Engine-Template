#ifndef TEXT_H
#define TEXT_H


#include <ft2build.h>
#include FT_FREETYPE_H

#include <glm/glm.hpp>

#include <string>
#include <map>

#include "VertexMemory.hpp"
#include "Shader.hpp"

typedef struct Character {
	unsigned int textureId; // texture id for character
	glm::ivec2 size; // size of character
	glm::ivec2 bearing; // offset from baseline to left/top of character
	unsigned int advance; // offset to next character (1/64th pixel)
} Character;

class TextRenderer {
public:
	TextRenderer();
	TextRenderer(int height);

	bool loadFont(FT_Library& ft, std::string  path);

	void render(Shader shader, std::string text, float x, float y, glm::vec2 scale, glm::vec3 color);

	void cleanup();

private:
	int height;

	std::map<char, Character> chars;

	ArrayObject VAO;
};


#endif // !TEXT_H
