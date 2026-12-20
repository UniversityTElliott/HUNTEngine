
#pragma once
#include "HUNTBaseComponent.h"
#include <cstdint>

#include <HUNT/Graphics/HUNTMesh/MeshData.h>

#include <HUNT/Graphics/Renderer.h>
#include <cstdio>
namespace HUNT {

    class HUNTMeshComponent : public HUNTBaseComponent
    {
    public:
        HUNTMeshComponent() = default;
   
         ~HUNTMeshComponent() = default;
         void Init() final{

        };
         void Update(float dt) final {

        };
         void FixedUpdate() final {

        };
         void Render(Renderer& rendererIn, const HUNT::mat4& worldMatrix) final{
             rendererIn.Render(*mesh,material,worldMatrix);
         }



         Mesh& GetMesh()
         {
             return *mesh;
         }
         void SetMesh(HUNT::Mesh* newMesh,std::string meshNameIn = "NULL")
         {
             mesh = newMesh;

             if (mesh)
             {
                 material = mesh->GetMaterial();
             }
             if (meshNameIn != "NULL") {
                 meshName = meshNameIn;
             }
             else {
                 meshName = "NULL";
             }
         }

         HUNT::Material& GetMaterial()
         {
             return material;
         }

         void SetMaterial(const HUNT::Material& materialIn)
         {
             material = materialIn;
             
         }


         const std::string& GetAssetName() const
         {
             return mesh->GetName();
         }
        

    private:

        HUNT::Mesh* mesh = nullptr;
        std::string meshName;
        HUNT::Material material; //give each meshComp its own material so each item can have its own texture but be made with a default

        
    };

}
