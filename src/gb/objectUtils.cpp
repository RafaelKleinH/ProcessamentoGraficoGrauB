#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <assert.h>
#include <vector>
#include <unordered_map>

using namespace std;

// GLAD
#include <glad/glad.h>

// GLFW
#include <GLFW/glfw3.h>

// GLM
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

// carrega textura msm de sempre
GLuint loadTexture(string path, int &width, int &height)
{
    GLuint texID;
    glGenTextures(1, &texID);
    glBindTexture(GL_TEXTURE_2D, texID);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    int nChannels;

    unsigned char *data = stbi_load(path.c_str(), &width, &height, &nChannels, 0);

    if (data)
    {
        GLenum format = GL_RGB;
        if (nChannels == 1)
            format = GL_RED;
        else if (nChannels == 4)
            format = GL_RGBA;

        glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
        glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
        glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
        glGenerateMipmap(GL_TEXTURE_2D);
    }
    else
    {
        std::cout << "Failed to load texture " << path << std::endl;

        // se deu erro limpa a textura criada e retorna 0 pra nao tentar usar
        glDeleteTextures(1, &texID);
        texID = 0;
    }

    stbi_image_free(data);

    glBindTexture(GL_TEXTURE_2D, 0);

    return texID;
}

// Cria um quadrado, copiado dos primeiros trabalhos
GLuint createTexturedSquare(int &numVertices)
{
    float vertices[] = {
        // Posicao              // Cor             // Textura   // Normal
        -0.5f,  0.5f, 0.0f,     1.0f, 1.0f, 1.0f,  0.0f, 1.0f,  0.0f, 0.0f, 1.0f,
        -0.5f, -0.5f, 0.0f,     1.0f, 1.0f, 1.0f,  0.0f, 0.0f,  0.0f, 0.0f, 1.0f,
         0.5f, -0.5f, 0.0f,     1.0f, 1.0f, 1.0f,  1.0f, 0.0f,  0.0f, 0.0f, 1.0f,

        -0.5f,  0.5f, 0.0f,     1.0f, 1.0f, 1.0f,  0.0f, 1.0f,  0.0f, 0.0f, 1.0f,
         0.5f, -0.5f, 0.0f,     1.0f, 1.0f, 1.0f,  1.0f, 0.0f,  0.0f, 0.0f, 1.0f,
         0.5f,  0.5f, 0.0f,     1.0f, 1.0f, 1.0f,  1.0f, 1.0f,  0.0f, 0.0f, 1.0f
    };

    GLuint VAO, VBO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    const int stride = 11 * sizeof(GLfloat);

    // Atributo 0: posicao, le os 3 primeiros floats de cada vertice.
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride, (GLvoid *)0);
    glEnableVertexAttribArray(0);

    // Atributo 1: cor do vertice, comeca depois da posicao (3 floats).
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, stride, (GLvoid *)(3 * sizeof(GLfloat)));
    glEnableVertexAttribArray(1);

    // Atributo 2: coordenada de textura, comeca depois da posicao + cor (6 floats).
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, stride, (GLvoid *)(6 * sizeof(GLfloat)));
    glEnableVertexAttribArray(2);

    // Atributo 3: normal, comeca depois da posicao + cor + textura (8 floats).
    glVertexAttribPointer(3, 3, GL_FLOAT, GL_FALSE, stride, (GLvoid *)(8 * sizeof(GLfloat)));
    glEnableVertexAttribArray(3);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    numVertices = 6;
    return VAO;
}

