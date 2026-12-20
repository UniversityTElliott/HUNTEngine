
#include <HUNT/Editor/EditorUI.h>
#include <HUNT/Math/float2.h>
#include <HUNT/Graphics/Renderer.h>
#include <HUNT/Scene/Scene.h>
#include <HUNT/SceneHandler.h>
#include "HUNT/Scene/SceneSerializer.h"

#include <HUNT/Objects/Components/HUNTMeshComponent.h>
#include <HUNT/Objects/Components/HUNTModelComponent.h>
#include <imgui.h>

namespace HUNT {

    struct EditorUI::Impl
    {
        Renderer* renderer;
        SceneHandler* sceneHandler;
        std::string sceneMessage;
        //Shows what objects we selected for the unity style editor
        HUNTObject* selectedObject = nullptr;
        std::string selectedTextureName;

        explicit Impl(Renderer* renderer, SceneHandler* sceneHandler)
            : renderer(renderer),
            sceneHandler(sceneHandler)
        {
        }
    };


    EditorUI::EditorUI(Renderer* renderer, SceneHandler* sceneHandler)
        : impl_(std::make_unique<Impl>(renderer, sceneHandler))
    {
    }
    EditorUI::~EditorUI() = default;
    //Using imgui vec2 cuz I dont wanna write a wrapper
    //TODO MAYBE WRITE A WRAPPER FOR IT BUT ITS BACKEND SO IDK
    void EditorUI::BuildUI() {

        ImGuiViewport* mainViewport = ImGui::GetMainViewport();

        ImGui::SetNextWindowPos(mainViewport->WorkPos);
        ImGui::SetNextWindowSize(mainViewport->WorkSize);

        ImGuiWindowFlags windowFlags = ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoBringToFrontOnFocus;

        ImGui::Begin("HUNT Editor", nullptr, windowFlags);

        if (ImGui::Button("Save Scene"))
        {
            auto* scene = impl_->sceneHandler->GetCurrentScene();
            auto sceneName = impl_->sceneHandler->GetCurrentScene()->GetName();

            if (scene)
            {
                //cba to use real fileopath
                std::string filepath = "Scenes/" + scene->GetName() + ".hscene";
                if (SceneSerializer::SaveScene(*scene, filepath))
                {
                    impl_->sceneMessage = "Scene saved successfully!";
                }
                else
                {
                    impl_->sceneMessage = "Failed to save scene!";
                }
            }
        }

        ImGui::SameLine();

        if (ImGui::Button("Load Scene"))
        {
            auto* scene = impl_->sceneHandler->GetCurrentScene();
            

            if (scene)
            {
                //reset chosen object prevents crashess
                impl_->selectedObject = nullptr;
                std::string filepath = "Scenes/" + scene->GetName() + ".hscene";
                if (SceneSerializer::LoadScene(*scene, filepath))
                {
                    impl_->sceneMessage = "Scene loaded successfully!";
                }
                else
                {
                    impl_->sceneMessage = "Failed to load scene!";
                }
            }
        }

        ImGui::SameLine();

        ImGui::Text("%s", impl_->sceneMessage.c_str());

        ImGui::Separator();

        ImVec2 available = ImGui::GetContentRegionAvail();

        // Layout proportions
        float leftWidth = available.x * 0.18f;
        float rightWidth = available.x * 0.20f;

        float bottomHeight = available.y * 0.30f;
        float topHeight = available.y - bottomHeight;

        //ACtual UI

        ImGui::BeginChild("TopSection", ImVec2(available.x, topHeight), ImGuiChildFlags_Borders);

        //Hierarchy
        ImGui::BeginChild("Object List", ImVec2(leftWidth, topHeight), ImGuiChildFlags_Borders);
        DrawHierarchy();
        ImGui::EndChild();
        ImGui::SameLine();

        //Viewport
        ImGui::BeginChild("Viewport", ImVec2(available.x - leftWidth - rightWidth, topHeight), ImGuiChildFlags_Borders);
        DrawViewport();
        ImGui::EndChild();
        ImGui::SameLine();

        // RIGHT: Inspector
        ImGui::BeginChild("Inspector", ImVec2(rightWidth, topHeight), ImGuiChildFlags_Borders);
        DrawInspector();
        ImGui::EndChild();
        ImGui::EndChild();


        ImGui::BeginChild("BottomPanel", ImVec2(available.x, bottomHeight), ImGuiChildFlags_Borders);
        DrawMiscArea();
        ImGui::EndChild();
        ImGui::End();

    }

