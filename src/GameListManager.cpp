/*
 * Original code was contributed by Macs. Thanks Macs!
 */
#include <string>
#include <cstring>

#include "GameListManager.h"
#include "Logger.h"
#include "Dajoho.h"
#include "MD5.h"

void GameListManager::parseGameList() {
    Logger logger;

    currentPosition = 4;
    Game2 game2{};
    Game1 game1{};

    if ((rp = fopen(addGameFile.c_str(), "rb")) != nullptr) {
        fread(&numberOfGames, 1, 4, rp);
        logger.log("Total: " + std::to_string(numberOfGames));
        for (int i=0; i < numberOfGames; i++) {
            if (!environment.isEarlyDX12() && !environment.isLateDX12() && dajoho::file_exists("/usr/bin/fba")) {
                fread(&game2, sizeof(game2), 1, rp);
                logger.log(std::to_string(game2.coreType) + "|" + game2.rom + "|" + game2.label);
            } else {
                fread(&game1, sizeof(game1), 1, rp);
                logger.log(std::to_string(game1.coreType) + "|" + game1.rom + "|" + game1.label);
            };
        }
        logger.log(std::to_string(ftell(rp)));
        currentPosition = ftell(rp);
        fclose(rp);
    }
}

GameListManager::GameListManager() {
    parseGameList();
}

std::string GameListManager::addGameToList(std::string const &romFolder, std::string const &romName, std::string const &suffix) {
    if ((wp = fopen(addGameFile.c_str(), "rb+")) != nullptr) {
        fseek(wp, currentPosition, SEEK_SET);

        std::string romHash = GetMD5String(romFolder + "/" + romName).substr(0, 4);

        std::string dbRomPath = "../../../tmp/" + romHash;  //WORKING FOR USB

        std::string romTitlePre;
        if (romName.substr(romName.length() - 3, 3) == ".sh") {
            romTitlePre = romName.substr(0, romName.length() - 3);
        } else {
            romTitlePre = romName.substr(0, romName.length() - 4);
        }
        std::string romTitle = romTitlePre + " ("+suffix+")";
        if (!environment.isEarlyDX12() && !environment.isLateDX12() && dajoho::file_exists("/usr/bin/fba")) {
            Game2 game{};
            game.coreType = 512;
            strcpy(game.rom, dbRomPath.c_str());
            strcpy(game.label, romTitle.c_str());
            fwrite(&game, 1, sizeof(game), wp);
            //system("touch MENU_STRUCTURE2");
        } else {
            Game1 game{};
            game.coreType = 2;
            strcpy(game.rom, dbRomPath.c_str());
            strcpy(game.label, romTitle.c_str());
            fwrite(&game, 1, sizeof(game), wp);
            //system("touch MENU_STRUCTURE1");
        }
        numberOfGames++;
        currentPosition = ftell(wp);
        fseek(wp, 0, SEEK_SET);
        fwrite(&numberOfGames, 1, 4, wp);
        fclose(wp);
        return romHash;
    }
    return "";
}



