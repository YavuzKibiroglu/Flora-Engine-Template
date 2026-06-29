#ifndef BOUNDS_H
#define BOUNDS_H

#include <glm/glm.hpp>

enum class BoundTypes : unsigned char {
	AABB = 0x00, // Axis-aligned bounding box
	SPHERE = 0x01
};

class BoundingRegion {
public:
	BoundTypes type;

	// sphere values
	glm::vec3 center;
	float radius;

	// bounding box values
	glm::vec3 min;
	glm::vec3 max; 


	/*
		Constructors
	*/

	// initialize with type
	BoundingRegion(BoundTypes type = BoundTypes::AABB);

	// iniatilize as sphere
	BoundingRegion(glm::vec3 center, float radius);

	// iniatilize as AABB
	BoundingRegion(glm::vec3 min, glm::vec3 max);


	/*
	*	Calculating values for the region
	*/

	//center
	glm::vec3 calculateCenter();

	// calculate dimensions
	glm::vec3 calculateDimensions();

	/*
	* testing methods
	*/

	// determine if point inside
	bool containsPoint(glm::vec3 pt);

	// determine if region inside
	bool containsRegion(BoundingRegion br);

	//determine if region intersects , partial containment
	bool intersectsWith(BoundingRegion br);



	bool operator==(BoundingRegion br);

};

#endif // !BOUNDS_H
