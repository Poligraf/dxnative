cmake_minimum_required(VERSION 3.19)
project(dxnative)

set(CMAKE_CXX_STANDARD 17)

add_executable(
        pandory
        main.cpp
        src/CommandLineArguments.cpp
        src/CommandLineArguments.h
        src/DXNative.cpp
        src/DXNative.h
        src/BindMounter.cpp
        src/BindMounter.h
        src/Branding.cpp
        src/Branding.h
        src/MenuSounds.cpp
        src/MenuSounds.h
        src/SaveData.cpp
        src/SaveData.h
        src/FilePatcher.cpp
        src/FilePatcher.h
        src/Environment.cpp
        src/Environment.h
        src/Dajoho.h
        src/Dajoho.cpp
        src/EmulatorSettings.cpp
        src/EmulatorSettings.h
        src/Logger.cpp
        src/Logger.h
        src/GameListManager.cpp
        src/GameListManager.h
        src/RomFolderTransmogrifier.cpp
        src/RomFolderTransmogrifier.h
        src/MD5.h
        src/XMLConfigWriter.cpp src/XMLConfigWriter.h
        src/RomMapper.cpp src/RomMapper.h src/SettingsManager.cpp src/SettingsManager.h src/GlitchFix.cpp src/GlitchFix.h src/RetroArchPlayer.cpp src/RetroArchPlayer.h src/RetroArchConfigMaker.cpp src/RetroArchConfigMaker.h src/CustomCoreFinder.cpp src/CustomCoreFinder.h src/CustomRomInfo.cpp src/CustomRomInfo.cpp src/CustomRomInfo.h src/RetroArchIni.cpp src/RetroArchIni.h src/RetroArchConfigAbstract.cpp src/RetroArchConfigAbstract.h src/RetroArchOptions.cpp src/RetroArchOptions.h src/CoreNameMapper.cpp src/CoreNameMapper.h src/Tools.cpp src/Tools.h)


target_link_libraries(
        pandory
        tinyxml2
)