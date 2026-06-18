// Generate basic triangles for the scene
// GLAD
#include <glad/glad.h>

// GLFW
#include <GLFW/glfw3.h>

// GLM
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <string>
#include <vector>

struct DefaultStateObject
{
    // tipos de objetos que pode ser usado 
    
    // 1 Obj 3d
    // 2 Quadrado 2d com textura
    // 3 Cubo 3d com textura
    enum MeshType
    {
        ObjMesh,
        TexturedSquareMesh,
        TexturedBoxMesh
    };

    int id;
    float x = 0.0f, y = 0.0f, z = 0.0f;
    float angleX = 0.0f, angleY = 0.0f, angleZ = 0.0f;
    float scaleFactor = 1.0f;    
    glm::vec3 size = glm::vec3(1.0f);
    glm::mat4 model;
    std::string modelPath;
    std::string texturePath;
    MeshType meshType = ObjMesh;
    float importScale = 0.01f;
    
    // Animacao
    std::vector<BezierPoint> path;
    int pathIndex = 0;
    float pathSpeed = 1.0f;
    bool pathFollow = false;
    bool pathLoop = true;
    
    GLuint VAO = 0;
    int nVertices = 0;
    GLuint textureId = 0;

    glm::vec3 Ka = glm::vec3(0.1f);
    glm::vec3 Kd = glm::vec3(1.0f);
    glm::vec3 Ks = glm::vec3(0.1f);

    // extras pro .mtl que eu usei
    // q - brilho
    float shininess = 32.0f;
    // Ni - refracao 
    float opticalDensity = 1.0f;

    // PRa desligar e pra quem nao usa
    bool useTexture = false;


    // init pra obj
    static DefaultStateObject FromObj(const std::string &path)
    {
        DefaultStateObject object;
        object.meshType = ObjMesh;
        object.modelPath = path;
        object.importScale = 0.01f;
        return object;
    }

    // init pra quadrado 2d
    static DefaultStateObject TexturedSquare(const std::string &path)
    {
        DefaultStateObject object;
        object.meshType = TexturedSquareMesh;
        object.texturePath = path;
        object.importScale = 1.0f;
        object.useTexture = true;
        return object;
    }

    // init pra quadrado 2d mas passando o tamanho
    static DefaultStateObject TexturedRectangle(const std::string &path, float width, float height)
    {
        DefaultStateObject object = TexturedSquare(path);
        object.size = glm::vec3(width, height, 1.0f);
        return object;
    }

    // init de um cubo com textura (predios)
    static DefaultStateObject TexturedBox(const std::string &path, float width, float height, float depth)
    {
        DefaultStateObject object = TexturedSquare(path);
        object.meshType = TexturedBoxMesh;
        object.size = glm::vec3(width, height, depth);
        return object;
    }
};
