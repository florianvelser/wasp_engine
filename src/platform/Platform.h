#pragma once
#include "platform/Display.h"
#include "platform/Input.h"

class Platform
{
public:
    virtual ~Platform() = default;

    virtual Display& display() = 0;
    virtual Input& input() = 0;
};