    void EditorUI::DrawHierarchy()
    {
        ImGui::Text("Hierarchy");
        ImGui::Separator();

        Scene* currentScene =
            impl_->sceneHandler->GetCurrentScene();

        if (currentScene == nullptr)
        {
            ImGui::Text("No active scene");
            return;
        }

        const auto& objects = currentScene->GetObjects();

        for (const auto& object : objects)
        {
            HUNTObject* objectPtr = object.get();

            bool isSelected = (impl_->selectedObject == objectPtr);

            ImGui::PushID(objectPtr->GetID());
            //CHANGE THIS TO NAME IF I ADD IT
            std::string label = objectPtr->GetName();
           

            if (ImGui::Selectable(label.c_str(), isSelected))
            {
                impl_->selectedObject = objectPtr;
            }

            ImGui::PopID();
        }
    }

    void EditorUI::DrawViewport()
    {
        ImGui::BeginChild("Viewport");

        ImVec2 viewportSize = ImGui::GetContentRegionAvail();

        // Tell the renderer how large the viewport is.

        impl_->renderer->SetViewportSize(viewportSize.x, viewportSize.y);

        SDL_GPUTexture* viewportTexture = impl_->renderer->GetViewportTexture();

        if (viewportTexture != nullptr)
        {
            ImGui::Image((ImTextureID)viewportTexture, viewportSize);
        }

        ImGui::EndChild();

    }

    void EditorUI::DrawInspector()
    {

        ImGui::Text("Inspector");
        ImGui::Separator();


        //get current
        Scene* currentScene = impl_->sceneHandler->GetCurrentScene();

        if (!currentScene)
        {
            //if its empty tell user and avoid pointer issues
            impl_->selectedObject = nullptr;
            ImGui::Text("No active scene");
            return;
        }

        //If nothing selected leave empty
        if (impl_->selectedObject == nullptr)
        {
            ImGui::Text("No object selected");
            return;
        }

        //If something is selected show ID
        ImGui::Text("Object ID: %d", impl_->selectedObject->GetID());

        ImGui::Separator();

        //Show all components
        //Transform
        ImGui::Text("Transform");
        ImGui::Separator();

        // Get the selected object's Transform
        auto* transform = impl_->selectedObject->GetComponent<HUNTTransformComponent>();
        auto* rb = impl_->selectedObject->GetComponent<HUNTRigidBodyComponent>();
        auto* model = impl_->selectedObject->GetComponent<HUNTModelComponent>();
        if (transform == nullptr)
        {
            ImGui::Text("No Transform component!");
            return;
        }
            bool transformChanged = false;
        if (model or (rb && rb->GetMotionType() != JPH::EMotionType::Static)) {
            //POSITION
            if (ImGui::DragFloat3("Position", &transform->position.x, 0.1f))
            {
                transformChanged = true;
            }
            //ROTATION
            HUNT::quat rotation = glm::normalize(transform->rotation);
            float angle = glm::degrees(glm::angle(rotation));
            float3 axis = glm::axis(rotation);
            //MAke sure no weird angles
            if (angle < 0.001f)
            {
                axis = float3(0.0f, 1.0f, 0.0f);
            }

            if (ImGui::SliderFloat3("Rotation Axis", &axis.x, -1.f, 1.f))
            {
                axis = glm::normalize(axis);
                transform->rotation = glm::angleAxis(glm::radians(angle), axis);
                transformChanged = true;
            }

            if (ImGui::SliderFloat("Rotation Angle", &angle, 0.1f, 359.9f))
            {
                transform->rotation = glm::angleAxis(glm::radians(angle), glm::normalize(axis));
                transformChanged = true;
            }

            //SCALE
            if (ImGui::DragFloat3("Scale (Does not change physics)", &transform->scale.x, 0.1f))
            {
                transformChanged = true;
            }
        }
        //PHYSICS
       // auto* rb = impl_->selectedObject->GetComponent<HUNTRigidBodyComponent>();
        if (rb && transformChanged)
        {
            auto* scene = impl_->sceneHandler->GetCurrentScene();

            if (scene)
            {
                //Clunky implement but ONLY LET THE USER CHANGE NON STATIC OBJECS
                auto& bodyInterface = scene->GetPhysicsWorld()->GetPhysicsSystem()->GetBodyInterface();
                if (bodyInterface.GetMotionType(rb->GetBodyID()) != JPH::EMotionType::Static)
                {
                    scene->GetPhysicsWorld()->SetBodyTransform(rb, transform);
                }
            }
        }
        //APPLY LOADED TEXTURES
        ImGui::Separator();
        ImGui::Text("Texture Assignment");

        // Show currently selected texture
        if (impl_->selectedTextureName.empty())
        {
            ImGui::Text("Select a texture");
        }
        else
        {
            ImGui::Text("Selected Texture: %s", impl_->selectedTextureName.c_str());
        }

        //Apply selected texture
        if (ImGui::Button("Apply Texture"))
        {
            Scene* scene = impl_->sceneHandler->GetCurrentScene();

            if (scene && impl_->selectedObject && !impl_->selectedTextureName.empty())
            {
                AssetHandler* assets = scene->GetSceneAssets();

                if (assets)
                {
                    //get texs
                    Texture* texture = assets->GetTexture(impl_->selectedTextureName);

                    if (texture)
                    {
                        //get mesh comp
                        HUNTMeshComponent* meshComponent =impl_->selectedObject->GetComponent<HUNTMeshComponent>();

                        if (meshComponent)
                        {
                            //get data
                            Mesh& mesh = meshComponent->GetMesh();
                            //set tex and texname
                            meshComponent->GetMaterial().SetTexture(texture,impl_->selectedTextureName);
  
                           

                            impl_->sceneMessage = "Texture aplied";
                        }
                        else
                        {
                            impl_->sceneMessage = "Model/No mesh component";
                        }
                    }
                    else
                    {
                        impl_->sceneMessage = "Texture not found";
                    }
                }
            }
        }

        // Display feedback
        if (!impl_->sceneMessage.empty())
        {
            ImGui::TextWrapped("%s", impl_->sceneMessage.c_str());
        }
    }

