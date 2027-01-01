#include <cstring>

#include "basis/seadTypes.h"
#include "botw/abi.h"

namespace agl {

/// Describes how the members of a uniform block are laid out in memory.
class UniformBlockLayout {
  public:
    struct Member {
        BOTW_PAD(0x00, 0x04);
        be<u16> mOffset;
        BOTW_PAD(0x06, 0x02);
        u8 mType;
        BOTW_PAD(0x09, 0x03);
    };
    BOTW_CHECK_SIZE(Member, 0x0c);
    BOTW_CHECK_OFFSET(Member, mType, 0x08);

    void setMember(u8* block, s32 memberIndex, const be<u32>* values, s32 arrayIndex,
                   s32 numRows) const;

    gptr<const gptr<const Member>> mMembers;
    BOTW_PAD(0x04, 0x24);
    gptr<const u8> mVtable;
};
BOTW_CHECK_OFFSET(UniformBlockLayout, mVtable, 0x28);

namespace {

// Offsets wrap around like 32-bit addresses.
u8* offsetBlock(u8* block, u32 offset) {
#if BOTW_GUEST_LAYOUT
    return botw::guest_to_host<u8>(botw::host_to_guest(block) + offset);
#else
    return block + static_cast<s32>(offset);
#endif
}

/// The GPU reads little-endian words.
[[maybe_unused]] void copyToUniformBlock(u8* dst, const be<u32>* src, s32 numRows, s32 rowStride,
                                         s32 numColumns) {
    for (; numRows > 0; --numRows) {
        for (s32 column = 0; column < numColumns; ++column) {
            const u32 value = *src++;
            std::memcpy(dst + column * 4, &value, sizeof(value));
        }
        dst = offsetBlock(dst, static_cast<u32>(rowStride) * 4u);
    }
}

} // namespace

void UniformBlockLayout::setMember(u8* block, s32 memberIndex, const be<u32>* values,
                                   s32 arrayIndex, s32 numRows) const {
#if BOTW_GUEST_LAYOUT
    constexpr u32 cNumColumnsTableAddr = 0x10362a70u;
    constexpr u32 cGetStrideVtableOffset = 0x1c;
    const Member* member = &mMembers->get()[memberIndex];
    const s32 numColumns = *botw::guest_to_host<u8>(cNumColumnsTableAddr + member->mType * 4u);
    const u32 getStride = *reinterpret_cast<const be<u32>*>(mVtable.get() + cGetStrideVtableOffset);
    const s32 stride = botw::abi::call<s32>(getStride, this, static_cast<u32>(member->mType));
    const u32 offset =
        member->mOffset + static_cast<u32>(stride) * static_cast<u32>(arrayIndex) * 4u;
    copyToUniformBlock(offsetBlock(block, offset), values, numRows, stride, numColumns);
#endif
}

/// Vertex or index data that is shared with the GPU.
struct StreamBuffer {
    void flush(bool swapWords);

    gptr<u8> mData;
    be<u32> mSize;
    u8 mIsFlushed;
};
BOTW_CHECK_OFFSET(StreamBuffer, mIsFlushed, 0x08);

void StreamBuffer::flush(bool swapWords) {
#if BOTW_GUEST_LAYOUT
    constexpr u32 cDCFlushRangeAddr = 0x04004e50u;
    constexpr u32 cGX2InvalidateAddr = 0x040046d0u;
    constexpr u32 cFlushCpuCacheAddr = 0x1047eea5u;
    constexpr u32 cInvalidateGpuCacheAddr = 0x1047eea6u;
    constexpr u32 cInvalidateAttributeBuffer = 4;

    if (swapWords) {
        u8* data = mData;
        const u32 numWords = mSize / 4u;
        for (u32 i = 0; i < numWords; ++i) {
            const u32 value = *reinterpret_cast<const be<u32>*>(data + i * 4u);
            std::memcpy(data + i * 4u, &value, sizeof(value));
        }
    }
    if (*botw::guest_to_host<u8>(cFlushCpuCacheAddr) != 0)
        botw::abi::call<void>(cDCFlushRangeAddr, mData.get(), static_cast<u32>(mSize));
    if (*botw::guest_to_host<u8>(cInvalidateGpuCacheAddr) != 0) {
        botw::abi::call<void>(cGX2InvalidateAddr, cInvalidateAttributeBuffer, mData.get(),
                              static_cast<u32>(mSize));
    }
#endif
    mIsFlushed = 1;
}

BOTW_EXPORT(0x03a83cf0, &copyToUniformBlock);
BOTW_EXPORT(0x03a83f6c, &UniformBlockLayout::setMember);
BOTW_EXPORT(0x03b684d8, &StreamBuffer::flush);

} // namespace agl
