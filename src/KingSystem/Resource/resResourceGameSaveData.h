// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "botw/abi.h"
#include "botw/types.h"
#include "prim/seadSafeString.h"

namespace sead {
class Heap;
} // namespace sead

namespace ksys::res {

class GameSaveData {
  public:
    struct SaveInfo {
        be<s32> revision{};
        be<s32> directory_num{};
        be<u8> is_build_machine{};
        BOTW_PAD(0x09, 0x03);
    };
    BOTW_CHECK_SIZE(SaveInfo, 0x0c);

    struct FileInfo {
        sead::FixedSafeString<32> name{};
        be<u8> is_common{};
        be<u8> is_common_at_same_account{};
        be<u8> is_save_secure_code{};
        BOTW_PAD(0x2f, 0x01);
    };
    BOTW_CHECK_OFFSET(FileInfo, is_common, 0x2c);
    BOTW_CHECK_OFFSET(FileInfo, is_common_at_same_account, 0x2d);
    BOTW_CHECK_OFFSET(FileInfo, is_save_secure_code, 0x2e);
    BOTW_CHECK_SIZE(FileInfo, 0x30);

    struct Flag {
        be<s32> name_hash{};
        be<s32> value{};
        be<u32> field_8{};
        be<s32> type{};
    };
    BOTW_CHECK_SIZE(Flag, 0x10);

    struct FlagRingBuffer {
        gptr<Flag> buffer{};
        be<s32> capacity{};
        be<s32> head{};
        be<s32> size{};
    };
    BOTW_CHECK_SIZE(FlagRingBuffer, 0x10);

    struct File {
        be<u32> name_hash{};
        gptr<FileInfo> info{};
        FlagRingBuffer flags{};
    };
    BOTW_CHECK_SIZE(File, 0x18);

    void doCreate_(u8* buffer, u32 size, sead::Heap* heap);

    BOTW_PAD(0x00, 0x14);
    gptr<SaveInfo> mSaveInfo{};
    be<s32> mFileCount{};
    be<s32> mFileCapacity{};
    gptr<gptr<File>> mFiles{};
};
BOTW_CHECK_OFFSET(GameSaveData, mSaveInfo, 0x14);
BOTW_CHECK_OFFSET(GameSaveData, mFileCount, 0x18);
BOTW_CHECK_OFFSET(GameSaveData, mFileCapacity, 0x1c);
BOTW_CHECK_OFFSET(GameSaveData, mFiles, 0x20);

} // namespace ksys::res
