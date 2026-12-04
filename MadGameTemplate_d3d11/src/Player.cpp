#include "Player.h"
#include "Vertex.h"

#include "DXUtil.h"

#include <cassert>

#include <format>

#define SPEED 1000

Player::Player() {};

Player::~Player() {
    
}

void Player::Spawn() {

    

}

void Player::Think(float deltatime) {
    printf("x: %f y: %f\n", (x / 1920) * 2 - 1, 1.0f - (y / 1080.0f) * 2.0f);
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
    texture.SetPosition((x / 1920) * 2 - 1, 1.0f - (y / 1080.0f) * 2.0f);
}

void Player::Render() {

    texture.Render();

}