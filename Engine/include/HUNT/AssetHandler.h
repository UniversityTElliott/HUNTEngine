#pragma once
#include <vector>
#include <string>
#include <map>
#include <iostream>
#include <unordered_map>



namespace HUNT
{
	//IDk if I like this impl stuff ASK GAZ WHY/SHOUYLD KEEP?
	class Renderer;
	class Texture;
	class Mesh;
	class Material;
	class Model;
	class MeshData;
	class Material;


	class AssetHandler
	{
	public:
		 AssetHandler(Renderer* renderer);
		~AssetHandler();

		//Loads single mesh models.
		 void LoadTextureToAssetHandler(const char* path, std::string name);
		 void LoadModelToAssetHandler(const char* path, std::string name);
		 void LoadMeshToAssetHandler(MeshData meshDataIn, Material materialIn, std::string name);
		 //All of these are pointers as they are owned HERE or by RENDERER and everything else just peeks at them
		 Texture* GetTexture(const std::string& name);
		 Model* GetModel(const std::string& name);
		 Mesh* GetMesh(const std::string& name);
		 //Getter for the UI part
		 const std::unordered_map<std::string, uint32_t>& GetTextureList() const;
		 const std::vector<std::unique_ptr<Model>>& GetModelList() const;
		 const std::vector<std::unique_ptr<Mesh>>& GetMeshList() const;

	private:

		struct Impl;
		std::unique_ptr<Impl> impl_;

	};
}
