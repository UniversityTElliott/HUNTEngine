
#pragma once

#include <cstdint>
#include <vector>
#include <HUNT/Graphics/HUNTMesh/Mesh.h>


namespace HUNT {

    class Model
    {
    public:
        Model() = default;
        explicit Model(std::vector<Mesh> meshesIn, std::string modelNameIn): modelMeshes(std::move(meshesIn))
        {
            modelName = modelNameIn;
        }
        ~Model() = default;
        std::vector<HUNT::Mesh>& getModelMeshes()
        {
            return modelMeshes;
        }
        std::string& getModelName()
        {
            return modelName;
        }

    private:

        
        std::vector<HUNT::Mesh> modelMeshes;
        std::string modelName;

    };

}
