// Adapted from open-ead/sead (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/types.h"
#include "prim/seadSafeString.h"

namespace sead {

class SharcArchiveRes {
  public:
    struct FATBlockHeader {
        be<u32> mSignature;
        be<u16> mHeaderSize;
        be<u16> mFileNum;
        be<u32> mHashKey;
    };
    BOTW_CHECK_SIZE(FATBlockHeader, 0x0c);

    struct FATEntry {
        be<u32> mHash;
        be<u32> mNameOffset;
        be<u32> mDataBeginOffset;
        be<u32> mDataEndOffset;
    };
    BOTW_CHECK_SIZE(FATEntry, 0x10);

    struct DirectoryEntry {
        FixedSafeString<256> mName;
        be<u8> mIsDirectory;
        u8 _pad[3];
    };
    BOTW_CHECK_SIZE(DirectoryEntry, 0x110);
    BOTW_CHECK_OFFSET(DirectoryEntry, mIsDirectory, 0x10c);

    u32 readDirectoryImpl_(be<u32>* handle, DirectoryEntry* entries, u32 max_count);

    BOTW_PAD(0x00, 0x1c);
    gptr<const FATBlockHeader> mFATBlockHeader;
    gptr<const char> mFNTBlock;
    BOTW_PAD(0x24, 0x04);
    gptr<const FATEntry> mFATEntries;
    gptr<const u8> mDataBlock;
};
BOTW_CHECK_OFFSET(SharcArchiveRes, mFATBlockHeader, 0x1c);
BOTW_CHECK_OFFSET(SharcArchiveRes, mFNTBlock, 0x20);
BOTW_CHECK_OFFSET(SharcArchiveRes, mFATEntries, 0x28);
BOTW_CHECK_OFFSET(SharcArchiveRes, mDataBlock, 0x2c);

} // namespace sead
