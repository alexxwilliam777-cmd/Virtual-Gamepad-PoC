#pragma once
#include <cstdint>

using namespace std;

struct ControllerState {
    uint16_t buttons;    
    uint8_t leftTrigger;   
    uint8_t rightTrigger;  
    int16_t leftThumbX;  
    int16_t leftThumbY;    
    int16_t rightThumbX;   
    int16_t rightThumbY;   
};

const uint16_t BTN_DPAD_UP    = 0x0001;
const uint16_t BTN_DPAD_DOWN  = 0x0002;
const uint16_t BTN_DPAD_LEFT  = 0x0004;
const uint16_t BTN_DPAD_RIGHT = 0x0008;
const uint16_t BTN_Y          = 0x0010;
const uint16_t BTN_B          = 0x0020;
const uint16_t BTN_A          = 0x0040;
const uint16_t BTN_X          = 0x0080;