// cria um cubo, copiado dos trabalhos m3 
GLuint createTexturedBox(int &numVertices)
{
    float vertices[] = {
        // Posicao              // Cor             // Textura   // Normal
        // Frente
        -0.5f,  0.5f,  0.5f,    1.0f, 1.0f, 1.0f,  0.0f, 1.0f,  0.0f, 0.0f, 1.0f,
        -0.5f, -0.5f,  0.5f,    1.0f, 1.0f, 1.0f,  0.0f, 0.0f,  0.0f, 0.0f, 1.0f,
         0.5f, -0.5f,  0.5f,    1.0f, 1.0f, 1.0f,  1.0f, 0.0f,  0.0f, 0.0f, 1.0f,
        -0.5f,  0.5f,  0.5f,    1.0f, 1.0f, 1.0f,  0.0f, 1.0f,  0.0f, 0.0f, 1.0f,
         0.5f, -0.5f,  0.5f,    1.0f, 1.0f, 1.0f,  1.0f, 0.0f,  0.0f, 0.0f, 1.0f,
         0.5f,  0.5f,  0.5f,    1.0f, 1.0f, 1.0f,  1.0f, 1.0f,  0.0f, 0.0f, 1.0f,

        // Tras
         0.5f,  0.5f, -0.5f,    1.0f, 1.0f, 1.0f,  0.0f, 1.0f,  0.0f, 0.0f, -1.0f,
         0.5f, -0.5f, -0.5f,    1.0f, 1.0f, 1.0f,  0.0f, 0.0f,  0.0f, 0.0f, -1.0f,
        -0.5f, -0.5f, -0.5f,    1.0f, 1.0f, 1.0f,  1.0f, 0.0f,  0.0f, 0.0f, -1.0f,
         0.5f,  0.5f, -0.5f,    1.0f, 1.0f, 1.0f,  0.0f, 1.0f,  0.0f, 0.0f, -1.0f,
        -0.5f, -0.5f, -0.5f,    1.0f, 1.0f, 1.0f,  1.0f, 0.0f,  0.0f, 0.0f, -1.0f,
        -0.5f,  0.5f, -0.5f,    1.0f, 1.0f, 1.0f,  1.0f, 1.0f,  0.0f, 0.0f, -1.0f,

        // Esquerda
        -0.5f,  0.5f, -0.5f,    1.0f, 1.0f, 1.0f,  0.0f, 1.0f, -1.0f, 0.0f, 0.0f,
        -0.5f, -0.5f, -0.5f,    1.0f, 1.0f, 1.0f,  0.0f, 0.0f, -1.0f, 0.0f, 0.0f,
        -0.5f, -0.5f,  0.5f,    1.0f, 1.0f, 1.0f,  1.0f, 0.0f, -1.0f, 0.0f, 0.0f,
        -0.5f,  0.5f, -0.5f,    1.0f, 1.0f, 1.0f,  0.0f, 1.0f, -1.0f, 0.0f, 0.0f,
        -0.5f, -0.5f,  0.5f,    1.0f, 1.0f, 1.0f,  1.0f, 0.0f, -1.0f, 0.0f, 0.0f,
        -0.5f,  0.5f,  0.5f,    1.0f, 1.0f, 1.0f,  1.0f, 1.0f, -1.0f, 0.0f, 0.0f,

        // Direita
         0.5f,  0.5f,  0.5f,    1.0f, 1.0f, 1.0f,  0.0f, 1.0f,  1.0f, 0.0f, 0.0f,
         0.5f, -0.5f,  0.5f,    1.0f, 1.0f, 1.0f,  0.0f, 0.0f,  1.0f, 0.0f, 0.0f,
         0.5f, -0.5f, -0.5f,    1.0f, 1.0f, 1.0f,  1.0f, 0.0f,  1.0f, 0.0f, 0.0f,
         0.5f,  0.5f,  0.5f,    1.0f, 1.0f, 1.0f,  0.0f, 1.0f,  1.0f, 0.0f, 0.0f,
         0.5f, -0.5f, -0.5f,    1.0f, 1.0f, 1.0f,  1.0f, 0.0f,  1.0f, 0.0f, 0.0f,
         0.5f,  0.5f, -0.5f,    1.0f, 1.0f, 1.0f,  1.0f, 1.0f,  1.0f, 0.0f, 0.0f,

        // Cima
        -0.5f,  0.5f, -0.5f,    1.0f, 1.0f, 1.0f,  0.0f, 1.0f,  0.0f, 1.0f, 0.0f,
        -0.5f,  0.5f,  0.5f,    1.0f, 1.0f, 1.0f,  0.0f, 0.0f,  0.0f, 1.0f, 0.0f,
         0.5f,  0.5f,  0.5f,    1.0f, 1.0f, 1.0f,  1.0f, 0.0f,  0.0f, 1.0f, 0.0f,
        -0.5f,  0.5f, -0.5f,    1.0f, 1.0f, 1.0f,  0.0f, 1.0f,  0.0f, 1.0f, 0.0f,
         0.5f,  0.5f,  0.5f,    1.0f, 1.0f, 1.0f,  1.0f, 0.0f,  0.0f, 1.0f, 0.0f,
         0.5f,  0.5f, -0.5f,    1.0f, 1.0f, 1.0f,  1.0f, 1.0f,  0.0f, 1.0f, 0.0f,

        // Baixo
        -0.5f, -0.5f,  0.5f,    1.0f, 1.0f, 1.0f,  0.0f, 1.0f,  0.0f, -1.0f, 0.0f,
        -0.5f, -0.5f, -0.5f,    1.0f, 1.0f, 1.0f,  0.0f, 0.0f,  0.0f, -1.0f, 0.0f,
         0.5f, -0.5f, -0.5f,    1.0f, 1.0f, 1.0f,  1.0f, 0.0f,  0.0f, -1.0f, 0.0f,
        -0.5f, -0.5f,  0.5f,    1.0f, 1.0f, 1.0f,  0.0f, 1.0f,  0.0f, -1.0f, 0.0f,
         0.5f, -0.5f, -0.5f,    1.0f, 1.0f, 1.0f,  1.0f, 0.0f,  0.0f, -1.0f, 0.0f,
         0.5f, -0.5f,  0.5f,    1.0f, 1.0f, 1.0f,  1.0f, 1.0f,  0.0f, -1.0f, 0.0f
    };

    GLuint VAO, VBO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    const int stride = 11 * sizeof(GLfloat);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride, (GLvoid *)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, stride, (GLvoid *)(3 * sizeof(GLfloat)));
    glEnableVertexAttribArray(1);

    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, stride, (GLvoid *)(6 * sizeof(GLfloat)));
    glEnableVertexAttribArray(2);

    glVertexAttribPointer(3, 3, GL_FLOAT, GL_FALSE, stride, (GLvoid *)(8 * sizeof(GLfloat)));
    glEnableVertexAttribArray(3);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    numVertices = 36;
    return VAO;
}