    void EditorUI::DrawMiscArea()
    {
        if (ImGui::BeginTabBar("AssetBrowserTabs"))
        {
            //TEXTURES TAB
            if (ImGui::BeginTabItem("Textures"))
            {
                DrawTextureBrowser();
                ImGui::EndTabItem();
            }

            ImGui::EndTabBar();
        }
    }
    void EditorUI::DrawTextureBrowser()
    {
        //Get all nessecary compoents for the asset library
        Scene* scene = impl_->sceneHandler->GetCurrentScene();
        if (!scene)
        {
            return;
        }

        AssetHandler* assets = scene->GetSceneAssets();
        if (!assets)
        {
            ImGui::Text("No Asset Handler");
            return;
        }

        const auto& textures = assets->GetTextureList();
        ImGui::Text("Loaded Textures: %zu", textures.size());
        ImGui::Separator();

        //settings
        float thumbnailSize = 80.0f;
        float spacing = 15.0f;
        float availableWidth = ImGui::GetContentRegionAvail().x;

        //calc how many thumbnails for horizontally
        int columns = std::max(1, static_cast<int>(availableWidth / (thumbnailSize + spacing)));

        //create grid
        ImGui::Columns(columns, nullptr, false);

        //loop thru all loaded textures
        for (const auto& [name, id] : textures)
        {
            Texture* texture = assets->GetTexture(name);

            if (!texture)
            {
                continue;
            }

            ImGui::PushID(name.c_str());

            //fetch the actual gpu texture
            SDL_GPUTexture* gpuTexture = texture->GetGPUTexture();

            //if the GPU texture exists, make an image of it and make it selectable
            if (gpuTexture)
            {

                ImGui::Image((ImTextureID)gpuTexture, ImVec2(thumbnailSize, thumbnailSize));

                if (ImGui::IsItemClicked())
                {
                    impl_->selectedTextureName = name;
                }

                if (impl_->selectedTextureName == name)
                {
                    ImGui::GetWindowDrawList()->AddRect(ImGui::GetItemRectMin(), ImGui::GetItemRectMax(), IM_COL32(255, 200, 50, 255), 0.0f, 0, 3.0f);
                }
            }
            else
            {
                //if not say invalid
                ImGui::Button("Invalid Texture", ImVec2(thumbnailSize, thumbnailSize));
            }
            //name
            ImGui::TextWrapped("%s", name.c_str());
            ImGui::NextColumn();
            ImGui::PopID();

        }
            //reset
            ImGui::Columns(1);
        }
    }

