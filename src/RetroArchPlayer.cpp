#include "RetroArchPlayer.h"
#include <utility>
#include <cstdlib>
#include "Dajoho.h"

void RetroArchPlayer::setCore(std::string &customCore) {
    core = customCore;
}

std::string RetroArchPlayer::findCustomSetting(std::string const& settingName, std::string const& romName) {
    std::string genericSetting;
    std::string coreSetting;
    std::string romSetting;

    std::string baseRom = basename(romName.c_str());
    romSetting = settingsManager.getRomSetting(baseRom, settingName);
    if (!romSetting.empty()) {
        logger.log("RETRIEVED ROM ENTRY "+settingName+":"+romSetting+" FOR "+baseRom);
        return romSetting;
    }

    coreSetting = settingsManager.getCoreSetting(core, settingName);
    if (!coreSetting.empty()) {
        logger.log("RETRIEVED CORE ENTRY "+settingName+":"+romSetting+" FOR "+baseRom);
        return coreSetting;
    }

    genericSetting = settingsManager.getSetting(settingName);
    if (!genericSetting.empty()) {
        logger.log("RETRIEVED GENERIC ENTRY "+settingName+":"+romSetting+" FOR "+baseRom);
        return genericSetting;
    }
    return "";
}

void RetroArchPlayer::start() {

    // Set bios folder
    if (romInformation.custom) {
        std::string biosPath = environment.getWorkingDirectory();
        biosPath.append("/../roms_pandory/bios");
        retroArchIni.setCustomSetting("system_directory", biosPath);
    }

    std::string romName = romInformation.baseOriginalName;
    if (romName.empty()) {
        romName = emulatorSettings.getCurrentRom();
    }
    std::string fatChunLiMode = findCustomSetting("stretchDisplay", romName);
    if (fatChunLiMode == "true") {
        retroArchIni.setCustomSetting("aspect_ratio_index", "1");
    }

    if (findCustomSetting("smoothPixels", romName) == "true") {
        retroArchIni.setCustomSetting("video_smooth", "true");
    }

    if (findCustomSetting("smoothPixels", romName) == "true") {
        retroArchIni.setCustomSetting("video_smooth", "true");
    }

    std::string currentResolution = emulatorSettings.getCurrentResolution();
    logger.log("Current RESOLUTION IS:"+currentResolution);

    std::string speed = findCustomSetting("speed", romName);
    if (!speed.empty()) {
        retroArchOptions.setCustomSetting("fba-cpu-speed-adjust", speed);
        retroArchOptions.setCustomSetting("fbalpha2012_cpu_speed_adjust", speed);
    }

    std::string rotate = findCustomSetting("rotate", romName);
    std::string rotateMode = findCustomSetting("rotateMode", romName);
    std::string allowRotation = findCustomSetting("allowRotation", romName);
    std::string forceSmoothCGA = findCustomSetting("forceSmoothCGA", romName);

    // jamma bits
    if (currentResolution == "384x224") {
        if (forceSmoothCGA == "true") {
            retroArchIni.setCustomSetting("video_smooth", "true");
        }
        retroArchIni.setCustomSetting("aspect_ratio_index", "23");
        retroArchIni.setCustomSetting("video_swap_interval", "3");
        retroArchIni.setCustomSetting("video_scale", "1.000000");
        // test this. in jamma-1a it was 1920x1080... which is uh, wrong?
        retroArchIni.setCustomSetting("custom_viewport_width", "1920");
        retroArchIni.setCustomSetting("custom_viewport_height", "1080");
    }

    // audio sync bits for analogue connectors. Thanks @matt!
    if (currentResolution == "384x224" || currentResolution == "640x480") {
        std::string audioSync = findCustomSetting("analogAudioSync", romName);
        if (!audioSync.empty()) {
            retroArchIni.setCustomSetting("audio_driver", "alsa");
            retroArchIni.setCustomSetting("audio_resampler", "nearest");
            retroArchIni.setCustomSetting("audio_out_rate", "48000");
            if (audioSync == "off") {
                retroArchIni.setCustomSetting("audio_sync", "false");
            } else {
                retroArchIni.setCustomSetting("audio_sync", "true");
            }
        }

        std::string videoSync = findCustomSetting("analogVideoSync", romName);
        if (!videoSync.empty()) {
            if (videoSync != "on") {
                retroArchIni.setCustomSetting("video_refresh_rate", videoSync);
            }
            retroArchIni.setCustomSetting("video_swap_interval", "1");
            retroArchIni.setCustomSetting("video_smooth", "true");
        }
    }

    if (!rotate.empty() && allowRotation == "true") {
        retroArchIni.setCustomSetting("video_allow_rotate", "true");
        retroArchIni.setCustomSetting("video_rotation", rotate);
        if (rotateMode == "4:3") {
            retroArchIni.setCustomSetting("aspect_ratio_index", "23");
            retroArchIni.setCustomSetting("video_allow_rotate", "false");
            retroArchIni.setCustomSetting("video_aspect_ratio_auto", "false");
            if (currentResolution == "384x224") {
                retroArchIni.setCustomSetting("custom_viewport_width", "480");
                retroArchIni.setCustomSetting("custom_viewport_height", "640");;
            } else {
                // works on vga/hdmi
                retroArchIni.setCustomSetting("custom_viewport_width", "480");
                retroArchIni.setCustomSetting("custom_viewport_height", "640");
            }
        } else {
            retroArchIni.setCustomSetting("aspect_ratio_index", "23");
            retroArchIni.setCustomSetting("video_allow_rotate", "false");
            retroArchIni.setCustomSetting("video_aspect_ratio_auto", "false");
            if (currentResolution == "1280x720") {
                retroArchIni.setCustomSetting("custom_viewport_width", "1280");
                retroArchIni.setCustomSetting("custom_viewport_height", "1500");
            } else if (currentResolution == "640x480") {
                retroArchIni.setCustomSetting("custom_viewport_width", "640");
                retroArchIni.setCustomSetting("custom_viewport_height", "1000");
            } else if (currentResolution == "384x224") {
                retroArchIni.setCustomSetting("custom_viewport_width", "380");
                retroArchIni.setCustomSetting("custom_viewport_height", "460");
            }
            retroArchIni.setCustomSetting("video_scale_integer", "true");
        }
    }

    if (currentResolution == "384x224") {
        // amiga special. increase zoom mode for cga
        retroArchOptions.setCustomSetting("puae_zoom_mode", "larger");
        // amiga special. make it mono over jamma/cga
        std::string automaticMono = findCustomSetting("automaticAmigaMono", romName);
        if (automaticMono == "true") {
            retroArchOptions.setCustomSetting("puae_sound_stereo_separation", "0%");
        }
    }

    // amiga special. enable aga flippety flip
    std::string extra = findCustomSetting("extra", romName);
    if (extra == "aga") {
        retroArchOptions.setCustomSetting("puae_model", "A1200");
        retroArchOptions.setCustomSetting("puae_model_cd", "CD32");
        retroArchOptions.setCustomSetting("puae_model_fd", "A500");
        retroArchOptions.setCustomSetting("puae_model_hd", "A1200");
    }

    if (settingsManager.getSetting("disableDipswitches") == "true") {
        retroArchOptions.setCustomSetting("fba-diagnostic-input", " ");
        retroArchOptions.setCustomSetting("fbalpha2012_diagnostic_input", " ");
    }


    // allow custom viewport dimensions
    std::string forceWidth = findCustomSetting("forceWidth", romName);
    std::string forceHeight = findCustomSetting("forceHeight", romName);

    std::string allowRotate = findCustomSetting("allowRotate", romName);
    if (!allowRotate.empty()) {
        retroArchIni.setCustomSetting("video_allow_rotate", allowRotate);
    }

    if (!forceWidth.empty() || !forceHeight.empty()) {
        retroArchIni.setCustomSetting("aspect_ratio_index", "23");
        retroArchIni.setCustomSetting("video_scale_integer", "true");
        if (!forceWidth.empty()) {
            retroArchIni.setCustomSetting("custom_viewport_width", forceWidth);
        }
        if (!forceWidth.empty()) {
            retroArchIni.setCustomSetting("custom_viewport_height", forceHeight);
        }
    }

    std::string aspectRatio = findCustomSetting("aspectRatio", romName);
    if (!aspectRatio.empty()) {
        retroArchIni.setCustomSetting("aspect_ratio_index", aspectRatio);
        retroArchIni.setCustomSetting("video_scale_integer", "false");
        retroArchIni.setCustomSetting("video_aspect_ratio_auto", "false");
    }

    // make scanlines a thing
    // special case for vertical machines with force-off scanlines
    if (findCustomSetting("forceScanlines", romName) == "true") {
        emulatorSettings.enableScanlines();
    }

    if (emulatorSettings.scanlinesEnabled()) {
        logger.log("Scanlines are enabled in settings.");
        if (findCustomSetting("useBetterScanlines", romName) == "true") {
            emulatorSettings.disableScanlines(); // turn off the stock ones
            retroArchIni.setCustomSetting("input_overlay", "/tmp/overlays/jpino-royale/jpino-royale.cfg");
            std::string opacity = settingsManager.getSetting("scanlineOpacity");
            if (!opacity.empty()) {
                retroArchIni.setCustomSetting("input_overlay_opacity", opacity);
            }
        }
    }

    std::string customOptions = findCustomSetting("customOptions", romName);
    if (!customOptions.empty() && dajoho::file_exists(customOptions)) {
        system(std::string("cat "+customOptions+" > /tmp/pandory-options.cfg").c_str());
    } else {
        retroArchOptions.generate();
    }

    logger.log("WOULD PLAY:" + romInformation.fullPathName + " with " + romInformation.core);

    std::string keymap = findCustomSetting("keymap", romName);
    std::string dontFuckWithControls = findCustomSetting("dontFuckWithControls", romName);
    logger.log("Keymap for "+romName+" is:"+keymap);
    tools.shell("busybox rm -rf /tmp/remappings/*");
    if (!keymap.empty() && dontFuckWithControls != "true") {
        std::string coreName = coreNameMapper.getNameForCore(romInformation.core);
        if (coreName.empty()) {
            // Core not in the built-in table: take the name RetroArch uses for its
            // remap folder (the core's "corename" in its .info) from pandory.xml:
            //   <emulator suffix="SNES" folder="snes" core="snes9x" corename="Snes9x" keymap="..."/>
            // (also allowed on a <rom> entry).
            coreName = findCustomSetting("corename", romName);
            if (!coreName.empty()) {
                logger.log("CoreName taken from pandory.xml: " + coreName);
            }
        }
        logger.log("CoreName for "+romName+" is: "+coreName);
        if (!coreName.empty()) {
            std::string remapFolder = "/tmp/remappings/" + coreName;
            dajoho::shell("busybox mkdir -p \"" + remapFolder + "\"");
            std::string baseName = romInformation.baseFileName;
            std::string remapFile = baseName.substr(0, baseName.length() -4) + ".rmp";
            tools.shell("busybox cp -f \"keymaps/"+keymap+".rmp\" \""+remapFolder+"/"+remapFile+"\"");
        }
    }

    std::string customRatio = findCustomSetting("customRatio", romName);
    if (!customRatio.empty()) {
        retroArchIni.setCustomSetting("aspect_ratio_index", customRatio);
    }

    std::string videoDriver = findCustomSetting("videoDriver", romName);
    if (!videoDriver.empty()) {
        retroArchIni.setCustomSetting("video_driver", videoDriver);
    }

    std::string vsync = findCustomSetting("vsync", romName);
    if (!vsync.empty()) {
        retroArchIni.setCustomSetting("video_vsync", vsync);
    }

    std::string integerScale = findCustomSetting("integerScale", romName);
    if (!integerScale.empty()) {
        retroArchIni.setCustomSetting("video_scale_integer", "true");
        if (integerScale == "-1") {
            integerScale = "";
        }
        retroArchIni.setCustomSetting("video_scale", integerScale);
    }


    std::string customCfg = findCustomSetting("customCfg", romName);
    if (!customCfg.empty() && dajoho::file_exists(customCfg)) {
        system(std::string("cat "+customCfg+" > /tmp/retroarch.cfg").c_str());
    } else {
        retroArchIni.generate();
    }

    std::string firstOption = "--fullscreen";
    if (settingsManager.getSetting("debug") == "true") {
        system("cat /tmp/retroarch.cfg");
        //system("cat /tmp/retroarch.cfg > current_retroarch.cfg");
        system("cat /tmp/pandory-options.cfg");
        //system("busybox cp /tmp/addgame_list ./");

        firstOption = "--verbose";
    }
    if (romInformation.custom) {
        dajoho::file_put_contents("/tmp/pandory_custom", "1");
    }

    std::string cmd = "/usr/bin/retroarch "+firstOption+" -c /tmp/retroarch.cfg -L " + romInformation.core + " " + token + " 2>&1";
    logger.log("RETROARCH CMD: " + cmd);
    system(cmd.c_str());
}

void RetroArchPlayer::setRomInformation(romData data) {
    romInformation = std::move(data);
}