int setupShader(GLchar *vertexShaderSource, GLchar *fragmentShaderSource)
{
    GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
    glCompileShader(vertexShader);

    GLint success;
    GLchar infoLog[512];
    glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        glGetShaderInfoLog(vertexShader, 512, NULL, infoLog);
        std::cout << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n"
                  << infoLog << std::endl;
    }

    GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
    glCompileShader(fragmentShader);

    glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        glGetShaderInfoLog(fragmentShader, 512, NULL, infoLog);
        std::cout << "ERROR::SHADER::FRAGMENT::COMPILATION_FAILED\n"
                  << infoLog << std::endl;
    }

    GLuint shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);

    glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);
    if (!success)
    {
        glGetProgramInfoLog(shaderProgram, 512, NULL, infoLog);
        std::cout << "ERROR::SHADER::PROGRAM::LINKING_FAILED\n"
                  << infoLog << std::endl;
    }
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    return shaderProgram;
}

// pega as cores difusas antes pq o obj pode trocar de material com usemtl
// mas no fim ainda vai tudo pro mesmo VAO
std::unordered_map<std::string, glm::vec3> loadMaterialDiffuseColors(
    const std::string &directory,
    const std::string &mtlFilename)
{
    std::unordered_map<std::string, glm::vec3> colors;
    std::ifstream file(directory + "/" + mtlFilename);

    // se nao achar o mtl volta vazio e usa branco mesmo
    if (!file.is_open())
        return colors;

    std::string currentMaterial;
    std::string line;
    while (std::getline(file, line))
    {
        std::istringstream lineStream(line);
        std::string command;
        lineStream >> command;

        // guarda qual material esta sendo lido agora
        if (command == "newmtl")
        {
            lineStream >> currentMaterial;
        }
        // Kd é a cor difusa/base do material
        else if (command == "Kd" && !currentMaterial.empty())
        {
            glm::vec3 diffuseColor(1.0f);
            if (lineStream >> diffuseColor.r >> diffuseColor.g >> diffuseColor.b)
                colors[currentMaterial] = diffuseColor;
        }
    }

    return colors;
}

static std::string readObjLineValue(FILE *file)
{
    char buffer[512];
    if (fgets(buffer, sizeof(buffer), file) == NULL)
        return "";

    std::istringstream lineStream(buffer);
    std::string value;
    lineStream >> value;
    return value;
}

