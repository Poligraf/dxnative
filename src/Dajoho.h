#ifndef DXNATIVE_DAJOHO_H
#define DXNATIVE_DAJOHO_H
namespace dajoho {
    std::string file_get_contents(const std::string &filename);
    void file_put_contents(const std::string &filename, const std::string &data);
    bool file_exists(const std::string &filename);
    void shell(const std::string &cmd);
    bool is_dir(const std::string &filename);
}
#endif //DXNATIVE_DAJOHO_H