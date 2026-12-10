// Verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "stream/seadStreamSpan64.h"

namespace sead {

namespace {

constexpr u32 kMemcpyAddr = 0x04005298u;

} // namespace

namespace detail {

s32 readStream64(StreamSpan64* self, void* dst, u32 size) {
    if (dst == nullptr)
        return 0;

    const s64 pos = static_cast<s64>(self->mPosition);
    const s64 buf_off = static_cast<s64>(self->mSize);
    const s64 buf_size = static_cast<s64>(self->mBaseOffset);

    if (pos < buf_off) {
        const u32 gap = static_cast<u32>(buf_off) - static_cast<u32>(pos);
        if (size < gap) {
            self->mPosition = pos + static_cast<s64>(size);
            return 0;
        }
        const u32 rem = size - gap;
        if (static_cast<s64>(rem) > buf_size)
            return 0;

#if BOTW_GUEST_LAYOUT
        const u32 dst_addr = botw::host_to_guest(dst) + gap;
        botw::abi::call<void>(kMemcpyAddr, dst_addr, self->mBuffer.raw(), rem);
#else
        botw::abi::call<void>(kMemcpyAddr, static_cast<u8*>(dst) + gap,
                              static_cast<const u8*>(self->mBuffer), rem);
#endif
        self->mPosition = pos + static_cast<s64>(size);
        return 0;
    }

    const s64 rel = pos - buf_off;
    if (rel + static_cast<s64>(size) > buf_size)
        return 0;

#if BOTW_GUEST_LAYOUT
    const u32 src_addr = self->mBuffer.raw() + static_cast<u32>(rel);
    botw::abi::call<void>(kMemcpyAddr, dst, src_addr, size);
#else
    botw::abi::call<void>(kMemcpyAddr, dst,
                          static_cast<const u8*>(self->mBuffer) + static_cast<u32>(rel), size);
#endif
    self->mPosition = pos + static_cast<s64>(size);
    return 0;
}

s32 readByteStream64(StreamSpan64* self, u8* out) {
    const s64 pos = static_cast<s64>(self->mPosition);
    const s64 buf_off = static_cast<s64>(self->mSize);
    if (pos < buf_off) {
        self->mPosition = pos + 1;
        return 1;
    }
    if (out != nullptr) {
#if BOTW_GUEST_LAYOUT
        const u32 addr = self->mBuffer.raw() + static_cast<u32>(pos - buf_off);
        *out = *botw::guest_to_host<const u8>(addr);
#else
        *out = static_cast<const u8*>(self->mBuffer)[static_cast<u32>(pos - buf_off)];
#endif
    }
    self->mPosition = pos + 1;
    return 0;
}

s32 readBytesStream64(void* /*self*/, void* dst, s32 size, StreamSpan64* stream) {
    if (stream == nullptr)
        return 0;
    if (checkStreamAvailable(nullptr, size, stream) != 0)
        return -128;
    if (dst != nullptr)
        readStream64(stream, dst, static_cast<u32>(size));
    return 0;
}

struct U16Buf {
    u8 bytes[2]{};
};

s32 readU16Stream64(void* /*self*/, void* dst, s32 size, StreamSpan64* stream) {
    botw::GuestLocal<U16Buf> buf;
    s32 rc = 0;
    if (stream != nullptr) {
        if (checkStreamAvailable(nullptr, size, stream) != 0)
            return -128;
        if (skipStream64(nullptr, size, stream) == size)
            return 0;

        for (s32 i = 2 - size; i < 2; ++i)
            rc = readByteStream64(stream, buf->bytes + i);
    }

    if (dst != nullptr && rc == 0)
        botw::abi::call<void>(kMemcpyAddr, dst, buf->bytes, 2u);
    return 0;
}

} // namespace detail

using detail::readBytesStream64;
using detail::readByteStream64;
using detail::readStream64;
using detail::readU16Stream64;

BOTW_EXPORT(0x03c92d30, &readStream64);
BOTW_EXPORT(0x03c9a88c, &readStream64);
BOTW_EXPORT(0x03c9bf90, &readStream64);
BOTW_EXPORT(0x03c9d6c4, &readStream64);
BOTW_EXPORT(0x03c9e610, &readStream64);
BOTW_EXPORT(0x03ca03a4, &readStream64);
BOTW_EXPORT(0x03ca0a9c, &readStream64);
BOTW_EXPORT(0x03ca1654, &readStream64);
BOTW_EXPORT(0x03ca337c, &readStream64);
BOTW_EXPORT(0x03ca41e8, &readStream64);
BOTW_EXPORT(0x03ca4a78, &readStream64);
BOTW_EXPORT(0x03ca52d4, &readStream64);
BOTW_EXPORT(0x03ca5efc, &readStream64);
BOTW_EXPORT(0x03ca66a8, &readStream64);
BOTW_EXPORT(0x03ca710c, &readStream64);
BOTW_EXPORT(0x03ca78fc, &readStream64);
BOTW_EXPORT(0x03ca817c, &readStream64);
BOTW_EXPORT(0x03cabe38, &readStream64);
BOTW_EXPORT(0x03caf468, &readStream64);
BOTW_EXPORT(0x03cb297c, &readStream64);
BOTW_EXPORT(0x03cb3d68, &readStream64);
BOTW_EXPORT(0x03cb43d8, &readStream64);
BOTW_EXPORT(0x03cb4e28, &readStream64);
BOTW_EXPORT(0x03cb572c, &readStream64);
BOTW_EXPORT(0x03cb7944, &readStream64);
BOTW_EXPORT(0x03cb7fb8, &readStream64);
BOTW_EXPORT(0x03cb89bc, &readStream64);
BOTW_EXPORT(0x03cb92a0, &readStream64);
BOTW_EXPORT(0x03cba908, &readStream64);
BOTW_EXPORT(0x03cbb170, &readStream64);
BOTW_EXPORT(0x03cbc77c, &readStream64);
BOTW_EXPORT(0x03cbd018, &readStream64);
BOTW_EXPORT(0x03cbdb38, &readStream64);
BOTW_EXPORT(0x03cbf054, &readStream64);
BOTW_EXPORT(0x03cbfefc, &readStream64);
BOTW_EXPORT(0x03cc0578, &readStream64);
BOTW_EXPORT(0x03cc1514, &readStream64);
BOTW_EXPORT(0x03cc1c84, &readStream64);
BOTW_EXPORT(0x03cc2300, &readStream64);
BOTW_EXPORT(0x03cc3c8c, &readStream64);
BOTW_EXPORT(0x03cc43dc, &readStream64);
BOTW_EXPORT(0x03cc4e50, &readStream64);
BOTW_EXPORT(0x03cc66dc, &readStream64);
BOTW_EXPORT(0x03cc72c4, &readStream64);

BOTW_EXPORT(0x03c92cb8, &readByteStream64);
BOTW_EXPORT(0x03c9a814, &readByteStream64);
BOTW_EXPORT(0x03c9bf18, &readByteStream64);
BOTW_EXPORT(0x03c9d64c, &readByteStream64);
BOTW_EXPORT(0x03c9e598, &readByteStream64);
BOTW_EXPORT(0x03c9ef08, &readByteStream64);
BOTW_EXPORT(0x03c9fce8, &readByteStream64);
BOTW_EXPORT(0x03ca032c, &readByteStream64);
BOTW_EXPORT(0x03ca15dc, &readByteStream64);
BOTW_EXPORT(0x03ca3304, &readByteStream64);
BOTW_EXPORT(0x03ca4170, &readByteStream64);
BOTW_EXPORT(0x03ca4a00, &readByteStream64);
BOTW_EXPORT(0x03ca525c, &readByteStream64);
BOTW_EXPORT(0x03ca5e84, &readByteStream64);
BOTW_EXPORT(0x03ca7094, &readByteStream64);
BOTW_EXPORT(0x03ca7884, &readByteStream64);
BOTW_EXPORT(0x03ca8104, &readByteStream64);
BOTW_EXPORT(0x03cabdc0, &readByteStream64);
BOTW_EXPORT(0x03caed1c, &readByteStream64);
BOTW_EXPORT(0x03cb2904, &readByteStream64);
BOTW_EXPORT(0x03cb3cf0, &readByteStream64);
BOTW_EXPORT(0x03cb4360, &readByteStream64);
BOTW_EXPORT(0x03cb4db0, &readByteStream64);
BOTW_EXPORT(0x03cb56b4, &readByteStream64);
BOTW_EXPORT(0x03cb7f40, &readByteStream64);
BOTW_EXPORT(0x03cb8944, &readByteStream64);
BOTW_EXPORT(0x03cb9228, &readByteStream64);
BOTW_EXPORT(0x03cba34c, &readByteStream64);
BOTW_EXPORT(0x03cba890, &readByteStream64);
BOTW_EXPORT(0x03cbb0f8, &readByteStream64);
BOTW_EXPORT(0x03cbc704, &readByteStream64);
BOTW_EXPORT(0x03cbcfa0, &readByteStream64);
BOTW_EXPORT(0x03cbdac0, &readByteStream64);
BOTW_EXPORT(0x03cbefdc, &readByteStream64);
BOTW_EXPORT(0x03cbf928, &readByteStream64);
BOTW_EXPORT(0x03cbfe84, &readByteStream64);
BOTW_EXPORT(0x03cc0500, &readByteStream64);
BOTW_EXPORT(0x03cc1c0c, &readByteStream64);
BOTW_EXPORT(0x03cc2288, &readByteStream64);
BOTW_EXPORT(0x03cc36c0, &readByteStream64);
BOTW_EXPORT(0x03cc4364, &readByteStream64);
BOTW_EXPORT(0x03cc4dd8, &readByteStream64);
BOTW_EXPORT(0x03cc56a4, &readByteStream64);
BOTW_EXPORT(0x03cc5ee4, &readByteStream64);
BOTW_EXPORT(0x03cc6664, &readByteStream64);
BOTW_EXPORT(0x03cc724c, &readByteStream64);

BOTW_EXPORT(0x03c9332c, &readBytesStream64);
BOTW_EXPORT(0x03ca0684, &readBytesStream64);
BOTW_EXPORT(0x03ca0d7c, &readBytesStream64);
BOTW_EXPORT(0x03ca1934, &readBytesStream64);
BOTW_EXPORT(0x03ca365c, &readBytesStream64);
BOTW_EXPORT(0x03ca44c8, &readBytesStream64);
BOTW_EXPORT(0x03ca4d58, &readBytesStream64);
BOTW_EXPORT(0x03ca61dc, &readBytesStream64);
BOTW_EXPORT(0x03ca6988, &readBytesStream64);
BOTW_EXPORT(0x03ca73ec, &readBytesStream64);
BOTW_EXPORT(0x03caf748, &readBytesStream64);
BOTW_EXPORT(0x03cb5a0c, &readBytesStream64);
BOTW_EXPORT(0x03cb7c24, &readBytesStream64);
BOTW_EXPORT(0x03cb8298, &readBytesStream64);
BOTW_EXPORT(0x03cbabe8, &readBytesStream64);
BOTW_EXPORT(0x03cbf334, &readBytesStream64);
BOTW_EXPORT(0x03cc17f4, &readBytesStream64);
BOTW_EXPORT(0x03cc3f6c, &readBytesStream64);
BOTW_EXPORT(0x03cc46bc, &readBytesStream64);
BOTW_EXPORT(0x03cc5130, &readBytesStream64);
BOTW_EXPORT(0x03cc69bc, &readBytesStream64);
BOTW_EXPORT(0x03cc75a4, &readBytesStream64);

BOTW_EXPORT(0x03c9e96c, &readU16Stream64);
BOTW_EXPORT(0x03c9f1d0, &readU16Stream64);
BOTW_EXPORT(0x03c9ffb0, &readU16Stream64);
BOTW_EXPORT(0x03ca0794, &readU16Stream64);
BOTW_EXPORT(0x03ca376c, &readU16Stream64);
BOTW_EXPORT(0x03ca4e68, &readU16Stream64);
BOTW_EXPORT(0x03ca62ec, &readU16Stream64);
BOTW_EXPORT(0x03ca74fc, &readU16Stream64);
BOTW_EXPORT(0x03caefe4, &readU16Stream64);
BOTW_EXPORT(0x03cb2cd8, &readU16Stream64);
BOTW_EXPORT(0x03cb4734, &readU16Stream64);
BOTW_EXPORT(0x03cb5184, &readU16Stream64);
BOTW_EXPORT(0x03cb83a8, &readU16Stream64);
BOTW_EXPORT(0x03cbfbf0, &readU16Stream64);
BOTW_EXPORT(0x03cc3988, &readU16Stream64);
BOTW_EXPORT(0x03cc596c, &readU16Stream64);
BOTW_EXPORT(0x03cc6acc, &readU16Stream64);

} // namespace sead
