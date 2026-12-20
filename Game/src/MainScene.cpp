#include <HUNTGame/MainScene.h>

#include <HUNT/Engine.h>
#include <HUNT/AssetHandler.h>
#include <HUNT/Graphics/Renderer.h>
#include <HUNT/Objects/Components/HUNTMeshComponent.h>
#include <HUNT/Objects/Components/HUNTModelComponent.h>
#include <HUNT/Objects/Components/HUNTRigidBodyComponent.h>
#include <Jolt/Jolt.h>
#include <HUNT/Math/mathFunctions.h>


void MainScene::Init()
{
    HUNT::Camera* camera = AddCamera();
    camera->setPosition(0.f, 0.f, -10.f);
    camera->setRotation(0.f, 0.f, 0.f);

    HUNT::MeshData data1;
    //CUBE!
    data1.vertices = std::vector<HUNT::Vertex>{
        // Back face (-Z)
        HUNT::Vertex(HUNT::float3(-0.5f,  0.5f, -0.5f), HUNT::float4(1.f, 0.f, 0.f, 1.f), HUNT::float2(0.f, 0.f)),
        HUNT::Vertex(HUNT::float3(-0.5f, -0.5f, -0.5f), HUNT::float4(0.f, 1.f, 0.f, 1.f), HUNT::float2(0.f, 1.f)),
        HUNT::Vertex(HUNT::float3(0.5f, -0.5f, -0.5f), HUNT::float4(0.f, 0.f, 1.f, 1.f), HUNT::float2(1.f, 1.f)),
        HUNT::Vertex(HUNT::float3(0.5f,  0.5f, -0.5f), HUNT::float4(1.f, 0.f, 1.f, 1.f), HUNT::float2(1.f, 0.f)),

        // Front face (+Z)
        HUNT::Vertex(HUNT::float3(-0.5f,  0.5f,  0.5f), HUNT::float4(1.f, 1.f, 0.f, 1.f), HUNT::float2(0.f, 0.f)),
        HUNT::Vertex(HUNT::float3(-0.5f, -0.5f,  0.5f), HUNT::float4(0.f, 1.f, 1.f, 1.f), HUNT::float2(0.f, 1.f)),
        HUNT::Vertex(HUNT::float3(0.5f, -0.5f,  0.5f), HUNT::float4(1.f, 0.5f, 0.f, 1.f), HUNT::float2(1.f, 1.f)),
        HUNT::Vertex(HUNT::float3(0.5f,  0.5f,  0.5f), HUNT::float4(1.f, 1.f, 1.f, 1.f), HUNT::float2(1.f, 0.f))
    };

    // Counter-clockwise order like CMP203
    data1.indices = std::vector<uint32_t>{
        0, 1, 2, 0, 2, 3,
        4, 6, 5, 4, 7, 6,
        4, 5, 1, 4, 1, 0,
        3, 2, 6, 3, 6, 7,
        4, 0, 3, 4, 3, 7,
        1, 5, 6, 1, 6, 2
    };


    //ADD SOMETHING THAT LETS YOU LOAD ALL THE TEXTURES BEFOREHAND AND JUST GRAB THEM BY A NAME??? maybe

   //Test
    sceneAssets->LoadTextureToAssetHandler("TestAssets/bunny.png", "bunny");
    sceneAssets->LoadModelToAssetHandler("TestAssets/Goron.obj", "Goron");
    sceneAssets->LoadModelToAssetHandler("TestAssets/TowerKnight/c5010.obj", "Knight");

    HUNT::Material bunnyMat;
    bunnyMat.SetTexture(sceneAssets->GetTexture("bunny"),"bunny");
    sceneAssets->LoadMeshToAssetHandler(data1, bunnyMat, "Cube");


    //THIS IS ALL A TEST
    auto groundCube = std::make_unique<HUNT::HUNTObject>("Ground Cube");
    auto* meshComp = groundCube->AddComponent<HUNT::HUNTMeshComponent>();
    meshComp->SetMesh(sceneAssets->GetMesh("Cube"));
    auto* groundTransform = groundCube->GetComponent<HUNT::HUNTTransformComponent>();
    groundTransform->position = HUNT::float3(0.f, 0.f, 0.f);
    groundTransform->scale = HUNT::float3(50.f, 1.f, 50.f);
    // Physics
    auto* rigidBodyGround = groundCube->AddComponent<HUNT::HUNTRigidBodyComponent>();
    rigidBodyGround->SetTransform(groundTransform);
    rigidBodyGround->SetTransform(groundTransform);
    rigidBodyGround->SetMotionType(JPH::EMotionType::Static);
    rigidBodyGround->SetBoxHalfExtent(HUNT::float3(25.f, 0.5f, 25.f)
    );
    physicsWorld->CreateBox(rigidBodyGround,
        groundTransform->position,
        rigidBodyGround->GetBoxHalfExtent(),
        rigidBodyGround->GetMotionType()
    );
    objects.push_back(std::move(groundCube));

    //Falling cube
    auto fallingCube = std::make_unique<HUNT::HUNTObject>("Falling Cube");
    auto* meshComp1 = fallingCube->AddComponent<HUNT::HUNTMeshComponent>();
    meshComp1->SetMesh(sceneAssets->GetMesh("Cube"));
    auto* fallingTransform = fallingCube->GetComponent<HUNT::HUNTTransformComponent>();
    fallingTransform->position = HUNT::float3(0.f, 50.f, 0.f);
    fallingTransform->scale = HUNT::float3(1.f, 1.f, 1.f);
    // Physics
    auto* rigidBodyFalling = fallingCube->AddComponent<HUNT::HUNTRigidBodyComponent>();
    rigidBodyFalling->SetTransform(fallingTransform);
    rigidBodyFalling->SetMotionType(JPH::EMotionType::Dynamic);
    rigidBodyFalling->SetBoxHalfExtent(HUNT::float3(0.5f, 0.5f, 0.5f));


    physicsWorld->CreateBox(rigidBodyFalling,
        fallingTransform->position,
        rigidBodyFalling->GetBoxHalfExtent(),
        rigidBodyFalling->GetMotionType()
    );

    objects.push_back(std::move(fallingCube));


    auto model = std::make_unique<HUNT::HUNTObject>("Goron Model");
    auto* modelComp = model->AddComponent<HUNT::HUNTModelComponent>();
    modelComp->setModel(sceneAssets->GetModel("Goron"));
    objects.push_back(std::move(model));

    auto model1 = std::make_unique<HUNT::HUNTObject>("Knight Model");
    auto* modelComp1 = model1->AddComponent<HUNT::HUNTModelComponent>();
    modelComp1->setModel(sceneAssets->GetModel("Knight"));
    objects.push_back(std::move(model1));



    physicsWorld->UpdateSceneObjects(&objects);

}

