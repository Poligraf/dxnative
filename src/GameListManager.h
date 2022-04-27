/*
 * Original C code was contributed by Macs. Thanks Macs!
 * Ported to C++ and modified for use within Pandory.
 */
#ifndef DXNATIVE_GAMELISTMANAGER_H
#define DXNATIVE_GAMELISTMANAGER_H

#include "Environment.h"

class GameListManager {
protected:
    Environment environment;
    std::string addGameFile = "/tmp/addgame_list";
    int numberOfGames = 0;
    FILE *rp{},*wp{};
    long currentPosition{};
    struct Game2 {
        uint16_t coreType;
        char rom[20];
        char label[128];
    };
    struct Game1 {
        uint8_t coreType;
        char rom[20];
        char label[128];
    };
    void parseGameList();
public:
    GameListManager();
    std::string addGameToList(std::string const &romFolder, std::string const &romName, std::string const &suffix);
};
#endif //DXNATIVE_GAMELISTMANAGER_H