int loadObj(const char *path, int &numVertices, glm::vec3 &Ka, glm::vec3 &Kd, glm::vec3 &Ks, float &q, glm::vec3 &Tf, float &Ni, std::string &diffuseMapPath)
{
    std::vector<unsigned int> vertexIndices, uvIndices, normalIndices;
    std::vector<glm::vec3> materialColors;
    std::vector<glm::vec3> temp_vertices;
    std::vector<glm::vec2> temp_uvs;
    std::vector<glm::vec3> temp_normals;
    std::vector<unsigned int> indices;

    std::vector<float> out_data;

    std::string pathStr(path);
    std::string directory = pathStr.substr(0, pathStr.find_last_of("/\\"));
    std::string filename = pathStr.substr(pathStr.find_last_of("/\\") + 1);

    FILE *file = fopen(path, "r");
    if (file == NULL)
    {
        return -1; // Erro: arquivo não encontrado
    }

    std::string mtlFilename;
    std::string activeMaterial;

    // adiciona branco se nao tem cor
    glm::vec3 activeMaterialColor(1.0f);
    std::unordered_map<std::string, glm::vec3> diffuseColors;

    while (1)
    {
        char lineHeader[128];
        int res = fscanf(file, "%s", lineHeader);
        if (res == EOF)
        {
            break; // Fim do arquivo
        }

        if (strcmp(lineHeader, "mtllib") == 0)
        {
            mtlFilename = readObjLineValue(file);
            // difusa pra base // ps.: nao sei se chegou a funcionar
            if (!mtlFilename.empty())
                diffuseColors = loadMaterialDiffuseColors(directory, mtlFilename);
        }
        else if (strcmp(lineHeader, "usemtl") == 0)
        {
            activeMaterial = readObjLineValue(file);
            // se nao achar coloca cor
            const auto material = diffuseColors.find(activeMaterial);
            activeMaterialColor = material != diffuseColors.end()
                                      ? material->second
                                      : glm::vec3(1.0f);
        }


        else if (strcmp(lineHeader, "v") == 0)
        {
            glm::vec3 vertex;
            fscanf(file, "%f %f %f\n", &vertex.x, &vertex.y, &vertex.z);
            temp_vertices.push_back(vertex);
        }
        else if (strcmp(lineHeader, "vt") == 0)
        {
            glm::vec2 uv;
            fscanf(file, "%f %f\n", &uv.x, &uv.y);
            uv.y = 1.0f - uv.y;
            temp_uvs.push_back(uv);
        }
        else if (strcmp(lineHeader, "vn") == 0)
        {
            glm::vec3 normal;
            fscanf(file, "%f %f %f\n", &normal.x, &normal.y, &normal.z);
            temp_normals.push_back(normal);
        }
        else if (strcmp(lineHeader, "f") == 0)
        {
            std::string vertex1, vertex2, vertex3;
            unsigned int vertexIndex[3], uvIndex[3], normalIndex[3];
            int matches = fscanf(file, "%u/%u/%u %u/%u/%u %u/%u/%u", &vertexIndex[0], &uvIndex[0], &normalIndex[0], &vertexIndex[1], &uvIndex[1], &normalIndex[1], &vertexIndex[2], &uvIndex[2], &normalIndex[2]);

            if (matches != 9)
            {
                printf("File can't be read by our simple parser : ( Try exporting with other options\n");
                fclose(file);
                return -1;
            }

            std::vector<unsigned int> faceVertices(vertexIndex, vertexIndex + 3);
            std::vector<unsigned int> faceUvs(uvIndex, uvIndex + 3);
            std::vector<unsigned int> faceNormals(normalIndex, normalIndex + 3);

            char faceRemainder[4096];
            if (fgets(faceRemainder, sizeof(faceRemainder), file) != NULL)
            {
                std::istringstream remainder(faceRemainder);
                std::string token;
                while (remainder >> token)
                {
                    unsigned int extraVertex, extraUv, extraNormal;
                    if (sscanf(token.c_str(), "%u/%u/%u", &extraVertex, &extraUv, &extraNormal) != 3)
                    {
                        printf("Invalid face vertex: %s\n", token.c_str());
                        fclose(file);
                        return -1;
                    }
                    faceVertices.push_back(extraVertex);
                    faceUvs.push_back(extraUv);
                    faceNormals.push_back(extraNormal);
                }
            }

            for (size_t i = 1; i + 1 < faceVertices.size(); ++i)
            {
                const size_t corners[3] = {0, i, i + 1};
                for (size_t corner : corners)
                {
                    vertexIndices.push_back(faceVertices[corner]);
                    uvIndices.push_back(faceUvs[corner]);
                    normalIndices.push_back(faceNormals[corner]);
                    materialColors.push_back(activeMaterialColor);
                }
            }
        }
        else
        {
            char buffer[256];
            fgets(buffer, sizeof(buffer), file);
        }
    }

    fclose(file);

    if (!mtlFilename.empty())
    {
        Tf = glm::vec3(1.0f, 1.0f, 1.0f);
        Ni = 1.0f;
        loadMTL(directory, mtlFilename, activeMaterial, Ka, Kd, Ks, q, Tf, Ni, diffuseMapPath);
    }

    if (vertexIndices.empty())
    {
        printf("No face data found in OBJ file.\n");
        return -1;
    }

    for (unsigned int i = 0; i < vertexIndices.size(); i++)
    {
        unsigned int vertexIndex = vertexIndices[i];
        unsigned int uvIndex = uvIndices[i];
        unsigned int normalIndex = normalIndices[i];

        if (vertexIndex == 0 || vertexIndex > temp_vertices.size())
        {
            printf("Vertex index out of range: %u (vertices: %zu)\n", vertexIndex, temp_vertices.size());
            return -1;
        }

        glm::vec3 pos = temp_vertices[vertexIndex - 1];
        glm::vec3 color = i < materialColors.size()
                              ? materialColors[i]
                              : glm::vec3(1.0f);
        glm::vec2 uv = (uvIndex > 0 && uvIndex <= temp_uvs.size()) ? temp_uvs[uvIndex - 1] : glm::vec2(0.0f, 0.0f);
        glm::vec3 normal = (normalIndex > 0 && normalIndex <= temp_normals.size()) ? temp_normals[normalIndex - 1] : glm::vec3(0.0f, 1.0f, 0.0f);

        out_data.push_back(pos.x); // 0-2: Posição
        out_data.push_back(pos.y);
        out_data.push_back(pos.z);
        out_data.push_back(color.r); // 3-5: Cor
        out_data.push_back(color.g);
        out_data.push_back(color.b);
        out_data.push_back(uv.x); // 6-7: Coordenada de textura
        out_data.push_back(uv.y);
        out_data.push_back(normal.x); // 8-10: Normal
        out_data.push_back(normal.y);
        out_data.push_back(normal.z);

        indices.push_back(i);
    }

    if (out_data.empty())
    {
        printf("No vertices were generated from OBJ file.\n");
        return -1;
    }

    GLuint VBO, VAO, EBO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, out_data.size() * sizeof(float), out_data.data(), GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), indices.data(), GL_STATIC_DRAW);

    const int stride = 11 * sizeof(GLfloat);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride, (GLvoid *)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, stride, (GLvoid *)(3 * sizeof(GLfloat)));
    glEnableVertexAttribArray(1);

    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, stride, (GLvoid *)(6 * sizeof(GLfloat)));
    glEnableVertexAttribArray(2);

    glVertexAttribPointer(3, 3, GL_FLOAT, GL_FALSE, stride, (GLvoid *)(8 * sizeof(GLfloat)));
    glEnableVertexAttribArray(3);

    numVertices = indices.size();
    return VAO;
}

