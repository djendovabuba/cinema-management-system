#include "CommandFactory.h"

#include "LoginCommand.h"
#include "RegisterCommand.h"
#include "LogoutCommand.h"
#include "ListMoviesCommand.h"
#include "BuyTicketCommand.h"
#include "ListTicketsCommand.h"
#include "ListHistoryCommand.h"
#include "RateMovieCommand.h"
#include "AddMovieCommand.h"
#include "OpenHaulCommand.h"
#include "RemoveMovieCommand.h"
#include "CloseHaulCommand.h"
#include "UpdateMovieTitleCommand.h"
#include "UpdateMovieHaulCommand.h"
#include "ListUserHistoryCommand.h"
#include "ListUserTicketsCommand.h"
#include "ListUsersCommand.h"
#include "RemoveUserCommand.h"
#include "ExitCommand.h"

Command* CommandFactory::createCommand(const char* name) {
    if (std::strcmp(name, "login")==0) return new LoginCommand();
    if (std::strcmp(name, "register") == 0) return new RegisterCommand();
    if (std::strcmp(name, "logout") == 0) return new LogoutCommand();
    if (std::strcmp(name, "list-movies") == 0) return new ListMoviesCommand();
    if (std::strcmp(name, "buy-ticket") == 0) return new BuyTicketCommand();
    if (std::strcmp(name, "list-tickets") == 0) return new ListTicketsCommand();
    if (std::strcmp(name, "list-history") == 0) return new ListHistoryCommand();
    if (std::strcmp(name, "rate-movie") == 0) return new RateMovieCommand();
    if (std::strcmp(name, "add-movie") == 0) return new AddMovieCommand();
    if (std::strcmp(name, "open-haul") == 0) return new OpenHaulCommand();
    if (std::strcmp(name, "remove-movie") == 0) return new RemoveMovieCommand();
    if (std::strcmp(name, "close-haul") == 0) return new CloseHaulCommand();
    if (std::strcmp(name, "update-movie-title") == 0) return new UpdateMovieTitleCommand();
    if (std::strcmp(name, "update-movie-haul") == 0) return new UpdateMovieHaulCommand();
    if (std::strcmp(name, "list-user-history") == 0) return new ListUserHistoryCommand();
    if (std::strcmp(name, "list-user-tickets") == 0) return new ListUserTicketsCommand();
    if (std::strcmp(name, "list-users") == 0) return new ListUsersCommand();
    if (std::strcmp(name, "remove-user") == 0) return new RemoveUserCommand();
    if (std::strcmp(name, "exit") == 0) return new ExitCommand();
    return nullptr;
}