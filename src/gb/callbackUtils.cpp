#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <assert.h>
#include <vector>

using namespace std;

// GLAD
#include <glad/glad.h>

// GLFW
#include <GLFW/glfw3.h>

// GLM
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

void scroll_callback1(GLFWwindow *window, double xoffset, double yoffset, float &fov)
{
    if (fov >= 1.0f && fov <= 45.0f)
        fov -= yoffset;
    if (fov <= 1.0f)
        fov = 1.0f;
    if (fov >= 45.0f)
        fov = 45.0f;
}

void mouse_callback1(GLFWwindow *window, double xpos, double ypos, bool &firstMouse, float &lastX, float &lastY, float &yaw, float &pitch, glm::vec3 &cameraFront, glm::vec3 &cameraUp)
{
    if (firstMouse)
    {
        lastX = xpos;
        lastY = ypos;
        firstMouse = false;
    }
    float xoffset = xpos - lastX;
    float yoffset = lastY - ypos;
    lastX = xpos;
    lastY = ypos;
    float sensitivity = 0.05;
    xoffset *= sensitivity;
    yoffset *= sensitivity;

    yaw += xoffset;
    pitch += yoffset;
    if (pitch > 89.0f)
        pitch = 89.0f;
    if (pitch < -89.0f)
        pitch = -89.0f;
    glm::vec3 front;
    front.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
    front.y = sin(glm::radians(pitch));
    front.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
    cameraFront = glm::normalize(front);

    glm::vec3 right = glm::normalize(glm::cross(cameraFront,
                                                glm::vec3(0.0, 1.0, 0.0)));
    cameraUp = glm::normalize(glm::cross(right, cameraFront));
}