bool loadMTL(const std::string &directory, const std::string &mtlFilename, const std::string &activeMaterial, glm::vec3 &Ka, glm::vec3 &Kd, glm::vec3 &Ks, float &q, glm::vec3 &Tf, float &Ni, std::string &diffuseMapPath)
{
    std::string mtlPath = directory + "/" + mtlFilename;
    std::ifstream file(mtlPath);
    if (!file.is_open())
    {
        printf("MTL file not found: %s\n", mtlPath.c_str());
        return false;
    }

    bool foundMaterial = false;
    bool readingTargetMaterial = false;
    std::string line;

    while (std::getline(file, line))
    {
        std::istringstream lineStream(line);
        std::string command;
        lineStream >> command;

        if (command == "newmtl")
        {
            if (readingTargetMaterial && foundMaterial)
                break;

            std::string currentMaterial;
            lineStream >> currentMaterial;
            readingTargetMaterial = currentMaterial == activeMaterial;
            if (readingTargetMaterial)
                foundMaterial = true;

            continue;
        }

        if (!readingTargetMaterial)
            continue;

        if (command == "Ka")
        {
            lineStream >> Ka.x >> Ka.y >> Ka.z;
        }
        else if (command == "Kd")
        {
            lineStream >> Kd.x >> Kd.y >> Kd.z;
        }
        else if (command == "Ks")
        {
            lineStream >> Ks.x >> Ks.y >> Ks.z;
        }
        else if (command == "Ns")
        {
            lineStream >> q;
        }
        else if (command == "Tf")
        {
            lineStream >> Tf.x >> Tf.y >> Tf.z;
        }
        else if (command == "Ni")
        {
            lineStream >> Ni;
        }
        else if (command == "map_Kd")
        {
            std::string mapPath;
            lineStream >> mapPath;
            if (!mapPath.empty())
                diffuseMapPath = directory + "/" + mapPath;
        }
    }

    return foundMaterial;
}






