

#include <HUNTGame/Game.h>
#include <HUNT/Graphics/Renderer.h>
#include <HUNT/Input/InputHandler.h>

#include <HUNT/SceneHandler.h>

#include <HUNTGame/MainScene.h>
#include <HUNTGame/TutorialScene.h>
#include <HUNT/AssetHandler.h>

#include <algorithm>
#include <cmath>
#include <SDL3/SDL_log.h> //FOR TESTING

namespace HUNTgame {

    DemoGame::DemoGame(std::uint8_t red, std::uint8_t green, std::uint8_t blue) noexcept
        : red_(red), green_(green), blue_(blue) {
    }

    bool DemoGame::Start(HUNT::Engine& engine) {
        //Makes and sets main scene
        engine.GetSceneHandler().CreateScene<MainScene>();
        engine.GetSceneHandler().CreateScene<TutorialScene>(); //add scene names

        return true;
    }
  
 
    void DemoGame::FixedUpdate(HUNT::Engine& engine, float seconds) {

    }

    void DemoGame::HandleInput(HUNT::Engine& engine)
    {
      
    }

    void DemoGame::Render(HUNT::Engine& engine) {
        
    }

    void DemoGame::Stop(HUNT::Engine&) {}

}
//TODO NEXT
//OTHER PROJECTS


//1. A way to save and load scenes. 
// 2. A way to dynamically add objects with buttons in the scene. 
// 3. A way to see all assets and apply the to things. 
// 4. A way to move objects around like blender (could use the 
// 
// 
// fork that adds blender esque stuff)
