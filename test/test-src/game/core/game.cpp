
#include "game.hpp" 

// GameManager constructor sets up the window, intitializes constant variables, calls the random function, and makes scenes 
GameManager::GameManager()
    : mainWindow(Constants::VIEW_SIZE_X, Constants::VIEW_SIZE_Y, Constants::GAME_TITLE, Constants::FRAME_LIMIT) {
    introScreenScene = std::make_unique<introScene>(mainWindow.getWindow());
    gameScene = std::make_unique<gamePlayScene>(mainWindow.getWindow());
    gameSceneNext = std::make_unique<gamePlayScene2>(mainWindow.getWindow()); 

    log_info("\tGame initialized");
}

// runGame calls to createAssets from scenes and loops until window is closed to run scene events 
void GameManager::runGame() {
    try {     
        loadScenes(); 
        MetaComponents::clock.restart(); // don't count asset loading time as the first frame's deltaTime

        while (mainWindow.getWindow().isOpen()) {
            countTime();
            handleEventInput();
            runScenesFlags(); 
            resetFlags();
        }
        log_info("\tGame Ended\n"); 
            
    } catch (const std::exception& e) {
        log_error("Exception in runGame: " + std::string(e.what())); 
        mainWindow.getWindow().close(); 
    }
}

void GameManager::runScenesFlags(){
    if(!FlagSystem::flagEvents.gameEnd){
        if(FlagSystem::gameScene1Flags.sceneStart && !FlagSystem::gameScene1Flags.sceneEnd) gameScene->runScene();

        if(FlagSystem::gameSceneNextFlags.sceneStart  && !FlagSystem::gameSceneNextFlags.sceneEnd) gameSceneNext->runScene();
    }
}

void GameManager::loadScenes(){
    introScreenScene->createAssets(); 
    gameScene->createAssets();
    gameSceneNext->createAssets(); 
}

// countTime counts global time and delta time for scenes to later use in runScene 
void GameManager::countTime() {
    sf::Time frameTime = MetaComponents::clock.restart();
    MetaComponents::deltaTime = frameTime.asSeconds(); 
    MetaComponents::globalTime += MetaComponents::deltaTime;
}

/* handleEventInput takes in keyboard and mouse input. It modifies flagEvents and calls setMouseClickedPos in scene to 
pass in the position in screen where mouse was clicked */
void GameManager::handleEventInput() {
    sf::Event event;
    while (mainWindow.getWindow().pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            log_info("Window close event detected.");
            FlagSystem::flagEvents.gameEnd = true;
            mainWindow.getWindow().close();
            return; 
        }
        if (event.type == sf::Event::Resized){ 
            if (event.size.height > 0) { // minimizing can report a height of 0
                float aspectRatio = static_cast<float>(event.size.width) / event.size.height;
                // keep the current center so resizing doesn't snap the camera back to (0, 0)
                MetaComponents::view.setSize(Constants::VIEW_SIZE_X, Constants::VIEW_SIZE_X / aspectRatio);
            }
        }
        if (event.type == sf::Event::KeyPressed) {
            switch (event.key.code) {
                case sf::Keyboard::A:
                    FlagSystem::flagEvents.aPressed = true;
                    break;
                case sf::Keyboard::S:
                    FlagSystem::flagEvents.sPressed = true;
                    break;
                case sf::Keyboard::W:
                    FlagSystem::flagEvents.wPressed = true;
                    break;
                case sf::Keyboard::D:
                    FlagSystem::flagEvents.dPressed = true;
                    break;
                case sf::Keyboard::B:
                    FlagSystem::flagEvents.bPressed = true;
                    break;
                case sf::Keyboard::Space:
                    FlagSystem::flagEvents.spacePressed = true;
                    break;
                default:
                    break;
            }
        }
        if (event.type == sf::Event::KeyReleased){
            // only clear the key that was released so other held keys keep working.
            // spacePressed is left alone: physics::jump clears it when the jump finishes
            switch (event.key.code) {
                case sf::Keyboard::A:
                    FlagSystem::flagEvents.aPressed = false;
                    break;
                case sf::Keyboard::S:
                    FlagSystem::flagEvents.sPressed = false;
                    break;
                case sf::Keyboard::W:
                    FlagSystem::flagEvents.wPressed = false;
                    break;
                case sf::Keyboard::D:
                    FlagSystem::flagEvents.dPressed = false;
                    break;
                case sf::Keyboard::B:
                    FlagSystem::flagEvents.bPressed = false;
                    break;
                default:
                    break;
            }
        }
        if (event.type == sf::Event::MouseButtonPressed) {
            FlagSystem::flagEvents.mouseClicked = true;
            sf::Vector2f worldPos = mainWindow.getWindow().mapPixelToCoords({event.mouseButton.x, event.mouseButton.y}, MetaComponents::view);
            MetaComponents::mouseClickedPosition_i = static_cast<sf::Vector2i>(worldPos);
            MetaComponents::mouseClickedPosition_f = worldPos; 
        }
    }
}

void GameManager::resetFlags(){
    FlagSystem::flagEvents.mouseClicked = false;
}

