GLuint createBackgroundQuad()
{

    float quadVertices[] = {
        // cubo 1
        // quadrado 1: x y z textcoord
        -30.0f,  30.0f, -30.0f,  0.0f, 1.0f,
        -30.0f, -30.0f, -30.0f,  0.0f, 0.0f,
         30.0f, -30.0f, -30.0f,  1.0f, 0.0f,
        -30.0f,  30.0f, -30.0f,  0.0f, 1.0f,
         30.0f, -30.0f, -30.0f,  1.0f, 0.0f,
         30.0f,  30.0f, -30.0f,  1.0f, 1.0f,
        // quadrado 2: x y z textcoord
         30.0f,  30.0f,  30.0f,  0.0f, 1.0f,
         30.0f, -30.0f,  30.0f,  0.0f, 0.0f,
        -30.0f, -30.0f,  30.0f,  1.0f, 0.0f,
         30.0f,  30.0f,  30.0f,  0.0f, 1.0f,
        -30.0f, -30.0f,  30.0f,  1.0f, 0.0f,
        -30.0f,  30.0f,  30.0f,  1.0f, 1.0f,
        // quadrado 3: x y z textcoord
        -30.0f,  30.0f,  30.0f,  0.0f, 1.0f,
        -30.0f, -30.0f,  30.0f,  0.0f, 0.0f,
        -30.0f, -30.0f, -30.0f,  1.0f, 0.0f,
        -30.0f,  30.0f,  30.0f,  0.0f, 1.0f,
        -30.0f, -30.0f, -30.0f,  1.0f, 0.0f,
        -30.0f,  30.0f, -30.0f,  1.0f, 1.0f,
        // quadrado 4: x y z textcoord
         30.0f,  30.0f, -30.0f,  0.0f, 1.0f,
         30.0f, -30.0f, -30.0f,  0.0f, 0.0f,
         30.0f, -30.0f,  30.0f,  1.0f, 0.0f,
         30.0f,  30.0f, -30.0f,  0.0f, 1.0f,
         30.0f, -30.0f,  30.0f,  1.0f, 0.0f,
         30.0f,  30.0f,  30.0f,  1.0f, 1.0f,
        // quadrado 5: x y z textcoord
        -30.0f,  30.0f,  30.0f,  0.0f, 1.0f,
        -30.0f,  30.0f, -30.0f,  0.0f, 0.0f,
         30.0f,  30.0f, -30.0f,  1.0f, 0.0f,
        -30.0f,  30.0f,  30.0f,  0.0f, 1.0f,
         30.0f,  30.0f, -30.0f,  1.0f, 0.0f,
         30.0f,  30.0f,  30.0f,  1.0f, 1.0f,
        // quadrado 6: x y z textcoord
        -30.0f, -30.0f, -30.0f,  0.0f, 1.0f,
        -30.0f, -30.0f,  30.0f,  0.0f, 0.0f,
         30.0f, -30.0f,  30.0f,  1.0f, 0.0f,
        -30.0f, -30.0f, -30.0f,  0.0f, 1.0f,
         30.0f, -30.0f,  30.0f,  1.0f, 0.0f,
         30.0f, -30.0f, -30.0f,  1.0f, 1.0f
    };

    GLuint quadVAO, quadVBO;
    glGenVertexArrays(1, &quadVAO);
    glGenBuffers(1, &quadVBO);

    glBindVertexArray(quadVAO);
    glBindBuffer(GL_ARRAY_BUFFER, quadVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(quadVertices), quadVertices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    return quadVAO;
}
