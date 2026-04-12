#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include "efuse_check.h"

using ::testing::Eq;
using ::testing::_;
using ::testing::Invoke;
using ::testing::Return;

class MockEfuse : public efuse {
public:
    MOCK_METHOD(int, custom_efuse_write, (uint8_t addr, std::vector<uint8_t> data, size_t data_len), (override));
    MOCK_METHOD(int, custom_efuse_read, (uint8_t addr, std::vector<uint8_t> &data, size_t data_len), (override));
};

TEST(EfuseTest, EfuseWriteReturnsOkWhenCustomWriteSucceeds) {
    MockEfuse subject;
    std::vector<uint8_t> payload = {0xAA, 0xBB, 0xCC};

    EXPECT_CALL(subject, custom_efuse_write(UIN_ADDR, Eq(payload), payload.size()))
        .WillOnce(Return(0));

    EXPECT_EQ(subject.efuse_write(UIN_ADDR, payload, payload.size()), EfuseError_t::E_OK);
}

TEST(EfuseTest, EfuseWriteReturnsErrorWhenCustomWriteFails) {
    MockEfuse subject;
    std::vector<uint8_t> payload = {0x01, 0x02};

    EXPECT_CALL(subject, custom_efuse_write(UIN_ADDR, Eq(payload), payload.size()))
        .WillOnce(Return(1));

    EXPECT_EQ(subject.efuse_write(UIN_ADDR, payload, payload.size()), EfuseError_t::E_ERROR);
}


TEST(EfuseTest, EfuseReadReturnsOkAndPopulatesData) {
    MockEfuse subject;
    std::vector<uint8_t> expected = {0x10, 0x20, 0x30};
    size_t read_len = 0;

    EXPECT_CALL(subject, custom_efuse_read(UIN_ADDR, _, _))
        .WillOnce(Invoke([&](uint8_t, std::vector<uint8_t> &data, size_t) {
            data = expected;
            return 0;
        }));

    std::vector<uint8_t> data;
    EXPECT_EQ(subject.efuse_read(UIN_ADDR, data, &read_len), EfuseError_t::E_OK);
    EXPECT_EQ(data, expected);
    EXPECT_EQ(read_len, 0u);
}

TEST(EfuseTest, EfuseReadReturnsErrorWhenCustomReadFails) {
    MockEfuse subject;

    EXPECT_CALL(subject, custom_efuse_read(UIN_ADDR, _, _))
        .WillOnce(Return(1));

    std::vector<uint8_t> data;
    size_t read_len = 0;
    EXPECT_EQ(subject.efuse_read(UIN_ADDR, data, &read_len), EfuseError_t::E_ERROR);
}


TEST(EfuseTest, GetUinReturnsOkWhenReadSucceeds) {
    MockEfuse subject;
    std::vector<uint8_t> expected = {1, 2, 3, 4, 5, 6, 7, 8};

    EXPECT_CALL(subject, custom_efuse_read(UIN_ADDR, _, _))
        .WillOnce(Invoke([&](uint8_t, std::vector<uint8_t> &data, size_t) {
            data = expected;
            return 0;
        }));

    std::vector<uint8_t> uin;
    EXPECT_EQ(subject.getUin(uin), EfuseError_t::E_OK);
    EXPECT_EQ(uin, expected);
}

TEST(EfuseTest, GetUinReturnsErrorWhenReadFails) {
    MockEfuse subject;

    EXPECT_CALL(subject, custom_efuse_read(UIN_ADDR, _, _))
        .WillOnce(Return(1));

    std::vector<uint8_t> uin;
    EXPECT_EQ(subject.getUin(uin), EfuseError_t::E_ERROR);
}

TEST(EfuseTest, SetUinReturnsAlreadyEfusedWhenUinContainsNoZeroBytes) {
    MockEfuse subject;
    std::vector<uint8_t> input_uin = {0x01, 0x02, 0x03, 0x04};

    EXPECT_CALL(subject, custom_efuse_read(UIN_ADDR, _, _))
        .WillOnce(Invoke([](uint8_t, std::vector<uint8_t> &data, size_t) {
            data = {1, 1, 1, 1, 1, 1, 1, 1};
            return 0;
        }));

    EXPECT_CALL(subject, custom_efuse_write(_, _, _)).Times(0);
    EXPECT_EQ(subject.setUin(input_uin), EfuseError_t::E_ALREADY_EFUSED);
}


TEST(EfuseTest, SetUinWritesWhenUinContainsZeroBytes) {
    MockEfuse subject;
    std::vector<uint8_t> input_uin = {0xAA, 0xBB, 0xCC, 0xDD};

    {
        testing::InSequence s;
        EXPECT_CALL(subject, custom_efuse_read(UIN_ADDR, _, _))
            .WillOnce(Invoke([](uint8_t, std::vector<uint8_t> &data, size_t) {
                data = {0, 0, 0, 0, 0, 0, 0, 0};
                return 0;
            }));
        EXPECT_CALL(subject, custom_efuse_write(UIN_ADDR, Eq(input_uin), input_uin.size()))
            .WillOnce(Return(0));
    }

    EXPECT_EQ(subject.setUin(input_uin), EfuseError_t::E_OK);
}


TEST(EfuseTest, SetUinReturnsErrorWhenWriteFails) {
    MockEfuse subject;
    std::vector<uint8_t> input_uin = {0x01, 0x02, 0x03, 0x04};

    {
        testing::InSequence s;
        EXPECT_CALL(subject, custom_efuse_read(UIN_ADDR, _, _))
            .WillOnce(Invoke([](uint8_t, std::vector<uint8_t> &data, size_t) {
                data = {0, 0, 0, 0, 0, 0, 0, 0};
                return 0;
            }));
        EXPECT_CALL(subject, custom_efuse_write(UIN_ADDR, Eq(input_uin), input_uin.size()))
            .WillOnce(Return(1));
    }

    EXPECT_EQ(subject.setUin(input_uin), EfuseError_t::E_ERROR);
}

TEST(EfuseTest, SetUinReturnsErrorWhenGetUinFails) {
    MockEfuse subject;
    std::vector<uint8_t> input_uin = {0x01, 0x02, 0x03, 0x04};

    EXPECT_CALL(subject, custom_efuse_read(UIN_ADDR, _, _))
        .WillOnce(Return(1));

    EXPECT_CALL(subject, custom_efuse_write(_, _, _)).Times(0);
    EXPECT_EQ(subject.setUin(input_uin), EfuseError_t::E_ERROR);
}

TEST(EfuseTest, SetUinReturnsAlreadyEfusedWhenUinContainsPartialZeroBytes) {
    MockEfuse subject;
    std::vector<uint8_t> input_uin = {0x01, 0x02, 0x03, 0x04};

    EXPECT_CALL(subject, custom_efuse_read(UIN_ADDR, _, _))
        .WillOnce(Invoke([](uint8_t, std::vector<uint8_t> &data, size_t) {
            data = {1, 2, 3, 4, 5, 6, 7, 8};
            return 0;
        }));

    EXPECT_CALL(subject, custom_efuse_write(_, _, _)).Times(0);
    EXPECT_EQ(subject.setUin(input_uin), EfuseError_t::E_ALREADY_EFUSED);
}

