// Verified against Wii U v208.
#pragma once

#include "basis/seadTypes.h"

namespace sead::detail {

struct StreamSpan64 {
    gptr<const u8> mBuffer;
    BOTW_PAD(0x04, 0x04);
    be<s64> mPosition;
    be<s64> mBaseOffset;
    be<s64> mSize;
};
BOTW_CHECK_SIZE(StreamSpan64, 0x20);

s64 seekStream64(StreamSpan64* self, s32 offset, u32 origin);
s32 checkStreamAvailable(void* self, s32 needed, StreamSpan64* stream);
s32 skipStream64(void* self, s32 offset, StreamSpan64* stream);
s32 readStream64(StreamSpan64* self, void* dst, u32 size);
s32 readByteStream64(StreamSpan64* self, u8* out);

} // namespace sead::detail
