#include "DXNative.h"
#include "Dajoho.h"
#include "RomFolderTransmogrifier.h"
#include "CustomRomInfo.h"
#include <iostream>
#include <string>
#include <unistd.h>

DXNative::DXNative(int i, char **pString) {
    args = CommandLineArguments(i, pString);
}

void DXNative::main() {
    std::string currentResolution = emulatorSettings.getCurrentResolution();
    std::string menuMusic = settingsManager.getSetting("menuMusic");
    logger.log("CURRENT-RESOLUTION: " + currentResolution);
    logger.log("ARGUMENTS SENT:" + args.getAllAsString());

    std::string remainingArguments;
    for (int i = 2; i < args.getArgumentCount(); ++i) {
        remainingArguments.append(std::string(args.getArgument(i)));
    }

    std::string mode = args.getArgument(1);
    romData customRomData;

    if (menuMusic == "true") {

        tools.shell("killall mplayer");
        if (mode == "deletepipes") {
            while (true) {
                if (dajoho::file_exists("/tmp/quitpipes")) {
                    unlink("/tmp/quitpipes");
                    exit(0);
                }
                //tools.shell("rm -f /tmp/pipes");
                unlink("/tmp/pipes");
                usleep(100);
            }
        }

        if (mode == "music") {
            system("cd $(cat /tmp/pandory_root)");
            std::string loopCount = settingsManager.getSetting("musicSleepLimit");
            int musicCount = 0;
            long limit = 10;
            if (!loopCount.empty()) {
                char *ptr;
                limit = std::strtol(loopCount.c_str(), &ptr, 10);
            }
            if (musicCount < limit) {
           //     if (dajoho::file_exists("/tmp/retro_tmp")) {
                    // quit if a game is started
             //       logger.log("Exiting because retro_tmp was present");
               //     sleep(20);
                 //   exit(0);
                //}

                // make a playlist as long as the music limit
                tools.shell("rm -f /tmp/pandory_tracks");
                for (int i=0;i<limit;i++) {
                    tools.shell("cd music && ls | sed -n \"$((RANDOM%$(ls | wc -l)+1))p\" > /tmp/pandory_track");
                    tools.shell("echo $(pwd)/music/$(cat /tmp/pandory_track) >> /tmp/pandory_tracks");
                }

                tools.shell("cat /tmp/pandory_tracks");
                std::string mplayerPort;
                std::string volume = settingsManager.getSetting("musicVolume");
                if (volume.empty()) {
                    volume = "100";
                }
                if (emulatorSettings.hdmiConnected()) {
                    mplayerPort = "-ao alsa:device=hdmi";
                } else {
                    mplayerPort = "-ao alsa:device=internal";
                }
                tools.shell(std::string("sleep 2 && mplayer -slave -idle -softvol -volume "+volume+" "+mplayerPort+" -playlist /tmp/pandory_tracks 2>&1").c_str());
                musicCount++;
            }
        }
    }

    if (mode == "gamemenu") {
        // unmount any bindmounted zips
        tools.shell(R"(find /tmp -name "*.zip" -exec umount {} \;)");
        // delete all zip "folders" (used for ports)
        tools.shell(R"(find /tmp -type d -name "*.zip" -exec rm -rf "{}" \;)");
        // rename any moved *.zip.dat files back to zip
        tools.shell(R"(find /tmp -name "*.zip.dat" -exec bash -c 'mv "$1" "${1%.zip.dat}.zip"' - '{}' \;)");
        // cleanup. needed for running stock roms after running a custom rom
        if (dajoho::file_exists("/tmp/pandory_custom")) {
            tools.shell("busybox rm -f /tmp/pandory_rom 2>&1");
            tools.shell("busybox rm -f /tmp/pandory_custom 2>&1");
            tools.shell("busybox rm -f /tmp/retro_tmp 2>&1");
        }

        logger.log("STARTING GAMEMENU");

        if (!dajoho::file_exists("/tmp/pandory.done")) {
            if (dajoho::file_exists("/sdcard/roms_pandory") && dajoho::file_exists("/media/usb0/roms_pandory")) {
                bindMounter.mount("/media/usb0/roms_pandory/", "/sdcard/roms_pandory");
            }


            logger.log("[UDISK_SIMULATOR] CHECKING FOR EXTERNAL UDISK");
            /* Added games don't work without a udisk roms_mame2003/fba2012 folder */
            if (!dajoho::file_exists("/media/usb0/roms_fba2012") || !dajoho::file_exists("/media/usb0/roms_mame2003")) {
                system("mkdir -p /media/usb0/roms_fba2012");
                system("mkdir -p /media/usb0/roms_mame2003");
                if (!dajoho::file_exists("/media/usb0/roms_fba2012")  || !dajoho::file_exists("/media/usb0/roms_mame2003") ) {
                    system("mkdir -p /tmp/udisk/roms_fba2012");
                    system("mkdir -p /tmp/udisk/roms_mame2003");
                    system("mount -o bind /tmp/udisk /udisk");
                }
            }

            RomFolderTransmogrifier romFolderTransmogrifier;
            tools.shell("mkdir /tmp/overlays");
            bindMounter.mount("overlays", "/tmp/overlays");
            glitchFix.fixLoadingScreenGlitch();
            branding.brand();
            menuSounds.swap();
            saveData.moveSaveStates();

            logger.log("PARSING GAMES...");
            romFolderTransmogrifier.scanFolders("../roms_pandory");
            dajoho::file_put_contents("/tmp/pandory.done", "1");
        }

        if (menuMusic == "true") {
            tools.shell("killall snd_test");
            tools.shell("/tmp/pandory deletepipes &");
            system("/tmp/pandory music &");
        }

        std::string cmd = "/usr/bin/gamemenu " + remainingArguments + " 2>&1";;
        logger.log("GAMEMENU CMD: " + cmd);
        tools.shell(cmd);
        exit(0);
    }

    CustomRomInfo customRomInfo{};
    std::string defaultCore;

    if (mode == "retroarch") {
        defaultCore = args.getArgument(6);
        defaultCore = basename(defaultCore.c_str());
    }

    if (mode == "fba") {
        // override stupid fba emulator with retroarch one
        defaultCore = "fbalpha2012";
        mode = "retroarch";
    }

    if (mode == "xmame") {
        customRomData = customRomInfo.getRomInfo(defaultCore);
        if (customRomData.custom) {
            mode = "retroarch";
        }
    }

    if (mode == "fba" || mode == "xmame" || mode == "retroarch") {

        tools.shell("touch /tmp/quitpipes");
        customRomData = customRomInfo.getRomInfo(defaultCore);
        if (customRomData.custom) {
            std::string destinationRom = std::string("/tmp/"+customRomData.baseFileName);
            std::string sourceRom = customRomData.originalName;

            std::string saveBase = basename(sourceRom.substr(0, sourceRom.length() - 4).c_str());
            std::string ident = destinationRom.substr(0, destinationRom.length() -4);

            // kludge for savestates
            if (customRomData.core.substr(0,5) != "shell") {
                tools.shell("touch \"saves/" + saveBase + ".srm\"");
                tools.shell("touch \"saves/" + saveBase + ".state\"");
                tools.shell("touch \"" + ident + ".srm" + "\"");
                tools.shell("touch \"" + ident + ".state" + "\"");
                bindMounter.mount("saves/" + saveBase + ".srm", ident + ".srm");
                bindMounter.mount("saves/" + saveBase + ".state", ident + ".state");
            }
            // end kludge

            bindMounter.dismount(destinationRom);

            if (dajoho::is_dir(sourceRom)) {
                tools.shell("mv \""+destinationRom+"\" \""+destinationRom+".dat\"");
                tools.shell("mkdir \""+destinationRom+"\"");
            }

            bindMounter.mount(sourceRom, destinationRom);
        }
        if (settingsManager.getSetting("disableAutomaticCredits") == "true") {
            emulatorSettings.disableAutoCredits();
        }

        if (settingsManager.getSetting("disableForcedQualityFilter") == "true") {
            emulatorSettings.disableHdFilter();
        }
    }

    if (mode == "retroarch") {
        logger.log("Starting ROM:" + emulatorSettings.getCurrentRom() + " with core " + customRomData.core);
        if (customRomData.core.substr(0,5) == "shell") {
            logger.log("Running SHELL:");

            // Fix relaunch of the previous script: gamemenu only deletes the stale
            // /tmp/retro_tmp when /tmp/pandory_custom exists, and shell games never
            // created it. Written before the script runs so a crash is covered too.
            dajoho::file_put_contents("/tmp/pandory_custom", "1");

            tools.shell("bash \"" + customRomData.originalName + "\"");
        } else {
            RetroArchPlayer retroArchPlayer;
            retroArchPlayer.setRomInformation(customRomData);
            retroArchPlayer.setCore(customRomData.core);
            retroArchPlayer.start();
        }

        if (settingsManager.getSetting("debug") == "true") {
            tools.shell("busybox cp -f /tmp/pandory.txt ./pandory.txt");
        }

        for (int i = 0; i < args.getArgumentCount(); ++i) {
            std::cout << i << ": " << std::string(args.getArgument(i)) << std::endl;
        }
        exit(0);
    }

    if (mode == "xmame") {
        std::string cmd = "/usr/bin/xmame.SDL " + remainingArguments + " 2>&1";
        //logger.log("XMAME-CMD: " + cmd);
        //tools.shell("cp -f xmamerc /tmp/config/");
        tools.shell(cmd);
        exit(0);
    }
}