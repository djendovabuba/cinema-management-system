#include "CinemaSystem.h"

int main() {
    CinemaSystem system;
  //  system.run();
  //  return 0;
    CinemaSystem cinema;
    std::ifstream in("cinema.bin", std::ios::binary);
    if (in.is_open()) {
        cinema.loadFromFile(in);
       /* for (int i = 0; i < system.getUserCount(); ++i) {
            const User* u = system.getUserAt(i);
            std::cout << "User " << i << ": username = " << u->getUsername()
                << ", password = " << u->getPassword() << "\n";
        }*/
        in.close();
    }

    bool hasAdmin = false;
    for (int i = 0; i < cinema.getUserCount(); ++i) {
        if (cinema.getUserAt(i)->isAdmin()) {
            hasAdmin = true;
            break;
        }
    }

    bool hasTester = false;
    for (int i = 0; i < cinema.getUserCount(); ++i) {
        if (std::strcmp(cinema.getUserAt(i)->getUsername(), "tester") == 0) {
            hasTester = true;
            break;
        }
    }

  /*if (!hasAdmin && !hasTester) {
        User* admin = new User("tester", "test", 100.0, true);
        cinema.addUser(admin);
        std::cout << "[INFO] Admin account (tester/test) was added.\n";

        std::ofstream out("cinema.bin", std::ios::binary);
        if (out.is_open()) {
            cinema.saveToFile(out);
            out.close();
        }
    }*/
    for (int i = 0; i < cinema.getUserCount(); ++i) {
        const User* u = cinema.getUserAt(i);
        std::cout << "[DEBUG] " << u->getUsername()
            << " | isAdmin: " << (u->isAdmin() ? "true" : "false") << "\n";
    }

    cinema.run();
    return 0;
}