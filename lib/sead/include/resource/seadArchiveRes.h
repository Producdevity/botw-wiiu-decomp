// Adapted from open-ead/sead (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "basis/seadTypes.h"
#include "prim/seadSafeString.h"
#include "resource/seadResource.h"

namespace sead {

// A file that contains other files.
class ArchiveRes : public DirectResource {
  public:
    static constexpr u32 kVtable = 0x1027a4c4u;

    // Where a file is in the data block of the archive.
    struct FileInfo {
        be<u32> mStartOffset;
        be<u32> mLength;
    };
    BOTW_CHECK_SIZE(FileInfo, 0x08);

    struct DirectoryEntry {
        FixedSafeString<256> mName;
        be<u8> mIsDirectory;
        u8 _pad[3];
    };
    BOTW_CHECK_SIZE(DirectoryEntry, 0x110);
    BOTW_CHECK_OFFSET(DirectoryEntry, mIsDirectory, 0x10c);

    ArchiveRes();

    // Returns null if there is no such file. The file stays in the archive. info can be null.
    u8* getFile(const SafeString& path, FileInfo* info) {
        return callVirtual<u8*>(kVtGetFile, &path, info);
    }
    bool openDirectory(u8* handle, const SafeString& path) {
        return callVirtual<bool>(kVtOpenDirectory, handle, &path);
    }
    u32 closeDirectory(u8* handle) { return callVirtual<u32>(kVtCloseDirectory, handle); }
    // Returns the number of entries that were read.
    u32 readDirectory(u8* handle, DirectoryEntry* entries, u32 max_count) {
        return callVirtual<u32>(kVtReadDirectory, handle, entries, max_count);
    }
    u8 isExistFile(const SafeString& path) { return callVirtual<u8>(kVtIsExistFile, &path); }

    void doCreate_(u8* buffer, u32 buffer_size, Heap* heap);
    bool isExistFileImpl_(const SafeString& path);

  protected:
    // Byte offsets of the function pointers in the vtable.
    static constexpr u32 kVtGetFile = 0x34;
    static constexpr u32 kVtGetFileFast = 0x3c;
    static constexpr u32 kVtConvertPathToEntryID = 0x44;
    static constexpr u32 kVtOpenDirectory = 0x54;
    static constexpr u32 kVtCloseDirectory = 0x5c;
    static constexpr u32 kVtReadDirectory = 0x64;
    static constexpr u32 kVtIsExistFile = 0x6c;
    static constexpr u32 kVtPrepareArchive = 0x74;

    // Sits in its own anonymous union, so that only the constructor initializes it.
    union {
        u8 mEnable;
    };
};
#if BOTW_GUEST_LAYOUT
BOTW_CHECK_SIZE(ArchiveRes, 0x18);
#endif

} // namespace sead
