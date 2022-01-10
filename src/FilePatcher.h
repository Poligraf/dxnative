#ifndef DXNATIVE_FILEPATCHER_H
#define DXNATIVE_FILEPATCHER_H


class FilePatcher {

public:
    int patch(std::string filename,int start, int length, std::string hex);
};
#endif //DXNATIVE_FILEPATCHER_H
