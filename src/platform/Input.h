#pragma once

class Input
{
public:
    virtual ~Input() = default;

    virtual void update() = 0;

    virtual bool quitRequested() const = 0;
};