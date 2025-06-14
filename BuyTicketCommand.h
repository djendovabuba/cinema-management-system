#pragma once
#ifndef BUY_TICKET_COMMAND_H
#define BUY_TICKET_COMMAND_H

#include "Command.h"

class BuyTicketCommand : public Command {
public:
    void execute(std::stringstream& args, CinemaSystem& system) override;
};

#endif