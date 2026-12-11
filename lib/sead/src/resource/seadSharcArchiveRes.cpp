// Adapted from open-ead/sead (see CREDITS.md) and verified against Wii U v208.
#include "resource/seadSharcArchiveRes.h"

namespace sead {

namespace {

#if BOTW_GUEST_LAYOUT
constexpr u32 kBufferedSafeStringFormat = 0x030b0e10u;
constexpr u32 kOSBlockMove = 0x04004fd0u;
constexpr u32 kSafeStringVtable = 0x10263910u;
constexpr u32 kEmptyCharAddr = 0x10263a00u;
constexpr u32 kHashFormatAddr = 0x10418584u;

u32 boundedStrLen(const char* str, u8 nul) {
    u32 len = 0;
    if (static_cast<u8>(str[0]) == nul)
        return 0;
    while (true) {
        ++len;
        if (static_cast<s32>(len) > 0x80000)
            return len;
        if (static_cast<u8>(str[len]) == nul)
            return len;
    }
}
#endif

} // namespace

u32 SharcArchiveRes::readDirectoryImpl_(be<u32>* handle, DirectoryEntry* entries, u32 max_count) {
#if BOTW_GUEST_LAYOUT
    const u8 nul = *botw::guest_to_host<u8>(kEmptyCharAddr);
    u32 count = 0;
    while (true) {
        const u32 idx = handle->get() + count;
        if (idx >= static_cast<u32>(mFATBlockHeader->mFileNum.get()) || count >= max_count) {
            *handle = idx;
            return count;
        }

        const FATEntry& entry = mFATEntries.get()[idx];
        const u32 name_off_raw = entry.mNameOffset.get();
        if (name_off_raw == 0u) {
            botw::abi::call<void>(kBufferedSafeStringFormat, &entries[count].mName,
                                  botw::guest_to_host<const char>(kHashFormatAddr),
                                  entry.mHash.get());
        } else {
            const u32 rel = name_off_raw & 0x00ffffffu;
            const u32 fnt_addr = mFNTBlock.raw();
            if (fnt_addr + rel > mDataBlock.raw()) {
                const_cast<char*>(entries[count].mName.mStringTop.get())[0] =
                    static_cast<char>(nul);
            } else {
                const char* src_raw = botw::guest_to_host<const char>(fnt_addr + (rel << 2));
                botw::GuestLocal<SafeString> src(src_raw);
                botw::abi::vcall<void>(src.ptr(), kSafeStringVtable, 2);
                char* dst = const_cast<char*>(entries[count].mName.mStringTop.get());
                const char* src_ptr = src->cstr();
                if (dst != src_ptr) {
                    botw::abi::vcall<void>(src.ptr(), kSafeStringVtable, 2);
                    s32 len = static_cast<s32>(boundedStrLen(src->cstr(), nul));
                    const s32 cap = entries[count].mName.mBufferSize.get();
                    if (len >= cap)
                        len = cap - 1;
                    botw::abi::call<void>(kOSBlockMove, dst, src_ptr, static_cast<u32>(len), 0u);
                    dst[len] = static_cast<char>(nul);
                }
            }
        }
        entries[count].mIsDirectory = 0;
        ++count;
    }
#else
    (void)handle;
    (void)entries;
    (void)max_count;
    return 0;
#endif
}

BOTW_EXPORT(0x04214f68, &SharcArchiveRes::readDirectoryImpl_);

} // namespace sead
