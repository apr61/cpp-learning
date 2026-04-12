#ifndef EFUSE_CHECK_H
#define EFUSE_CHECK_H

#include <cstdint>
#include <vector>
#include <cstddef>

enum class EfuseError_t {
    E_OK = 0,
    E_ERROR,
    E_ALREADY_EFUSED
};

#define UIN_ADDR 123

class efuse {
public:
    efuse();
    ~efuse();

    EfuseError_t efuse_write(uint8_t addr, std::vector<uint8_t> data, size_t data_len);
    EfuseError_t efuse_read(uint8_t addr, std::vector<uint8_t> &data, size_t *data_len);
    EfuseError_t getUin(std::vector<uint8_t> &uinvalue);
    EfuseError_t setUin(std::vector<uint8_t> &input_uin);

    virtual int custom_efuse_write(uint8_t addr, std::vector<uint8_t> data, size_t data_len) = 0; 
    virtual int custom_efuse_read(uint8_t addr, std::vector<uint8_t> & data, size_t data_len) = 0; 
};

#endif // EFUSE_CHECK_H
