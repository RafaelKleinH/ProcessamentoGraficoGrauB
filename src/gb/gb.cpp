#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <assert.h>
#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>

using namespace std;

// GLAD
#include <glad/glad.h>

// GLFW
#include <GLFW/glfw3.h>

// GLM
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "utils.cpp"
#include "Object.cpp"
#include "BasicUtils.cpp"
#include "animationUtils.cpp"
#include "backgroundUtils.cpp"
#include "sceneUtils.cpp"
#include "callbackUtils.cpp"

bool loadMTL(const std::string &directory, const std::string &mtlFilename, const std::string &activeMaterial,
             glm::vec3 &Ka, glm::vec3 &Kd, glm::vec3 &Ks, float &q, glm::vec3 &Tf, float &Ni, std::string &diffuseMapPath);

#include "objectUtils.cpp"

// Tamanho da cena
const GLuint WIDTH = 1440, HEIGHT = 1440;

#include "shaderSources.cpp"

// Variaveis pra saber se deve alterar o objeto. X, Y, Z, rotacaoX, rotacaoY, rotacaoZ, escala
int rotateXDirection = 0, rotateYDirection = 0, rotateZDirection = 0;
int translateXDirection = 0, translateYDirection = 0, translateZDirection = 0;
int scaleDirection = 0;

// Objeto que esta sendo usado (indice do vetor)
int principalObject = 0;

// Lista de objetos
std::vector<DefaultStateObject> objects;

// Tamanho da image de textura... Meio placeholder pois na func é passado e ele pega o do arquivo.
int imgWidth = 1920, imgHeight = 1080;

// Luzes: 0 - key, 1 - fill, 2 - back, 3 - emular o raio
bool lightEnabledArr[4] = {true, true, true, true};
// Toggle pra mostrar/esconder a textura de objetos com textura (os Gundams usam cores e nao texuras entao nao vai funcionar)
bool textureViewEnabled = true;

// variaveis de controle do background
GLuint backgroundTexture = 0;
GLuint backgroundVAO = 0;
GLuint backgroundShaderID = 0;
bool useBackgroundImage = false;
#ifndef PROJECT_ASSET_DIR
#define PROJECT_ASSET_DIR "../assets"
#endif
std::string backgroundImagePath = std::string(PROJECT_ASSET_DIR) + "/background.jpg";

// Configs da camera
glm::vec3 cameraPos = glm::vec3(-0.18f, 0.34f, 0.82f);
glm::vec3 cameraFront = glm::normalize(glm::vec3(0.12f, -0.10f, -0.99f));
glm::vec3 cameraUp = glm::vec3(0.0f, 1.0f, 0.0f);

// Variaveis pra controle da camera com o mouse. Se é a primeira vez ele seta o lugar esperado.
bool firstMouse = true;
float yaw = -83.1f, pitch = -5.7f;
float lastX = WIDTH / 2.0, lastY = HEIGHT / 2.0;
float fov = 45.0f;

// Prototipos de callback pra o glfw, as minhas tem parametros extras entao tive que fazer um wrapper 
static void key_callback_glfw(GLFWwindow *window, int key, int scancode, int action, int mods);
static void mouse_callback_glfw(GLFWwindow *window, double xpos, double ypos);
static void scroll_callback_glfw(GLFWwindow *window, double xoffset, double yoffset);

