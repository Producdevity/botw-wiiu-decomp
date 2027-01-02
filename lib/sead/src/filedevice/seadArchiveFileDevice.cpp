// Adapted from open-ead/sead (see CREDITS.md) and verified against Wii U v208.
#include "filedevice/seadArchiveFileDevice.h"

namespace sead {

namespace {

constexpr u32 kFileDeviceDoLoad = 0x03097e3cu;
constexpr u32 kBlockMove = 0x04004fd0u;

} // namespace

u8* ArchiveFileDevice::doLoad_(LoadArg& arg) {
    ArchiveRes* const archive = mArchive;
    if (!archive)
        return nullptr;
    if (arg.buffer || arg.heap)
        return botw::abi::call<u8*>(kFileDeviceDoLoad, this, &arg);

    botw::GuestLocal<ArchiveRes::FileInfo> info;
    u8* const data = archive->getFile(arg.path, info.ptr());
    if (!data)
        return nullptr;

    const u32 length = info->mLength;
    const u32 div_size = arg.div_size;
    if (div_size != 0 && length % div_size != 0)
        return nullptr;

    arg.read_size = length;
    arg.roundup_size = length;
    arg.need_unload = false;
    return data;
}

FileDevice* ArchiveFileDevice::doOpen_(HandleBase* handle, const SafeString& path, u32) {
    if (!handle || !mArchive)
        return nullptr;
    path.callAssureTermination();
    if (!path.cstr())
        return nullptr;

    ArchiveFileHandle* const file = getArchiveFileHandle_(handle);
    const u8* const data = mArchive->getFile(path, &file->mInfo);
    if (!data)
        return nullptr;
    file->mData = data;
    file->mPosition = 0;
    return this;
}

bool ArchiveFileDevice::doRead_(be<u32>* read_size, HandleBase* handle, u8* buffer, u32 size) {
    ArchiveFileHandle* const file = getArchiveFileHandle_(handle);
    const u32 position = file->mPosition;
    const u32 length = file->mInfo.mLength;
    if (position + size > length)
        size = length - position;

#if BOTW_GUEST_LAYOUT
    const u32 source = file->mData.raw() + position;
#else
    const u8* const source = file->mData + position;
#endif
    botw::abi::call<void>(kBlockMove, buffer, source, size, 0u);
    file->mPosition = file->mPosition + size;
    if (read_size)
        *read_size = size;
    return true;
}

bool ArchiveFileDevice::doSeek_(HandleBase* handle, s32 offset, SeekOrigin origin) {
    ArchiveFileHandle* const file = getArchiveFileHandle_(handle);
    // The original reads the position even if the origin is invalid.
    (void)*reinterpret_cast<const volatile u32*>(&file->mPosition);
    u32 base = file->mPosition;
    if (origin == SeekOrigin::Begin)
        base = 0;
    else if (origin == SeekOrigin::End)
        base = file->mInfo.mLength;
    else if (origin != SeekOrigin::Current)
        return false;

    const u32 position = base + static_cast<u32>(offset);
    if (position > file->mInfo.mLength)
        return false;
    file->mPosition = position;
    return true;
}

bool ArchiveFileDevice::doGetCurrentSeekPos_(be<u32>* position, HandleBase* handle) {
    if (!handle || !mArchive)
        return false;
    *position = getArchiveFileHandle_(handle)->mPosition;
    return true;
}

bool ArchiveFileDevice::doGetFileSize_(be<u32>* size, const SafeString& path) {
    if (!mArchive)
        return false;
    path.callAssureTermination();
    if (!path.cstr())
        return false;

    botw::GuestLocal<ArchiveRes::FileInfo> info;
    if (!mArchive->getFile(path, info.ptr()))
        return false;
    *size = info->mLength;
    return true;
}

bool ArchiveFileDevice::doGetFileSize_(be<u32>* size, HandleBase* handle) {
    if (!handle || !mArchive)
        return false;
    *size = getArchiveFileHandle_(handle)->mInfo.mLength;
    return true;
}

bool ArchiveFileDevice::doIsExistFile_(u8* is_exist, const SafeString& path) {
    if (!mArchive)
        return false;
    path.callAssureTermination();
    if (!path.cstr())
        return false;
    *is_exist = mArchive->isExistFile(path);
    return true;
}

bool ArchiveFileDevice::doIsExistDirectory_(u8* is_exist, const SafeString& path) {
    if (!mArchive)
        return false;
    path.callAssureTermination();
    if (!path.cstr())
        return false;
    *is_exist = 0;
    return true;
}

FileDevice* ArchiveFileDevice::doOpenDirectory_(HandleBase* handle, const SafeString& path) {
    if (!handle)
        return nullptr;
    ArchiveRes* const archive = mArchive;
    if (!archive)
        return nullptr;
    return archive->openDirectory(getHandleBaseHandleBuffer_(handle), path) ? this : nullptr;
}

u32 ArchiveFileDevice::doCloseDirectory_(HandleBase* handle) {
    ArchiveRes* const archive = mArchive;
    return archive ? archive->closeDirectory(getHandleBaseHandleBuffer_(handle)) : 0;
}

bool ArchiveFileDevice::doReadDirectory_(be<u32>* read_count, HandleBase* handle,
                                         ArchiveRes::DirectoryEntry* entries, u32 max_count) {
    ArchiveRes* const archive = mArchive;
    if (!archive)
        return false;
    const u32 count =
        archive->readDirectory(getHandleBaseHandleBuffer_(handle), entries, max_count);
    if (read_count)
        *read_count = count;
    return true;
}

ArchiveFileDevice::ArchiveFileHandle*
ArchiveFileDevice::getArchiveFileHandle_(HandleBase* handle) const {
    return reinterpret_cast<ArchiveFileHandle*>(getHandleBaseHandleBuffer_(handle));
}

BOTW_EXPORT(0x0309617c, &ArchiveFileDevice::doLoad_);
BOTW_EXPORT(0x03096278, &ArchiveFileDevice::getArchiveFileHandle_);
BOTW_EXPORT(0x03096298, &ArchiveFileDevice::doOpen_);
BOTW_EXPORT(0x0309637c, &ArchiveFileDevice::doRead_);
BOTW_EXPORT(0x0309641c, &ArchiveFileDevice::doSeek_);
BOTW_EXPORT(0x030964e0, &ArchiveFileDevice::doGetCurrentSeekPos_);
BOTW_EXPORT_OVERLOAD(0x03096544, bool (ArchiveFileDevice::*)(be<u32>*, const SafeString&),
                     &ArchiveFileDevice::doGetFileSize_);
BOTW_EXPORT_OVERLOAD(0x0309660c, bool (ArchiveFileDevice::*)(be<u32>*, FileDevice::HandleBase*),
                     &ArchiveFileDevice::doGetFileSize_);
BOTW_EXPORT(0x03096670, &ArchiveFileDevice::doIsExistFile_);
BOTW_EXPORT(0x0309671c, &ArchiveFileDevice::doIsExistDirectory_);
BOTW_EXPORT(0x030967a4, &ArchiveFileDevice::doOpenDirectory_);
BOTW_EXPORT(0x03096848, &ArchiveFileDevice::doCloseDirectory_);
BOTW_EXPORT(0x030968ac, &ArchiveFileDevice::doReadDirectory_);

BOTW_EXPORT(0x030980ac, &FileDevice::getHandleBaseHandleBuffer_);

} // namespace sead
