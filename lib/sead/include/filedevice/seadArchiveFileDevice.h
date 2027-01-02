// Adapted from open-ead/sead (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "filedevice/seadFileDevice.h"
#include "prim/seadSafeString.h"
#include "resource/seadArchiveRes.h"

namespace sead {

// Gives access to the files in an archive that is in memory.
class ArchiveFileDevice : public FileDevice {
  public:
    // State of an open file.
    struct ArchiveFileHandle {
        gptr<const u8> mData;
        ArchiveRes::FileInfo mInfo;
        be<u32> mPosition;
    };
    BOTW_CHECK_SIZE(ArchiveFileHandle, 0x10);

    // Returns a pointer into the archive if arg has neither a buffer nor a heap.
    u8* doLoad_(LoadArg& arg);
    FileDevice* doOpen_(HandleBase* handle, const SafeString& path, u32 flag);
    bool doRead_(be<u32>* read_size, HandleBase* handle, u8* buffer, u32 size);
    bool doSeek_(HandleBase* handle, s32 offset, SeekOrigin origin);
    bool doGetCurrentSeekPos_(be<u32>* position, HandleBase* handle);
    bool doGetFileSize_(be<u32>* size, const SafeString& path);
    bool doGetFileSize_(be<u32>* size, HandleBase* handle);
    bool doIsExistFile_(u8* is_exist, const SafeString& path);
    bool doIsExistDirectory_(u8* is_exist, const SafeString& path);
    FileDevice* doOpenDirectory_(HandleBase* handle, const SafeString& path);
    u32 doCloseDirectory_(HandleBase* handle);
    bool doReadDirectory_(be<u32>* read_count, HandleBase* handle,
                          ArchiveRes::DirectoryEntry* entries, u32 max_count);

    ArchiveFileHandle* getArchiveFileHandle_(HandleBase* handle) const;

    BOTW_PAD(0x00, 0x54);
    gptr<ArchiveRes> mArchive;
};
#if BOTW_GUEST_LAYOUT
BOTW_CHECK_SIZE(ArchiveFileDevice, 0x58);
BOTW_CHECK_OFFSET(ArchiveFileDevice, mArchive, 0x54);
#endif

} // namespace sead
