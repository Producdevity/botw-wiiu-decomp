// Adapted from open-ead/sead (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/types.h"
#include "container/seadBuffer.h"
#include "prim/seadSafeString.h"
#include "resource/seadArchiveRes.h"

namespace sead {

// An archive that finds files by the hash of their path. Entries are sorted by hash.
class SharcArchiveRes : public ArchiveRes {
  public:
    static constexpr u32 kVtable = 0x104185a4u;

    struct ArchiveBlockHeader {
        char mSignature[4];
        be<u16> mHeaderSize;
        u8 mByteOrderMark[2];
        be<u32> mFileSize;
        be<u32> mDataBlockOffset;
        be<u16> mVersion;
        be<u16> mReserved;
    };
    BOTW_CHECK_SIZE(ArchiveBlockHeader, 0x14);

    struct FATBlockHeader {
        char mSignature[4];
        be<u16> mHeaderSize;
        be<u16> mFileNum;
        be<u32> mHashKey;
    };
    BOTW_CHECK_SIZE(FATBlockHeader, 0x0c);

    struct FATEntry {
        be<u32> mHash;
        // The upper 8 bits number the files with the same hash from 1 on. They are 0 if the name is
        // not in the archive.
        be<u32> mNameOffset;
        be<u32> mDataBeginOffset;
        be<u32> mDataEndOffset;
    };
    BOTW_CHECK_SIZE(FATEntry, 0x10);

    struct FNTBlockHeader {
        char mSignature[4];
        be<u16> mHeaderSize;
        be<u16> mReserved;
    };
    BOTW_CHECK_SIZE(FNTBlockHeader, 0x08);

    SharcArchiveRes();

    u8* getFileImpl_(const SafeString& path, FileInfo* info);
    u8* getFileFastImpl_(s32 entry_id, FileInfo* info);
    // Returns -1 if there is no such file. The original returns the number of files instead if the
    // search by name reaches the end of the table.
    s32 convertPathToEntryIDImpl_(const SafeString& path);
    // The archive has no directories except for the root.
    bool openDirectoryImpl_(be<u32>* handle, const SafeString& path);
    u32 readDirectoryImpl_(be<u32>* handle, DirectoryEntry* entries, u32 max_count);
    // Only looks at the hash.
    bool isExistFileImpl_(const SafeString& path);
    // Returns false if the file is not a valid archive.
    bool prepareArchive_(const u8* archive);

    static u32 calcHash32(const SafeString& str, u32 key);
    // Returns -1 if no entry has the hash.
    static s32 binarySearch_(u32 hash, const FATEntry* entries, s32 start, s32 end);

    // Returns null if the name would be behind the start of the data block.
    const char* getName_(u32 name_offset) const;

    // Each field sits in its own anonymous union, so that only the constructor initializes them.
    union {
        gptr<const ArchiveBlockHeader> mArchiveBlockHeader;
    };
    union {
        gptr<const FATBlockHeader> mFATBlockHeader;
    };
    union {
        gptr<const char> mFNTBlock;
    };
    union {
        Buffer<const FATEntry> mFATEntries;
    };
    union {
        gptr<const u8> mDataBlock;
    };
    union {
        be<u32> mEndianType;
    };
};
#if BOTW_GUEST_LAYOUT
BOTW_CHECK_SIZE(SharcArchiveRes, 0x34);
BOTW_CHECK_OFFSET(SharcArchiveRes, mFATBlockHeader, 0x1c);
BOTW_CHECK_OFFSET(SharcArchiveRes, mFNTBlock, 0x20);
BOTW_CHECK_OFFSET(SharcArchiveRes, mFATEntries, 0x24);
BOTW_CHECK_OFFSET(SharcArchiveRes, mDataBlock, 0x2c);
#endif

} // namespace sead
