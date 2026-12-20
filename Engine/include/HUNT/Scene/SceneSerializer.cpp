#include "SceneSerializer.h"

#include <fstream>
#include <nlohmann/json.hpp>

#include "HUNT/Objects/HUNTObject.h"
#include "HUNT/Objects/Components/HUNTTransformComponent.h"
#include "HUNT/Objects/Components/HUNTMeshComponent.h"
#include "HUNT/Objects/Components/HUNTModelComponent.h"
#include "HUNT/Objects/Components/HUNTRigidBodyComponent.h"
///https://json.nlohmann.me/api/basic_json/ Had to fish thru this
//https://www.youtube.com/watch?v=Sa8bdVogGIo was useful too

using json = nlohmann::json;

bool SceneSerializer::SaveScene(HUNT::Scene& scene, const std::string& filepath)
{
    json sceneData;

    sceneData["sceneName"] = scene.GetName();
    sceneData["objects"] = json::array();

    for (const auto& objectPtr : scene.GetObjects())
    {
        if (!objectPtr) {
            continue;
        }

        auto* object = objectPtr.get();

        json objectData;

        objectData["id"] = object->GetID();
        objectData["name"] = object->GetName();
        //TRANSFORM
        auto* transform = object->GetComponent<HUNT::HUNTTransformComponent>();
        if (transform)
        {
            objectData["transform"]["position"] =
            {
                transform->position.x,
                transform->position.y,
                transform->position.z
            };

            objectData["transform"]["rotation"] =
            {
                transform->rotation.w,
                transform->rotation.x,
                transform->rotation.y,
                transform->rotation.z
            };

            objectData["transform"]["scale"] =
            {
                transform->scale.x,
                transform->scale.y,
                transform->scale.z
            };
        }
        //MESH
        auto* meshComponent =object->GetComponent<HUNT::HUNTMeshComponent>();
        if (meshComponent)
        {
            objectData["mesh"]["name"] =meshComponent->GetAssetName();
            objectData["material"]["texture"] = meshComponent->GetMaterial().GetTextureName();
        }

        //MODEL
        auto* modelComponent = object->GetComponent<HUNT::HUNTModelComponent>();

        if (modelComponent)
        {
            objectData["model"]["name"] = modelComponent->getModel()->getModelName();
        }

        //PHYSICS
        auto* rigidBody =object->GetComponent<HUNT::HUNTRigidBodyComponent>();
        if (rigidBody)
        {
            objectData["physics"]["motionType"] =static_cast<int>(rigidBody->GetMotionType());

            auto extent = rigidBody->GetBoxHalfExtent();

            objectData["physics"]["halfExtent"] = {
                extent.x,
                extent.y,
                extent.z
            };
        }



        sceneData["objects"].push_back(objectData);
    }

    std::filesystem::path scenePath(filepath);

    //
    std::error_code error;
    std::filesystem::create_directories(scenePath.parent_path(), error);

    if (error) {
        return false;
    }

    std::ofstream file(scenePath);

    if (!file.is_open()) {
        return false;
    }

    file << sceneData.dump(4);

    return file.good();
}

bool SceneSerializer::LoadScene(HUNT::Scene& scene, const std::string& filepath)
{
    

    std::ifstream file(filepath);

    if (!file.is_open()) {
        return false;
    }
    json sceneData;

    try
    {
        file >> sceneData;
    }
    catch (const json::parse_error&)
    {
        return false;
    }

    if (!sceneData.contains("objects") || !sceneData["objects"].is_array())
    {
        return false;
    }

    //CLEAR EXISTING OBJECTS
    scene.ClearObjects();

    for (const auto& objectData : sceneData["objects"])
    {
        auto* object = scene.CreateObject();

        //ID
        if (objectData.contains("id"))
        {
            object->SetID(objectData["id"].get<uint64_t>());

        }
        // NAME
        if (objectData.contains("name"))
        {
            object->SetName(objectData["name"].get<std::string>());
        }
        //TRANSFORM
        if (objectData.contains("transform"))
        {
            auto* transform =object->GetComponent<HUNT::HUNTTransformComponent>();

            const auto& transformData = objectData["transform"];

            if (transformData.contains("position"))
            {
                transform->position = HUNT::float3(
                    transformData["position"][0].get<float>(),
                    transformData["position"][1].get<float>(),
                    transformData["position"][2].get<float>()
                );
            }

            if (transformData.contains("rotation"))
            {
                transform->rotation = HUNT::quat(
                    transformData["rotation"][0].get<float>(),
                    transformData["rotation"][1].get<float>(),
                    transformData["rotation"][2].get<float>(),
                    transformData["rotation"][3].get<float>()
                );
            }

            if (transformData.contains("scale"))
            {
                transform->scale = HUNT::float3(
                    transformData["scale"][0].get<float>(),
                    transformData["scale"][1].get<float>(),
                    transformData["scale"][2].get<float>()
                );
            }
        }
        //
        // 
        // 
        // HUNT::Texture* texture = GetTexture(name);
        //material.SetTexture(texture);
        //MESH
        //if its in the json
        if (objectData.contains("mesh") &&objectData["mesh"].contains("name"))
        {
            //get it from the asset manager
            std::string meshName =objectData["mesh"]["name"].get<std::string>();
            HUNT::Mesh* mesh = scene.GetSceneAssets()->GetMesh(meshName);

            //set it
            if (mesh)
            {
                //mesh
                auto* meshComponent =object->AddComponent<HUNT::HUNTMeshComponent>();
                meshComponent->SetMesh(mesh);
      
            }
            else
            {
                std::cerr << "Failed to load mesh: "<< meshName << '\n';
            }
        }

        // MATERIAL / TEXTURE
        //if its in the json
        if (objectData.contains("material") &&objectData["material"].contains("texture"))
        {
            //get it from the asset manager
            std::string textureName =objectData["material"]["texture"].get<std::string>();
            HUNT::Texture* texture =scene.GetSceneAssets()->GetTexture(textureName);
            //set it
            if (texture)
            {
                auto* meshComponent =object->GetComponent<HUNT::HUNTMeshComponent>();

                if (meshComponent)
                {
                    meshComponent->GetMaterial().SetTexture(texture,textureName);

                }
            }
            else
            {
                std::cerr << "Failed to load texture: "<< textureName << '\n';
            }
        }


        //MODEL
        if (objectData.contains("model") && objectData["model"].contains("name"))
        {
            std::string modelName =objectData["model"]["name"].get<std::string>();

            HUNT::Model* model =scene.GetSceneAssets()->GetModel(modelName);

            if (model)
            {
                auto* modelComponent =object->AddComponent<HUNT::HUNTModelComponent>();

                modelComponent->setModel(model);
            }
            else
            {
                std::cerr << "Failed to load model: "<< modelName << '\n';
            }
        }

        //PHYSICS
        if (objectData.contains("physics"))
        {
            const auto& physicsData = objectData["physics"];
            auto* transform =object->GetComponent<HUNT::HUNTTransformComponent>();

            auto* rigidBody =object->AddComponent<HUNT::HUNTRigidBodyComponent>();

            rigidBody->SetTransform(transform);

            rigidBody->SetMotionType(static_cast<JPH::EMotionType>(physicsData["motionType"].get<float>()));

            rigidBody->SetBoxHalfExtent(
                HUNT::float3(
                    physicsData["halfExtent"][0].get<float>(),
                    physicsData["halfExtent"][1].get<float>(),
                    physicsData["halfExtent"][2].get<float>()
                )
            );
        }

    }
        scene.InitialisePhysicsBodies();

    return true;
}

