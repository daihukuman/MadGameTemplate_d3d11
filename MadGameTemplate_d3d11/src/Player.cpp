#include "Player.h"
#include "Vertex.h"

#include "DXUtil.h"

#include <cassert>

#include <format>

#define SPEED 1500

Player::Player() {};

Player::~Player() {
    
}

void Player::Spawn() {

    

}

void Player::Think(float deltatime) {
    if (Shared_data::Input::keys[VK_UP]){
        y -= SPEED * deltatime;
    }
    if (Shared_data::Input::keys[VK_DOWN]){
        y += SPEED * deltatime;
    }
    if (Shared_data::Input::keys[VK_LEFT]){
        x -= SPEED * deltatime;
    }
    if (Shared_data::Input::keys[VK_RIGHT]){
        x += SPEED * deltatime;
    }
    texture.SetPosition((x / 1920) * 2 - 1, (y / 1080) * 2 - 1);
}

void Player::Render() {

    texture.Render();

}