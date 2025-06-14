#pragma once
#ifndef COMMAND_FACTORY_H
#define COMMAND_FACTORY_H

#include "Command.h"

class CommandFactory {
public:
    static Command* createCommand(const char* name);
};

#endif