void key_callback1(GLFWwindow *window, int key, int scancode, int action, int mode, int &rotateXDirection, int &rotateYDirection, int &rotateZDirection, int &translateXDirection, int &translateYDirection, int &translateZDirection, int &scaleDirection, int &principalObject, std::vector<DefaultStateObject> &objects, bool lightEnabledArr[4])
{
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
        glfwSetWindowShouldClose(window, GL_TRUE);

    // Muda o angulo de rotacao no eixo X: ctrl - mais ou menos
    if (key == GLFW_KEY_X)
    {
        if (action == GLFW_PRESS)
            rotateXDirection = (mode & GLFW_MOD_CONTROL) ? -1 : 1;
        else if (action == GLFW_RELEASE)
            rotateXDirection = 0;
    }

    // Muda o angulo de rotacao no eixo Y: ctrl - mais ou menos
    if (key == GLFW_KEY_Y)
    {
        if (action == GLFW_PRESS)
            rotateYDirection = (mode & GLFW_MOD_CONTROL) ? -1 : 1;
        else if (action == GLFW_RELEASE)
            rotateYDirection = 0;
    }

    // Muda o angulo de rotacao no eixo Z: ctrl - mais ou menos
    if (key == GLFW_KEY_Z)
    {
        if (action == GLFW_PRESS)
            rotateZDirection = (mode & GLFW_MOD_CONTROL) ? -1 : 1;
        else if (action == GLFW_RELEASE)
            rotateZDirection = 0;
    }

    // Move o objeto pra cima.
    if (key == GLFW_KEY_W)
    {
        if (action == GLFW_PRESS)
            translateYDirection = 1;
        else if (action == GLFW_RELEASE)
            translateYDirection = 0;
    }

    // Move o objeto pra baixo
    if (key == GLFW_KEY_S)
    {
        if (action == GLFW_PRESS)
            translateYDirection = -1;
        else if (action == GLFW_RELEASE)
            translateYDirection = 0;
    }

    // Move pra direita
    if (key == GLFW_KEY_D)
    {
        if (action == GLFW_PRESS)
            translateXDirection = 1;
        else if (action == GLFW_RELEASE)
            translateXDirection = 0;
    }

    // Move pra esquerda
    if (key == GLFW_KEY_A)
    {
        if (action == GLFW_PRESS)
            translateXDirection = -1;
        else if (action == GLFW_RELEASE)
            translateXDirection = 0;
    }

    // Move pra frente
    if (key == GLFW_KEY_I)
    {
        if (action == GLFW_PRESS)
            translateZDirection = 1;
        else if (action == GLFW_RELEASE)
            translateZDirection = 0;
    }

    // Move pra tras
    if (key == GLFW_KEY_J)
    {
        if (action == GLFW_PRESS)
            translateZDirection = -1;
        else if (action == GLFW_RELEASE)
            translateZDirection = 0;
    }

    // Cresce o objeto
    if (key == GLFW_KEY_RIGHT_BRACKET)
    {
        if (action == GLFW_PRESS)
            scaleDirection = 1;
        else if (action == GLFW_RELEASE)
            scaleDirection = 0;
    }

    // Diminui o objeto
    if (key == GLFW_KEY_LEFT_BRACKET)
    {
        if (action == GLFW_PRESS)
            scaleDirection = -1;
        else if (action == GLFW_RELEASE)
            scaleDirection = 0;
    }

    if (action == GLFW_PRESS || action == GLFW_REPEAT)
    {
        const float stretchStep = 0.05f;
        // stretch
        if (key == GLFW_KEY_U)
            objects[principalObject].size.x -= stretchStep;
        if (key == GLFW_KEY_O)
            objects[principalObject].size.x += stretchStep;
        if (key == GLFW_KEY_K)
            objects[principalObject].size.y -= stretchStep;
        if (key == GLFW_KEY_L)
            objects[principalObject].size.y += stretchStep;
        if (key == GLFW_KEY_COMMA)
            objects[principalObject].size.z -= stretchStep;
        if (key == GLFW_KEY_PERIOD)
            objects[principalObject].size.z += stretchStep;

        objects[principalObject].size = glm::max(
            objects[principalObject].size,
            glm::vec3(0.1f));

            
        if (key == GLFW_KEY_U || key == GLFW_KEY_O ||
            key == GLFW_KEY_K || key == GLFW_KEY_L ||
            key == GLFW_KEY_COMMA || key == GLFW_KEY_PERIOD)
        {
            std::cout << "Stretch do objeto " << objects[principalObject].id
                      << " (X:" << objects[principalObject].size.x
                      << ", Y:" << objects[principalObject].size.y
                      << ", Z:" << objects[principalObject].size.z << ")" << std::endl;
        }

        // mexe na velocidade da animacaoi
        const float speedStep = 0.25f;
        if (key == GLFW_KEY_EQUAL)
        {
            objects[principalObject].pathSpeed += speedStep;
        }
        if (key == GLFW_KEY_MINUS)
        {
            objects[principalObject].pathSpeed = glm::max(
                0.0f,
                objects[principalObject].pathSpeed - speedStep);
        }
        if (key == GLFW_KEY_EQUAL || key == GLFW_KEY_MINUS)
        {
            std::cout << "Velocidade da animacao do objeto " << objects[principalObject].id
                      << ": " << objects[principalObject].pathSpeed << std::endl;
        }
    }

    if (key == GLFW_KEY_RIGHT)
    {
        if (action == GLFW_PRESS)
            if (principalObject < objects.size() - 1)
            {
                principalObject += 1;
                std::cout << "Objeto selecionado: " << objects[principalObject].modelPath << std::endl;
            }
            else
            {
                principalObject = 0;
            }
    }

    if (key == GLFW_KEY_LEFT)
    {
        if (action == GLFW_PRESS)
            if (principalObject > 0)
            {
                principalObject -= 1;
            }
            else
            {
                principalObject = objects.size() - 1;
            }
    }

    // Toggle lights: 1 = key, 2 = fill, 3 = back
    if (key == GLFW_KEY_1 && action == GLFW_PRESS)
    {
        lightEnabledArr[0] = !lightEnabledArr[0];
    }
    if (key == GLFW_KEY_2 && action == GLFW_PRESS)
    {
        lightEnabledArr[1] = !lightEnabledArr[1];
    }
    if (key == GLFW_KEY_3 && action == GLFW_PRESS)
    {
        lightEnabledArr[2] = !lightEnabledArr[2];
    }
    if (key == GLFW_KEY_4 && action == GLFW_PRESS)
    {
        lightEnabledArr[3] = !lightEnabledArr[3];
    }

    // cria novo path
    if (key == GLFW_KEY_B && action == GLFW_PRESS)
    {
        BezierPoint point;
        point.x = objects[principalObject].x;
        point.y = objects[principalObject].y; 
        point.z = objects[principalObject].z;  
        point.scaleFactor = objects[principalObject].scaleFactor;
        point.sizeX = objects[principalObject].size.x;
        point.sizeY = objects[principalObject].size.y;
        point.sizeZ = objects[principalObject].size.z;
        point.rotateX = objects[principalObject].angleX;
        point.rotateY = objects[principalObject].angleY;
        point.rotateZ = objects[principalObject].angleZ;
        std::cout << "Adicionando ponto no caminho: (x:" << point.x << ", y:" << point.y << ", z:" << point.z << ", escala:" << point.scaleFactor << ", stretch X:" << point.sizeX << ", stretch Y:" << point.sizeY << ", stretch Z:" << point.sizeZ << ", rotação X:" << point.rotateX << ", rotação Y:" << point.rotateY << ", rotação Z:" << point.rotateZ << "). Para o objeto: " << objects[principalObject].id << std::endl;
        objects[principalObject].path.push_back(point);
    }

    // starta a animacao
    if (key == GLFW_KEY_N && action == GLFW_PRESS)
    {
        DefaultStateObject &object = objects[principalObject];
        if (object.path.size() < 2)
        {
            std::cout << "Objeto selecionado nao tem pontos suficientes para animacao." << std::endl;
        }
        else if (object.pathFollow)
        {
            object.pathFollow = false;
            std::cout << "Pausou caminho. Para o objeto: " << object.id << std::endl;
        }
        else
        {
            object.pathIndex = 0;
            object.pathFollow = true;
            std::cout << "Indo ate o primeiro ponto do caminho. Para o objeto: " << object.id << std::endl;
        }
    }

    // deleta todos pontos do path
    if (key == GLFW_KEY_M && action == GLFW_PRESS)
    {
        std::cout << "Resetando caminho" << std::endl;
         objects[principalObject].path.clear();
         objects[principalObject].pathIndex = 0;
         objects[principalObject].pathFollow = false;
    }

    // printa pra ver o caminho atual do obj
       if (key == GLFW_KEY_Q && action == GLFW_PRESS)
    {
        std::cout << "Limpando todos os caminhos (AngleX: " << objects[principalObject].angleX << ", AngleY: " << objects[principalObject].angleY << ", AngleZ: " << objects[principalObject].angleZ << ", x: " << objects[principalObject].x << ", y: " << objects[principalObject].y << ", z: " << objects[principalObject].z << ")" << std::endl;
    }
}

