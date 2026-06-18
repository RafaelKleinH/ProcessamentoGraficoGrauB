#ifndef PROJECT_ASSET_DIR
#define PROJECT_ASSET_DIR "../assets"
#endif

static BezierPoint makeBezierPoint(float x, float y, float z, float scaleFactor,
                                   float rotateX, float rotateY, float rotateZ,
                                   glm::vec3 size = glm::vec3(1.0f))
{
    BezierPoint point;
    point.x = x;
    point.y = y;
    point.z = z;
    point.scaleFactor = scaleFactor;
    point.sizeX = size.x;
    point.sizeY = size.y;
    point.sizeZ = size.z;
    point.rotateX = rotateX;
    point.rotateY = rotateY;
    point.rotateZ = rotateZ;
    return point;
}

// Pra parar de setar essa desgraca na mao
static std::string assetPath(const std::string &relativePath)
{
    return std::string(PROJECT_ASSET_DIR) + "/" + relativePath;
}

std::vector<DefaultStateObject> createSceneObjects()
{
    std::vector<DefaultStateObject> sceneObjects;

    // Lugar onde fica altura da rua (base)
    const float cityGroundY = -0.17f;
    // Escala reduzida 
    const float gunplaImportScale = 0.07f;

    // seta o objeto na mao ora todos
    DefaultStateObject obj1;
    obj1.modelPath = assetPath("Modelos3D/rx78-5.obj");
    obj1.x = -0.008f;
    obj1.y = cityGroundY + 0.005f;
    obj1.z = -0.43f;
    obj1.scaleFactor = 1.0f;
    obj1.importScale = gunplaImportScale;
    obj1.angleY = 6.24573f;

    DefaultStateObject obj2;
    obj2.modelPath = assetPath("Modelos3D/rx78-r.obj");
    obj2.pathSpeed = 0.25;
    obj2.x = -0.0089f;
    obj2.y = cityGroundY - 0.0043f;
    obj2.z = -0.4584011f;
    obj2.scaleFactor = 1.0f;
    obj2.importScale = gunplaImportScale;
    obj2.pathLoop = true;
    obj2.path.push_back(makeBezierPoint(-0.0089f, cityGroundY - 0.0043f, -0.458401f, 1.0f, 0.0f, 0.0f, 0.0f));
    obj2.path.push_back(makeBezierPoint(-0.0089f, cityGroundY - 0.0043f, -0.0518253f, 1.0f, 0.569996f, 0.0f, 0.0f));

    DefaultStateObject obj4;
    obj4.modelPath = assetPath("Modelos3D/rx78-shield.obj");
    obj4.x = -0.0356f;
    obj4.y = cityGroundY - 0.155391f;
    obj4.z = -0.437276f;
    obj4.scaleFactor = 1.0f;
    obj4.size = glm::vec3(1.0f);
    obj4.angleX = 8.94828f;
    obj4.angleY = 14.6216f;
    obj4.angleZ = 8.44205f;
    obj4.importScale = gunplaImportScale;

    DefaultStateObject obj5;
    obj5.modelPath = assetPath("Modelos3D/rx78-rshield.obj");
    obj5.pathSpeed = 0.4;
    obj5.angleX = 9.66013f;
    obj5.angleY = 18.9782f;
    obj5.angleZ = 27.3174f;
    obj5.x = -0.238403f;
    obj5.y = -0.336302f;
    obj5.z = -0.203298f;
    obj5.size = glm::vec3(1.0f, 1.0f, 1.0f);
    obj5.importScale = gunplaImportScale;
    obj5.pathLoop = true;
    obj5.path.push_back(makeBezierPoint(-0.238403f, -0.336302f, -0.203298f, 1.0f, 9.66013f, 18.9782f, 27.3174f, glm::vec3(1.0f, 1.0f, 1.0f)));
    obj5.path.push_back(makeBezierPoint(-0.449406f, -0.236306f, 0.734111f, 1.0f, 9.84057f, 19.1638f, 28.0477f, glm::vec3(1.0f, 1.0f, 1.0f)));

    sceneObjects.push_back(obj1);
    sceneObjects.push_back(obj2);
    sceneObjects.push_back(obj4);
    sceneObjects.push_back(obj5);

    DefaultStateObject obj7;
    obj7.modelPath = assetPath("Modelos3D/ponta.obj");
    obj7.x = -0.0075f;
    obj7.y = cityGroundY + 0.005f;
    obj7.z = -0.4300999f;
    obj7.scaleFactor = 1.0f;
    obj7.importScale = gunplaImportScale;
    obj7.angleY = 31.3706f;
    obj7.angleZ = 0.0022f;
    obj7.pathSpeed = 0.66;
    obj7.pathLoop = true;
    obj7.path.push_back(makeBezierPoint(-0.0075f, cityGroundY + 0.005f, -0.4301f, 1.0f, 0.0f, 31.3706f, 0.0022f));
    obj7.path.push_back(makeBezierPoint(-0.0075f, cityGroundY + 0.005f, 1.0f, 1.0f, 0.0f, 31.3706f, 0.0022f));

    sceneObjects.push_back(obj7);

    // texturas que vao ser usadas na base
    const std::string concreteTexturePath = assetPath("tex/Ground_material_BaseColor.png");
    const std::string facadeTexturePath = assetPath("tex/photos_2017_7_6_fst_building-facade-windows.jpg");
    const std::string facadeAltTexturePath = assetPath("tex/Facade006_1K-JPG_Color.jpg");

    // cria objetos usando os tipos de retangulo simples com textura
    DefaultStateObject concreteGround = DefaultStateObject::TexturedRectangle(concreteTexturePath, 2.80f, 3.20f);
    // coloca abaixo da rua pra nao dar aquele bugzinho de duas texturas dando overlap
    concreteGround.y = cityGroundY - 0.003f;
    // gira pra ficar direcionado na rua
    concreteGround.angleX = glm::radians(90.0f);
    sceneObjects.push_back(concreteGround);


    // auto pra criar todos predios de maneira mais facil (devia ter feito com os robos... F)
    auto addBuilding = [&](const std::string &texturePath, float x, float z, float width, float height, float depth)
    {
        DefaultStateObject building = DefaultStateObject::TexturedBox(texturePath, width, height, depth);
        building.x = x;
        building.y = cityGroundY + height * 0.5f;
        building.z = z;
        sceneObjects.push_back(building);
    };

    // cria e chumba os valores de onde vao ficar
    addBuilding(facadeTexturePath, -0.39f, -1.10f, 0.34f, 0.70f, 0.28f);
    addBuilding(facadeAltTexturePath, -0.43f, -0.62f, 0.42f, 0.92f, 0.32f);
    addBuilding(facadeTexturePath, -0.36f, -0.10f, 0.28f, 0.58f, 0.24f);
    addBuilding(facadeAltTexturePath, -0.40f, 0.42f, 0.36f, 0.78f, 0.30f);
    addBuilding(facadeTexturePath, -0.37f, 0.94f, 0.30f, 0.50f, 0.26f);
    addBuilding(facadeAltTexturePath, -0.34f, 0.18f, 0.26f, 0.66f, 0.24f);
    addBuilding(facadeAltTexturePath, 0.41f, -1.02f, 0.38f, 0.62f, 0.30f);
    addBuilding(facadeTexturePath, 0.37f, -0.48f, 0.30f, 0.84f, 0.26f);
    addBuilding(facadeAltTexturePath, 0.44f, 0.04f, 0.44f, 0.56f, 0.34f);
    addBuilding(facadeTexturePath, 0.38f, 0.56f, 0.32f, 0.98f, 0.28f);
    addBuilding(facadeAltTexturePath, 0.36f, 1.08f, 0.28f, 0.72f, 0.24f);
    addBuilding(facadeTexturePath, 0.33f, -0.16f, 0.24f, 0.48f, 0.22f);

    // cria a rua
    const std::string roadTexturePath = assetPath("tex/Road008A_1K-JPG_Color.jpg");
    DefaultStateObject road = DefaultStateObject::TexturedRectangle(roadTexturePath, 0.38f, 2.80f);
    road.y = cityGroundY + 0.004f;
    road.angleX = glm::radians(90.0f);
    sceneObjects.push_back(road);

    for (int i = 0; i < sceneObjects.size(); i++)
    {
        sceneObjects[i].id = i;
    }

    return sceneObjects;
}
