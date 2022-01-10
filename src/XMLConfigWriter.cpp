#include "XMLConfigWriter.h"
#include "RomMapper.h"
#include <tinyxml2.h>
#include "MD5.h"

void XMLConfigWriter::write(const std::string &romHash, const std::string &coreBase, RomMap &coreData, const std::string &romName) {


    std::string filename = "/tmp/" + romHash + ".zip";
    std::FILE* fp = std::fopen(filename.c_str(), "w");
    std::string corePath = coreBase + coreData.core;
    tinyxml2::XMLPrinter xml(fp);
    xml.PushDeclaration(R"(xml version="1.0" encoding="UTF-8" standalone="no")");
    xml.OpenElement("rom");
    xml.PushAttribute("core", corePath.c_str());
    xml.PushAttribute("path", romName.c_str());
    xml.CloseElement();
    fclose(fp);
}