int main()
{
    glfwInit();

    GLFWwindow *window = glfwCreateWindow(WIDTH, HEIGHT, "Diorama 3D", nullptr, nullptr);
    if (!window)
    {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);

    // Callbacks
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    glfwSetKeyCallback(window, key_callback_glfw);
    glfwSetCursorPosCallback(window, mouse_callback_glfw);
    glfwSetScrollCallback(window, scroll_callback_glfw);
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }

    // phong
    glm::vec3 Ka(0.1f, 0.1f, 0.1f);
    glm::vec3 Kd(1.0f, 1.0f, 1.0f);
    glm::vec3 Ks(0.1f, 0.1f, 0.1f);
    glm::vec3 Tf(1.0f, 1.0f, 1.0f);
    // extras pro .mtl que eu usei
    // q - brilho
    // Ni - refracao
    float q = 32.0f;
    float Ni = 1.0f;
    // map_Kd - difusao
    std::string diffuseMapPath;

    // cria os objetos
    objects = createSceneObjects();

    for (int i = 0; i < objects.size(); i++)
    {
        // reseta os valores pra caso o novo mtl nao ter um deles ele usa um default e nao o do anterior. Tipo o diffuseMap que so é usado no chao 
        Ka = glm::vec3(0.1f);
        Kd = glm::vec3(1.0f);
        Ks = glm::vec3(0.1f);
        q = 32.0f;
        Ni = 1.0f;
        diffuseMapPath.clear();

        // Verifica se é um .obj ou só um quadrado pra textura.
        if (objects[i].meshType == DefaultStateObject::TexturedSquareMesh ||
            objects[i].meshType == DefaultStateObject::TexturedBoxMesh)
        {
            // cria um quadrado 2d ou um cubo 3d. rua/predio
            objects[i].VAO = objects[i].meshType == DefaultStateObject::TexturedBoxMesh
                                 ? createTexturedBox(objects[i].nVertices)
                                 : createTexturedSquare(objects[i].nVertices);
            // carrega a textura do objeto
            objects[i].textureId = loadTexture(objects[i].texturePath, imgWidth, imgHeight);
            // verifica se tem que usar a textura
            objects[i].useTexture = objects[i].textureId != 0;
        }
        else
        {
            //Usado pra carregar os Obj
            // usa essa gambi do c_str pra nao mexer nessa func e deixar o string -> char
            GLuint VAO = loadObj(objects[i].modelPath.c_str(), objects[i].nVertices, Ka, Kd, Ks, q, Tf, Ni, diffuseMapPath);
            objects[i].VAO = VAO;

            // passa os dados do mtl
            objects[i].Ka = Ka;
            objects[i].Kd = Kd;
            objects[i].Ks = Ks;
            objects[i].shininess = q;
            objects[i].opticalDensity = Ni;

            // carrega a textura de diffuseMap se existir (so o chao tem :D).
            if (!diffuseMapPath.empty())
            {
                objects[i].textureId = loadTexture(diffuseMapPath, imgWidth, imgHeight);
                objects[i].useTexture = objects[i].textureId != 0;
            }
        }
    }

    const GLubyte *renderer = glGetString(GL_RENDERER);
    const GLubyte *version = glGetString(GL_VERSION);
    cout << "Renderer: " << renderer << endl;
    cout << "OpenGL version supported " << version << endl;

    int width, height;
    glfwGetFramebufferSize(window, &width, &height);
    glViewport(0, 0, width, height);

    GLuint shaderID = setupShader(const_cast<GLchar *>(vertexShaderSource), const_cast<GLchar *>(fragmentShaderSource));

    glUseProgram(shaderID);

    // Shader e vao do ceu
    backgroundShaderID = setupShader(const_cast<GLchar *>(backgroundVertexShaderSource), const_cast<GLchar *>(backgroundFragmentShaderSource));
    backgroundVAO = createBackgroundQuad();
    
    // tenta carregar a imagem
    int bgWidth, bgHeight;
    backgroundTexture = loadTexture(backgroundImagePath, bgWidth, bgHeight);
    if (backgroundTexture != 0)
    {
        useBackgroundImage = true;
        std::cout << "Imagem de fundo carregada" << std::endl;
    }
    else
    {
        std::cout << "Erro pra carregar Imagem de fundo. Usando cor default." << std::endl;
    }

    // Todos dados de loc de projecao view e model pro fundo. Pra ele mexer o background com a camera.
    glUseProgram(backgroundShaderID);
    GLint bgTexLoc = glGetUniformLocation(backgroundShaderID, "backgroundTexture");
    if (bgTexLoc != -1)
    glUniform1i(bgTexLoc, 0);  // Use texture unit 0 for background
    GLint bgModelLoc = glGetUniformLocation(backgroundShaderID, "model");
    GLint bgViewLoc = glGetUniformLocation(backgroundShaderID, "view");
    GLint bgProjectionLoc = glGetUniformLocation(backgroundShaderID, "projection");

    // Todos dados pros shaders dos obj
    glUseProgram(shaderID);

    GLint modelLoc = glGetUniformLocation(shaderID, "model");
    GLint projectionLoc = glGetUniformLocation(shaderID, "projection");
    GLint texLoc = glGetUniformLocation(shaderID, "tex_buffer");
    GLint useTextureLoc = glGetUniformLocation(shaderID, "useTexture");

    GLint KaLoc = glGetUniformLocation(shaderID, "Ka");
    GLint KdLoc = glGetUniformLocation(shaderID, "Kd");
    GLint KsLoc = glGetUniformLocation(shaderID, "Ks");
    GLint qLoc = glGetUniformLocation(shaderID, "q");
    GLint numLightsLoc = glGetUniformLocation(shaderID, "numLights");
    GLint lightPosLoc = glGetUniformLocation(shaderID, "lightPos[0]");
    GLint lightColorLoc = glGetUniformLocation(shaderID, "lightColor[0]");
    GLint lightOnLoc = glGetUniformLocation(shaderID, "lightOn[0]");
    // atenuacao da luz com a distancia. pro verde do raio ir sumindo e nao ficar tudo verde
    GLint attenConstLoc = glGetUniformLocation(shaderID, "attenConst");
    GLint attenLinearLoc = glGetUniformLocation(shaderID, "attenLinear");
    GLint attenQuadLoc = glGetUniformLocation(shaderID, "attenQuad");
    GLint viewPosLoc = glGetUniformLocation(shaderID, "viewPos");

    // numero de luzes pro shader saber
    int numLights = 4;
    glUniform1i(numLightsLoc, numLights);

    // Cores das luzess usa o metodo dos 3 pontos que vimos em aula. + raio :p
    glm::vec3 lightColors[4] = {
        glm::vec3(1.15f, 1.10f, 1.02f), // Key
        glm::vec3(0.32f, 0.38f, 0.50f), // Fill
        glm::vec3(0.75f, 0.90f, 1.15f), // Rim
        glm::vec3(0.10f, 2.80f, 0.35f)  // Raio
    };
    if (lightColorLoc != -1)
        glUniform3fv(lightColorLoc, numLights, glm::value_ptr(lightColors[0]));

    
    // Se usar os valores de atenuacao passa valores fixos
    if (attenConstLoc != -1)
        glUniform1f(attenConstLoc, 1.0f);
    if (attenLinearLoc != -1)
        glUniform1f(attenLinearLoc, 0.045f);
    if (attenQuadLoc != -1)
        glUniform1f(attenQuadLoc, 0.0075f);

    GLint viewLoc = glGetUniformLocation(shaderID, "view");
    glUniform1i(texLoc, 0);

    glEnable(GL_DEPTH_TEST);
    glDisable(GL_FRAMEBUFFER_SRGB);
    glActiveTexture(GL_TEXTURE0);

    float lastFrame = 0.0f;
    while (!glfwWindowShouldClose(window))
    {
        // delta pro movimento de cor e animacao
        float currentFrame = glfwGetTime();
        float deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        glfwPollEvents();

        // navegacao da cemera.
        float cameraSpeed = 1.0f * deltaTime;
        if (glfwGetKey(window, GLFW_KEY_T) == GLFW_PRESS)
            cameraPos += cameraSpeed * cameraFront;
        if (glfwGetKey(window, GLFW_KEY_G) == GLFW_PRESS)
            cameraPos -= cameraSpeed * cameraFront;
        if (glfwGetKey(window, GLFW_KEY_F) == GLFW_PRESS)
            cameraPos -= glm::normalize(glm::cross(cameraFront, cameraUp)) * cameraSpeed;
        if (glfwGetKey(window, GLFW_KEY_H) == GLFW_PRESS)
            cameraPos += glm::normalize(glm::cross(cameraFront, cameraUp)) * cameraSpeed;

        // valores pro fundo
        glm::mat4 projection = glm::perspective(glm::radians(fov), (float)width / (float)height, 0.1f, 100.0f);
        glm::mat4 view = glm::lookAt(cameraPos, cameraPos + cameraFront, cameraUp);
        glm::mat4 backgroundModel = glm::mat4(1.0f);

        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // se tiver ativo o backgrpimd e achou a textura passa os valores pro shader
        if (useBackgroundImage && backgroundTexture != 0 && backgroundVAO != 0)
        {
            glUseProgram(backgroundShaderID);
            glDisable(GL_DEPTH_TEST);
            if (bgModelLoc != -1)
                glUniformMatrix4fv(bgModelLoc, 1, GL_FALSE, glm::value_ptr(backgroundModel));
            if (bgViewLoc != -1)
                glUniformMatrix4fv(bgViewLoc, 1, GL_FALSE, glm::value_ptr(view));
            if (bgProjectionLoc != -1)
                glUniformMatrix4fv(bgProjectionLoc, 1, GL_FALSE, glm::value_ptr(projection));
            glBindVertexArray(backgroundVAO);
            glBindTexture(GL_TEXTURE_2D, backgroundTexture);
            glDrawArrays(GL_TRIANGLES, 0, 36);
            glEnable(GL_DEPTH_TEST);
        }

        glUseProgram(shaderID);

        if (projectionLoc != -1)
            glUniformMatrix4fv(projectionLoc, 1, GL_FALSE, glm::value_ptr(projection));
        if (viewLoc != -1)
            glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));
        glUniform3f(viewPosLoc, cameraPos.x, cameraPos.y, cameraPos.z);

        glLineWidth(10);
        glPointSize(20);

        // cuida da posicaao das luzes
        glm::vec3 lightPositions[4];
        lightPositions[0] = glm::vec3(-1.10f, 1.35f, 0.55f);
        lightPositions[1] = glm::vec3(1.05f, 0.55f, 0.20f);
        lightPositions[2] = glm::vec3(0.15f, 1.05f, -1.35f);
        lightPositions[3] = glm::vec3(objects[0].x, objects[0].y + 0.18f, objects[0].z - 0.08f);

        // se tiver o loc de posicao de luz. Passa as ativas pr adeixar ligado
        if (lightPosLoc != -1)
            glUniform3fv(lightPosLoc, numLights, glm::value_ptr(lightPositions[0]));
        int lightOnInts[4] = {
            lightEnabledArr[0] ? 1 : 0,
            lightEnabledArr[1] ? 1 : 0,
            lightEnabledArr[2] ? 1 : 0,
            lightEnabledArr[3] ? 1 : 0
        };
        if (lightOnLoc != -1)
            glUniform1iv(lightOnLoc, numLights, lightOnInts);

       
        for (int i = 0; i < objects.size(); i++)
        {
            glBindVertexArray(objects[i].VAO);

            //pra cada objeto passa os dados do mtl
            glUniform3fv(KaLoc, 1, glm::value_ptr(objects[i].Ka));
            glUniform3fv(KdLoc, 1, glm::value_ptr(objects[i].Kd));
            glUniform3fv(KsLoc, 1, glm::value_ptr(objects[i].Ks));
            glUniform1f(qLoc, objects[i].shininess);

            // passa textura se é pra usar textuda nesse objeto
            glBindTexture(GL_TEXTURE_2D, objects[i].textureId);
            if (useTextureLoc != -1)
                glUniform1i(useTextureLoc, objects[i].useTexture && textureViewEnabled ? 1 : 0);

            // se for o principal objeto, faz transformacoes nele
            if (i == principalObject)
            {
                // valor padrao das transformacoes
                float transformStep = 0.0002f;
                // verifica se o shift ta apertado. Tave lento dmais sem isso :p
                if (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS ||
                    glfwGetKey(window, GLFW_KEY_RIGHT_SHIFT) == GLFW_PRESS)
                    // se tiver pressionado ele duplica a velocidade
                    transformStep *= 4.0f;

                // aqui ele modifica dependendo da direcao setada no callback do teclado.
                // Se for 0 da += 0
                // Se for -1 ou 1 ele multiplica pelo step pra dar o valor que tem que mexer
                objects[i].x += translateXDirection * transformStep;
                objects[i].y += translateYDirection * transformStep;
                objects[i].z += translateZDirection * transformStep;
                objects[i].scaleFactor += scaleDirection * 0.0001f;

                // verifica se passa do valor pra fazer uma volta inteira
                objects[i].x = verifyValue(objects[i].x);
                objects[i].y = verifyValue(objects[i].y);
                objects[i].z = verifyValue(objects[i].z);

                // msm coisa mas noi angulo
                objects[i].angleX += rotateXDirection * transformStep;
                objects[i].angleY += rotateYDirection * transformStep;
                objects[i].angleZ += rotateZDirection * transformStep;

                objects[i].scaleFactor = glm::clamp(objects[i].scaleFactor, 0.1f, 3.0f);
            }

            // se tiver path pra animar anima
            if (objects[i].pathFollow && !objects[i].path.empty())
            {
                bezierPoint(1.0f, objects[i], deltaTime);
            }

            // faz as transformacoes usando os dados do modelo
            objects[i].model = glm::mat4(1);
            objects[i].model = glm::translate(objects[i].model, glm::vec3(objects[i].x, objects[i].y, objects[i].z));
            objects[i].model = glm::rotate(objects[i].model, objects[i].angleX, glm::vec3(1.0f, 0.0f, 0.0f));
            objects[i].model = glm::rotate(objects[i].model, objects[i].angleY, glm::vec3(0.0f, 1.0f, 0.0f));
            objects[i].model = glm::rotate(objects[i].model, objects[i].angleZ, glm::vec3(0.0f, 0.0f, 1.0f));
            objects[i].model = glm::scale(
                objects[i].model,
                objects[i].size * (objects[i].scaleFactor * objects[i].importScale));

            glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(objects[i].model));

            // pra quadrados/cubos simples passa direto
            if (objects[i].meshType == DefaultStateObject::TexturedSquareMesh ||
                objects[i].meshType == DefaultStateObject::TexturedBoxMesh)
            {
                glDrawArrays(GL_TRIANGLES, 0, objects[i].nVertices);
            }
            else
            {
                // pra obj usa por conta do EBO
                glDrawElements(GL_TRIANGLES, objects[i].nVertices, GL_UNSIGNED_INT, 0);
            }
        }
        glBindVertexArray(0);
        glfwSwapBuffers(window);
    }
    
    // deleta valores de cada VAO. 
    for (DefaultStateObject &object : objects)
    {
        if (object.VAO != 0)
            glDeleteVertexArrays(1, &object.VAO);
        if (object.textureId != 0)
            glDeleteTextures(1, &object.textureId);
    }

    // limpa background e o principal
    if (backgroundVAO != 0)
        glDeleteVertexArrays(1, &backgroundVAO);
    if (backgroundTexture != 0)
        glDeleteTextures(1, &backgroundTexture);
    if (backgroundShaderID != 0)
        glDeleteProgram(backgroundShaderID);
    if (shaderID != 0)
        glDeleteProgram(shaderID);

    glfwTerminate();
    return 0;
}

