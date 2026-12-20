#pragma once

enum class GameState {
    Menu,
    Playing,
    Pause,
    GameOver
};

class GameStateManager {
private:
    GameState currentState = GameState::Menu;
public:
    GameState GetState() const {
        return currentState;
    }

    void SetState(GameState newState) {
        currentState = newState;
    }
};