void MainScene::Update(HUNT::InputHandler& input,float deltaTime)
{
    float speed = 0.08f;
    float rotSpeed = 1.5f;

    HUNT::Camera* defaultCamera = GetActiveCamera();


    if (input.isHeld(HUNT::key::w)) {
        defaultCamera->moveForward(speed);
    }
    if (input.isHeld(HUNT::key::s)) {
        defaultCamera->moveBackward(speed);
    }
    if (input.isHeld(HUNT::key::a)) {
        defaultCamera->moveLeft(speed);
    }
    if (input.isHeld(HUNT::key::d)) {
        defaultCamera->moveRight(speed);
    }
    if (input.isHeld(HUNT::key::q)) {
        defaultCamera->rotate(-rotSpeed, 0.f);
    }
    if (input.isHeld(HUNT::key::e)) {
        defaultCamera->rotate(rotSpeed, 0.f);
    }

    if (input.isHeld(HUNT::key::space)) {
        defaultCamera->moveUp(speed);
    }
    if (input.isHeld(HUNT::key::left_ctrl)) {
        defaultCamera->moveUp(-speed);
    }

    if (input.wasPressed(HUNT::key::u)) {
        requestSceneChange("Tutorial");
    }


    if (input.isHeld(HUNT::mouse::rightMouse))
    {
        constexpr float sensitivity = 0.15f;
        //  engine.lockMouse(true);
         // engine.resetMousePosition();
        defaultCamera->rotate(input.getMouseXDifference() * sensitivity, -input.getMouseYDifference() * sensitivity);

    }
    else {
        // engine.lockMouse(false);
    }
}

void MainScene::FixedUpdate(HUNT::InputHandler& input)
{
   

}



void MainScene::Destroy()
{
    physicsWorld.reset();
}


//CLEAN UP DELETING
//ADD A WRAPPER TO JOLT SO ITS ALL HUNT STUFF
//ADD UNITY ESQUE SCENE TREE
//ADD SAVING AND LOADING TO THE EDITOR
//MAKE "EDITOR" A FLAG SO THEY CAN DISABLE THE UI