// Adapted from open-ead/sead (see CREDITS.md) and verified against Wii U v208.
#include "resource/seadSharcArchiveRes.h"

#include <new>

#include "botw/globals.h"

namespace sead {

namespace {

#if BOTW_GUEST_LAYOUT
constexpr u32 kBufferedSafeStringFormat = 0x030b0e10u;
constexpr u32 kHashFormatAddr = 0x10418584u;
#endif

constexpr u32 kOperatorNew = 0x0308e578u;
constexpr u32 kHostEndian = 0x10549fe8u;

constexpr u32 kEndianBig = 0;
constexpr u32 kEndianLittle = 1;

constexpr u32 kVersion = 0x100;
constexpr u32 kMaxFileNum = 0x3fff;
constexpr u32 kNameOffsetMask = 0xffffff;

const SharcArchiveRes::FATEntry& getEntry(const SharcArchiveRes::FATEntry* entries, u32 id) {
#if BOTW_GUEST_LAYOUT
    // Guest addresses wrap around.
    const u32 offset = id * static_cast<u32>(sizeof(SharcArchiveRes::FATEntry));
    return *botw::guest_to_host<const SharcArchiveRes::FATEntry>(botw::host_to_guest(entries) +
                                                                 offset);
#else
    return entries[id];
#endif
}

bool hasSignature(const char (&actual)[4], const char* expected) {
    for (s32 i = 0; i < 4; ++i) {
        if (actual[i] != expected[i])
            return false;
    }
    return true;
}

} // namespace

SharcArchiveRes::SharcArchiveRes() {
    mFATBlockHeader = nullptr;
    mFNTBlock = nullptr;
    mArchiveBlockHeader = nullptr;
    setVtable(kVtable);
    mFATEntries.mBuffer = nullptr;
    mFATEntries.mSize = 0;
    mEndianType = kEndianBig;
    mDataBlock = nullptr;
}

u8* SharcArchiveRes::getFileImpl_(const SafeString& path, FileInfo* info) {
    const s32 entry_id = callVirtual<s32>(kVtConvertPathToEntryID, &path);
    if (entry_id < 0)
        return nullptr;
    return callVirtual<u8*>(kVtGetFileFast, entry_id, info);
}

u8* SharcArchiveRes::getFileFastImpl_(s32 entry_id, FileInfo* info) {
    if (entry_id < 0 || entry_id >= mFATEntries.size())
        return nullptr;

    const FATEntry& entry = getEntry(mFATEntries.mBuffer, static_cast<u32>(entry_id));
    const u32 start = entry.mDataBeginOffset;
    if (info) {
        const u32 end = entry.mDataEndOffset;
        if (start > end)
            return nullptr;
        info->mStartOffset = start;
        info->mLength = end - start;
    }
#if BOTW_GUEST_LAYOUT
    return botw::guest_to_host<u8>(mDataBlock.raw() + start);
#else
    return const_cast<u8*>(mDataBlock) + start;
#endif
}

s32 SharcArchiveRes::convertPathToEntryIDImpl_(const SafeString& path) {
    const u32 hash = calcHash32(path, mFATBlockHeader->mHashKey);
    const s32 size = mFATEntries.size();
    s32 id = binarySearch_(hash, mFATEntries.mBuffer, 0, size);
    if (id == -1)
        return -1;

    const u32 found_name_offset = getEntry(mFATEntries.mBuffer, static_cast<u32>(id)).mNameOffset;
    if (found_name_offset == 0)
        return id;

    // Start with the first of the files that have this hash.
    id -= static_cast<s32>(found_name_offset >> 24) - 1;
    for (; id < size; ++id) {
        const FATEntry& entry = getEntry(mFATEntries.mBuffer, static_cast<u32>(id));
        if (entry.mHash != hash)
            return -1;

        const char* const entry_name = getName_(entry.mNameOffset);
        if (!entry_name)
            return -1;

        const botw::GuestLocal<SafeString> name(entry_name);
        if (path.isEqual(*name))
            break;
    }
    return id;
}

bool SharcArchiveRes::openDirectoryImpl_(be<u32>* handle, const SafeString& path) {
    if (path.cstr()[0] != '\0') {
        const botw::GuestLocal<SafeString> root(botw::guest_rodata_cstr("/"));
        if (!path.isEqual(*root))
            return false;
    }
    *handle = 0;
    return true;
}

bool SharcArchiveRes::isExistFileImpl_(const SafeString& path) {
    const u32 hash = calcHash32(path, mFATBlockHeader->mHashKey);
    return binarySearch_(hash, mFATEntries.mBuffer, 0, mFATEntries.size()) != -1;
}

bool SharcArchiveRes::prepareArchive_(const u8* archive) {
    if (!archive)
        return false;

    const auto* const header = reinterpret_cast<const ArchiveBlockHeader*>(archive);
    mArchiveBlockHeader = header;
    if (!hasSignature(header->mSignature, "SARC"))
        return false;

    const bool is_big_endian =
        header->mByteOrderMark[0] == 0xfe && header->mByteOrderMark[1] == 0xff;
    mEndianType = is_big_endian ? kEndianBig : kEndianLittle;
    if (mEndianType != botw::global_at<be<u32>, kHostEndian>())
        return false;
    if (header->mVersion != kVersion || header->mHeaderSize != sizeof(ArchiveBlockHeader))
        return false;

    const auto* const fat =
        reinterpret_cast<const FATBlockHeader*>(archive + sizeof(ArchiveBlockHeader));
    mFATBlockHeader = fat;
    if (!hasSignature(fat->mSignature, "SFAT"))
        return false;
    if (fat->mHeaderSize != sizeof(FATBlockHeader) || fat->mFileNum > kMaxFileNum)
        return false;

    const auto* const entries = reinterpret_cast<const FATEntry*>(fat + 1);
    const u32 file_num = fat->mFileNum;
    if (file_num > 0) {
        mFATEntries.mBuffer = entries;
        mFATEntries.mSize = static_cast<s32>(file_num);
    }

    const auto* const fnt = reinterpret_cast<const FNTBlockHeader*>(entries + file_num);
    if (!hasSignature(fnt->mSignature, "SFNT") || fnt->mHeaderSize != sizeof(FNTBlockHeader))
        return false;

    const auto* const names = reinterpret_cast<const char*>(fnt + 1);
    mFNTBlock = names;
    const u32 data_offset = header->mDataBlockOffset;
    if (reinterpret_cast<const u8*>(names) - archive > static_cast<s64>(data_offset))
        return false;

    mDataBlock = archive + data_offset;
    return true;
}

const char* SharcArchiveRes::getName_(u32 name_offset) const {
    const u32 offset = name_offset & kNameOffsetMask;
    // The original compares the offset without multiplying it.
    const char* const names = mFNTBlock;
    const u8* const data = mDataBlock;
    if (names + offset > reinterpret_cast<const char*>(data))
        return nullptr;
    return names + offset * sizeof(u32);
}

u32 SharcArchiveRes::calcHash32(const SafeString& str, u32 key) {
    str.callAssureTermination();
    u32 hash = 0;
    for (const char* c = str.cstr(); *c != '\0'; ++c)
        hash = hash * key + static_cast<u32>(static_cast<s8>(*c));
    return hash;
}

s32 SharcArchiveRes::binarySearch_(u32 hash, const FATEntry* entries, s32 start, s32 end) {
    while (true) {
        const s32 middle = static_cast<s32>(static_cast<u32>(start) + static_cast<u32>(end)) / 2;
        const u32 middle_hash = getEntry(entries, static_cast<u32>(middle)).mHash;
        if (middle_hash == hash)
            return middle;

        // Stop if the range does not get smaller.
        s32& bound = middle_hash > hash ? end : start;
        if (bound == middle)
            return -1;
        bound = middle;
    }
}

u32 SharcArchiveRes::readDirectoryImpl_(be<u32>* handle, DirectoryEntry* entries, u32 max_count) {
    u32 count = 0;
    while (true) {
        const u32 id = *handle + count;
        if (id >= mFATBlockHeader->mFileNum || count >= max_count) {
            *handle = id;
            return count;
        }

        const FATEntry& entry = getEntry(mFATEntries.mBuffer, id);
        BufferedSafeString& out_name = entries[count].mName;
        const u32 name_offset = entry.mNameOffset;
        if (name_offset == 0) {
#if BOTW_GUEST_LAYOUT
            botw::abi::call<void>(kBufferedSafeStringFormat, &out_name,
                                  botw::guest_to_host<const char>(kHashFormatAddr),
                                  static_cast<u32>(entry.mHash));
#endif
        } else if (const char* const name = getName_(name_offset)) {
            out_name.assignCopy(*botw::GuestLocal<SafeString>(name));
        } else {
            const_cast<char*>(out_name.cstr())[0] = '\0';
        }
        entries[count].mIsDirectory = 0;
        ++count;
    }
}

namespace {

[[maybe_unused]] SharcArchiveRes* constructSharcArchiveRes(SharcArchiveRes* self) {
    if (!self) {
        self = botw::abi::call<SharcArchiveRes*>(kOperatorNew,
                                                 static_cast<u32>(sizeof(SharcArchiveRes)));
    }
    return self ? new (self) SharcArchiveRes : nullptr;
}

} // namespace

BOTW_EXPORT(0x04214a10, &constructSharcArchiveRes);
BOTW_EXPORT(0x04214b28, &SharcArchiveRes::getFileImpl_);
BOTW_EXPORT(0x04214ba8, &SharcArchiveRes::getFileFastImpl_);
BOTW_EXPORT(0x04214c00, &SharcArchiveRes::calcHash32);
BOTW_EXPORT(0x04214c74, &SharcArchiveRes::binarySearch_);
BOTW_EXPORT(0x04214cc0, &SharcArchiveRes::convertPathToEntryIDImpl_);
BOTW_EXPORT(0x04214e50, &SharcArchiveRes::openDirectoryImpl_);
BOTW_EXPORT(0x04215104, &SharcArchiveRes::isExistFileImpl_);
BOTW_EXPORT(0x04215158, &SharcArchiveRes::prepareArchive_);
BOTW_EXPORT(0x04214f68, &SharcArchiveRes::readDirectoryImpl_);

} // namespace sead
