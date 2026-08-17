#include "CollisionMesh.h"
#include "CollisionModel.h"

#define CASE0 (char)0
#define CASE1 (char)1
#define CASE2 (char)2
#define CASE3 (char)3

char linePlaneIntersection(glm::vec3 P1, glm::vec3 norm, glm::vec3 U1, glm::vec3 side, float& t) {
	glm::vec3 U1P1 = P1 - U1;
	
	float tnum = glm::dot(norm, U1P1);
	float tden = glm::dot(norm, side);

	if (tden == 0.0f) {
		return tnum == 0.0f ? CASE0 : CASE1;
	}
	else {
		t = tnum / tden;
		return t >= 0.0f && t <= 1.0f ? CASE2 : CASE3;
	}
}

//research later :RREF
template <int C, int R>
void rref(glm::mat<C, R, float>& m) {
	unsigned int currentRow = 0;
	for (unsigned int c = 0; c < C; c++) {
		unsigned int r = currentRow;
		if (r >= R)
		{
			// no more rows
			break;
		}

		// find nonzero entry
		for (; r < R; r++)
		{
			if (m[c][r] != 0.0f)
			{
				// non-zero value
				break;
			}
		}

		// didn't find a nonzero entry in column
		if (r == R)
		{
			continue;
		}

		// swap with proper row
		if (r != currentRow) {
			for (unsigned int i = 0; i < C; i++) {
				float tmp = m[i][currentRow];
				m[i][currentRow] = m[i][r];
				m[i][r] = tmp;
			}
		}

		// multiply row by 1 / value
		if (m[c][currentRow] != 0.0f) {
			float k = 1 / m[c][currentRow];
			m[c][currentRow] = 1.0f;
			for (unsigned int col = c + 1; col < C; col++)
			{
				m[col][currentRow] *= k;
			}
		}

		// clear out rows above and below
		for (r = 0; r < R; r++)
		{
			if (r == currentRow)
			{
				continue;
			}
			float k = -m[c][r];
			for (unsigned int i = 0; i < C; i++) {

				m[i][r] += k * m[i][currentRow];
			}
		}

		currentRow++;
	}
}

bool Face::collidesWith(Face& face)
{
	glm::vec3 P1 = this->mesh->points[this->i1];
	glm::vec3 P2 = this->mesh->points[this->i2] - P1;
	glm::vec3 P3 = this->mesh->points[this->i3] - P1;

	glm::vec3 lines[3] = {
		P2,
		P3,
		P3 - P2
	};

	glm::vec3 U1 = face.mesh->points[face.i1] - P1;
	glm::vec3 U2 = face.mesh->points[face.i2] - P1;
	glm::vec3 U3 = face.mesh->points[face.i3] - P1;
	glm::vec3 sideOrigins[3] = {
		U1,
		U1,
		U2
	};
	glm::vec3 sides[3]{
		U2 - U1,
		U3 - U1,
		U3 - U2
	};

	P1 = glm::vec3(0.0f);

	float c1, c2, c3;

	for (unsigned int i = 0; i < 3; i++) {
		float t = 0.0f;
		char currentCase = linePlaneIntersection(P1, this->norm, sideOrigins[i], sides[i], t);

		switch (currentCase) {
		case CASE0:
			//line in the plnae,determine the intersection with the 33 bounding lines of this face
			for (int j = 0; j < 3;j++) {
				glm::mat3 m(lines[j], -1.0f * sides[i], sideOrigins[i]);

				rref(m);

				if (m[2][2] != 0.0f) {
					continue;
				}

				c1 = m[0][2];
				c2 = m[1][2];

				if (0.0f <= c1 && c1 <= 1.0f && 0.0f <= c2 && c2 <= 1.0f) {
					return true;
				}
			}
			continue;

		case CASE1:
			//No intersection
			continue;

		case CASE2:
			//intersection in the plane,in range,determine if inside triange

			glm::vec3 intersection = sideOrigins[i] + sides[i] * t;

			glm::mat<4,3, float> m(P2, P3, this->norm, intersection);
			//glm::mat4x3 m(P2, P3, this->norm, intersection);

			rref(m);

			c1 = m[3][0];
			c2 = m[3][1];
			c3 = m[3][2];

			if (c1 >= 0.0f && c2 >= 0.0f && c1 + c2 <= 1.0f) {
				return true;
			}

			continue;

		case CASE3:
			// intersection in the plane, out of range, no collision
			continue;
		}
	}
	return false;
}

CollisionMesh::CollisionMesh(unsigned int noPoints, float* coordinates, unsigned int noFaces, unsigned int* indices)
	: points(noPoints),faces(noFaces){
	for (unsigned int i = 0; i < noPoints;i++) {
		points[i] = { coordinates[i * 3 + 0], coordinates[i * 3 + 1], coordinates[i * 3 + 2] };
	}

	for (unsigned int i = 0; i < noFaces;i++) {
		unsigned int i1 = indices[i * 3 + 0];
		unsigned int i2 = indices[i * 3 + 1];
		unsigned int i3 = indices[i * 3 + 2];

		glm::vec3 A = points[i2] - points[i1];
		glm::vec3 B = points[i3] - points[i1];
		glm::vec3 N = glm::cross(A, B);

		faces[i] = {
			this,
			i1,i2,i3,
			N,
			N
		};
	}
}
