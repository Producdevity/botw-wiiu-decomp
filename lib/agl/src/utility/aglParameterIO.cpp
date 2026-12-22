// Adapted from open-ead/agl (see CREDITS.md) and verified against Wii U v208.
#include "utility/aglParameterIO.h"

#include <cstring>

#include "botw/abi.h"

namespace agl::utl {

namespace {

constexpr s32 kMaxStringLength = 0x80000;

#if BOTW_GUEST_LAYOUT
constexpr u32 kOperatorNew = 0x0308e578u;
constexpr u32 kBufferedSafeStringInit = 0x030b0fbcu;
constexpr u32 kBlockMove = 0x04004fd0u;
constexpr u32 kSetParameterListName = 0x03ad4148u;
constexpr u32 kBufferedSafeStringVtable = 0x10263950u;
constexpr u32 kFixedString64Vtable = 0x1036c780u;
constexpr u32 kFixedString256BaseVtable = 0x1036c7b8u;
constexpr u32 kFixedString256Vtable = 0x1036c7e8u;
constexpr u32 kEmptyStringAddr = 0x10549fecu;
constexpr u32 kNullCharAddr = 0x10263a00u;
constexpr u32 kRootNameAddr = 0x1036c934u;
#endif

void copyIntoBuffered(sead::BufferedSafeString& dst, const sead::SafeString& src) {
#if BOTW_GUEST_LAYOUT
    const u32 dst_addr = dst.mStringTop.raw();
    src.callAssureTermination();
    const u32 src_addr = src.mStringTop.raw();
    if (dst_addr == src_addr)
        return;

    src.callAssureTermination();
    const u8 nul = *botw::guest_to_host<const u8>(kNullCharAddr);
    const auto* scan = botw::guest_to_host<const u8>(src_addr);
    s32 length = 0;
    while (*scan != nul) {
        ++length;
        ++scan;
        if (length > kMaxStringLength) {
            length = 0;
            break;
        }
    }

    const s32 buf_size = static_cast<s32>(dst.mBufferSize);
    if (length >= buf_size)
        length = buf_size - 1;

    botw::abi::call<void>(kBlockMove, dst_addr, src_addr, static_cast<u32>(length), 0u);
    *botw::guest_to_host<u8>(dst_addr + static_cast<u32>(length)) = nul;
#else
    auto* dst_buf = const_cast<char*>(dst.cstr());
    const char* src_buf = src.cstr();
    if (dst_buf == nullptr || src_buf == nullptr || dst_buf == src_buf)
        return;

    s32 length = 0;
    while (src_buf[length] != '\0') {
        ++length;
        if (length > kMaxStringLength) {
            length = 0;
            break;
        }
    }

    const s32 buf_size = static_cast<s32>(dst.mBufferSize);
    if (length >= buf_size)
        length = buf_size - 1;

    if (length > 0)
        std::memmove(dst_buf, src_buf, static_cast<size_t>(length));
    dst_buf[length] = '\0';
#endif
}

template <s32 N>
void initFixedString(sead::FixedSafeString<N>& str, [[maybe_unused]] u32 final_vtbl) {
    str.mStringTop = str.mBuffer;
    str.mBufferSize = N;
#if BOTW_GUEST_LAYOUT
    str.mVtable = gptr<const void>::from_raw(kBufferedSafeStringVtable);
    botw::abi::call<void>(kBufferedSafeStringInit, &str);
    str.mVtable = gptr<const void>::from_raw(final_vtbl);
#else
    str.mBuffer[N - 1] = '\0';
#endif
}

[[maybe_unused]] IParameterIO* constructIParameterIO(IParameterIO* self,
                                                     const sead::SafeString* name, u32 version) {
#if BOTW_GUEST_LAYOUT
    if (self == nullptr) {
        self = botw::abi::call<IParameterIO*>(kOperatorNew, static_cast<u32>(sizeof(IParameterIO)));
        if (self == nullptr)
            return nullptr;
    }

    botw::abi::call<void>(kIParameterListCtor, self);
    self->mVtable = gptr<const void>::from_raw(IParameterIO::kVtable);

    initFixedString(self->mType, kFixedString64Vtable);
    *botw::guest_to_host<u8>(self->mType.mStringTop.raw()) =
        *botw::guest_to_host<const u8>(kNullCharAddr);

    self->mDelegate = nullptr;

    initFixedString(self->mPath, kFixedString256BaseVtable);
    const auto* empty_str = botw::guest_to_host<const sead::SafeString>(kEmptyStringAddr);
    copyIntoBuffered(self->mPath, *empty_str);
    self->mPath.mVtable = gptr<const void>::from_raw(kFixedString256Vtable);

    self->mResFileSize = 0u;
    self->mFlags = 0u;

    copyIntoBuffered(self->mType, *name);
    self->mVersion = version;

    botw::GuestLocal<sead::SafeString> root_name(sead::SafeString::fromGuestAddr(kRootNameAddr));
    botw::abi::call<void>(kSetParameterListName, self, root_name.ptr());
    return self;
#else
    if (self == nullptr)
        return nullptr;

    initFixedString(self->mType, 0u);
    self->mType.mBuffer[0] = '\0';
    self->mDelegate = nullptr;
    initFixedString(self->mPath, 0u);
    self->mPath.mBuffer[0] = '\0';
    self->mResFileSize = 0u;
    self->mFlags = 0u;
    if (name != nullptr)
        copyIntoBuffered(self->mType, *name);
    self->mVersion = version;
    return self;
#endif
}

} // namespace

BOTW_EXPORT(0x03ad3140, &constructIParameterIO);

} // namespace agl::utl
