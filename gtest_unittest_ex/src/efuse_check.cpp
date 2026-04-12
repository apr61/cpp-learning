#include "efuse_check.h"

#include <iostream>
#include <vector>
#include <algorithm>

#ifndef UNIT_TEST
#include "custom_lib.h"
#endif

efuse::efuse()
{
}

efuse::~efuse()
{
}

EfuseError_t efuse::efuse_write(uint8_t addr, std::vector<uint8_t> data, size_t data_len)
{
    int res = custom_efuse_write(addr, data, data_len);
    EfuseError_t curr_res = EfuseError_t::E_ERROR;

    if (res == 0)
    {
        std::cout << "efuse_write to addr " << addr << " was success" << std::endl;
        curr_res = EfuseError_t::E_OK;
    }
    else
    {
        std::cout << "efuse_write to addr " << addr << " was failure" << std::endl;
    }

    return curr_res;
}

EfuseError_t efuse::efuse_read(uint8_t addr, std::vector<uint8_t> &data, size_t *data_len)
{
    std::vector<uint8_t> read_arr(8, 0);
    size_t read_len = 0;
    int res = custom_efuse_read(addr, read_arr, read_len);
    EfuseError_t curr_res = EfuseError_t::E_ERROR;

    if (res == 0)
    {
        std::cout << "efuse_read to addr " << addr << " was success" << std::endl;
        data = read_arr;
        *data_len = read_len;
        curr_res = EfuseError_t::E_OK;
    }
    else
    {
        std::cout << "efuse_read to addr " << addr << " was failure" << std::endl;
    }

    return curr_res;
}

EfuseError_t efuse::getUin(std::vector<uint8_t> &uinvalue)
{
    EfuseError_t res = EfuseError_t::E_ERROR;
    std::vector<uint8_t> tmp(8, 0);
    size_t data_len = 0;
    res = efuse_read(UIN_ADDR, tmp, &data_len);

    if (res == EfuseError_t::E_OK)
    {
        uinvalue.assign(tmp.begin(), tmp.end());
    }
    else
    {
        std::cout << "Unable to getUIN from efuse" << std::endl;
    }

    return res;
}

EfuseError_t efuse::setUin(std::vector<uint8_t> &input_uin)
{
    EfuseError_t res = EfuseError_t::E_ERROR;
    std::vector<uint8_t> temp;
    res = getUin(temp);

    if (res == EfuseError_t::E_OK)
    {
        if (std::all_of(temp.begin(), temp.end(), [](int n) { return n != 0; }))
        {
            std::cout << "UIN is already efused" << std::endl;
            res = EfuseError_t::E_ALREADY_EFUSED;
        }
        else
        {
            res = efuse_write(UIN_ADDR, input_uin, input_uin.size());

            if (res == EfuseError_t::E_OK)
            {
                std::cout << "UIN efuse was success" << std::endl;
            }
            else
            {
                std::cout << "UIN efuse failed" << std::endl;
            }
        }
    }
    else
    {
        std::cout << "Reading of UIN has failed" << std::endl;
    }

    return res;
}
