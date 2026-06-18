// GLM
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <vector>

struct BezierPoint
{
    float x = 0.0f, y = 0.0f, z = 0.0f;
    float scaleFactor = 1.0f;
    float sizeX = 1.0f, sizeY = 1.0f, sizeZ = 1.0f;
    float rotateX = 0.0f, rotateY = 0.0f, rotateZ = 0.0f;

};