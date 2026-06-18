void bezierPoint(float t, DefaultStateObject &obj, float deltaTime) {
        const float animationSpeed = t * obj.pathSpeed;
        glm::vec4 current(obj.x, obj.y, obj.z, obj.scaleFactor);
        glm::vec4 target = glm::vec4(obj.path[obj.pathIndex].x, obj.path[obj.pathIndex].y, obj.path[obj.pathIndex].z, obj.path[obj.pathIndex].scaleFactor);
        glm::vec4 direction = target - current;
        float distance = glm::length(direction);
        
        bool distanceReach = true;
        bool angleReach = true;
        bool stretchReach = true;

        if (distance > 0.0001f) {
            glm::vec4 move = glm::normalize(direction) * animationSpeed * deltaTime;

            if (glm::length(move) >= distance || distance < 0.01f) { 
                obj.x = target.x;
                obj.y = target.y;
                obj.z = target.z;
                obj.scaleFactor = target.w;
                std::cout << "Chegou ao ponto: " << obj.pathIndex << ". Para o objeto: " << obj.id << std::endl;
                distanceReach = true;
            } else {
                distanceReach = false;
                obj.x += move.x;
                obj.y += move.y;
                obj.z += move.z;
                obj.scaleFactor += move.w;
            }
        }

        glm::vec3 angleCurrent = glm::vec3(obj.angleX, obj.angleY, obj.angleZ);
        glm::vec3 angleTarget = glm::vec3(obj.path[obj.pathIndex].rotateX, obj.path[obj.pathIndex].rotateY, obj.path[obj.pathIndex].rotateZ);
        glm::vec3 angleDirection = angleTarget - angleCurrent;
        float angleDistance = glm::length(angleDirection);

        if (angleDistance > 0.0001f) {
            glm::vec3 angleMove = glm::normalize(angleDirection) * animationSpeed * deltaTime;

            if (glm::length(angleMove) >= angleDistance || angleDistance < 0.01f) { 
                obj.angleX = angleTarget.x;
                obj.angleY = angleTarget.y;
                obj.angleZ = angleTarget.z;
                std::cout << "Chegou ao ponto: " << obj.pathIndex << ". Para o objeto: " << obj.id << std::endl;
                angleReach = true;
            } else {
                angleReach = false;
                obj.angleX += angleMove.x;
                obj.angleY += angleMove.y;
                obj.angleZ += angleMove.z;
            }
        }

        glm::vec3 stretchCurrent = obj.size;
        glm::vec3 stretchTarget = glm::vec3(obj.path[obj.pathIndex].sizeX, obj.path[obj.pathIndex].sizeY, obj.path[obj.pathIndex].sizeZ);
        glm::vec3 stretchDirection = stretchTarget - stretchCurrent;
        float stretchDistance = glm::length(stretchDirection);

        if (stretchDistance > 0.0001f) {
            glm::vec3 stretchMove = glm::normalize(stretchDirection) * animationSpeed * deltaTime;

            if (glm::length(stretchMove) >= stretchDistance || stretchDistance < 0.01f) {
                obj.size = stretchTarget;
                std::cout << "Chegou ao stretch do ponto: " << obj.pathIndex << ". Para o objeto: " << obj.id << std::endl;
                stretchReach = true;
            } else {
                stretchReach = false;
                obj.size += stretchMove;
            }
        }
        

        if (distanceReach && angleReach && stretchReach) {
            obj.pathIndex = (obj.pathIndex + 1) % obj.path.size();
        }
    }   
