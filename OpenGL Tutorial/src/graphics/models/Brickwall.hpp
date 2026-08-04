#ifndef BRICKWALL_HPP
#define BRICKWALL_HPP

#include "Plane.hpp"

class Brickwall : public Plane {
public:
	void init() {
		std::vector<Texture> textures = {Texture("resources/textures/Wall","brickwall_diffuse.jpg",aiTextureType_DIFFUSE),
										Texture("resources/textures/Wall","brickwall_normal.jpg",aiTextureType_NORMALS),
										Texture("resources/textures/Wall","brickwall_specullar.jpg",aiTextureType_SPECULAR)};

		for (Texture t : textures) {
			t.load();
		}

		Plane::init(textures);
	}

};

#endif // !BRICKWALL_HPP