static void key_callback_glfw(GLFWwindow *window, int key, int scancode, int action, int mods)
{

    // desliga a textura quando clica V preguica de passar pra outra func
    if (key == GLFW_KEY_V && action == GLFW_PRESS)
    {
        textureViewEnabled = !textureViewEnabled;
        std::cout << (textureViewEnabled ? "TEXTURAS ligadas" : "TEXTURAS desligadas")
                  << std::endl;
    }

    // liga a animacao de todos os obj
    if (key == GLFW_KEY_P && action == GLFW_PRESS)
    {
        bool anyAnimationRunning = false;
        for (DefaultStateObject &object : objects)
        {
            if (object.pathFollow)
                anyAnimationRunning = true;
                std::cout << "Ligou animacao da cena." << std::endl;
        }

        if (anyAnimationRunning)
        {
            for (DefaultStateObject &object : objects)
            {
                object.pathFollow = false;
            }
            std::cout << "Desligou animacao da cena." << std::endl;
        }
        else
        {
            int startedObjects = 0;
            for (DefaultStateObject &object : objects)
            {
                if (object.path.size() < 2)
                    continue;
                object.pathIndex = 0;
                object.pathFollow = true;
                startedObjects += 1;
            }

            std::cout << "Iniciou animacao de todos os objetos" << std::endl;
        }
    }

    // chama o callback original que eu ja tinha
    key_callback1(window, key, scancode, action, mods,
                 rotateXDirection, rotateYDirection, rotateZDirection,
                 translateXDirection, translateYDirection,
                 translateZDirection, scaleDirection,
                 principalObject, objects, lightEnabledArr);
}

// wrapper do mouse
static void mouse_callback_glfw(GLFWwindow *window, double xpos, double ypos)
{
    mouse_callback1(window, xpos, ypos, firstMouse, lastX, lastY, yaw, pitch, cameraFront, cameraUp);
}

// wrapper do scroll pro mouse
static void scroll_callback_glfw(GLFWwindow *window, double xoffset, double yoffset)
{
    scroll_callback1(window, xoffset, yoffset, fov);
}

