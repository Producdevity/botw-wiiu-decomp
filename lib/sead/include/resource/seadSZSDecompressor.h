// Class and member names follow open-ead/sead (see CREDITS.md). Verified against Wii U v208.
#pragma once

#include "basis/seadTypes.h"
#include "botw/mem.h"

namespace sead {

/// Yaz0 is a byte-oriented LZ77 format. A flag byte tells for each of the next eight items whether
/// it is a literal byte, or a copy of earlier output: 4 bits of length, 12 bits of distance, and
/// another length byte if the length bits are zero.
class SZSDecompressor {
  public:
    enum Error : s32 {
        cError_InvalidData = -1,
        cError_BufferTooSmall = -2,
    };

    struct Header {
        be<u32> mMagic;
        be<u32> mDecompSize;
        be<u32> mAlignment;
        be<u32> mPadding;
    };
    BOTW_CHECK_SIZE(Header, 0x10);

    /// State between two calls of streamDecomp.
    class DecompContext {
      public:
        enum class Step : u32 {
            Normal = 0,
            CopyShort = 1, // The first byte of a copy has been read.
            CopyLong = 2,  // The extra length byte is missing.
        };

        static DecompContext* construct(DecompContext* self);
        void initialize(void* dst);

        gptr<u8> mDst;
        be<s32> mDstCount;
        be<s32> mForceDstCount;
        u8 mFlagMask;
        u8 mFlags;
        u8 mPackHigh;
        be<Step> mStep;
        be<u16> mLzOffset;
        u8 mHeaderSize;
    };
    BOTW_CHECK_SIZE(DecompContext, 0x18);
    BOTW_CHECK_OFFSET(DecompContext, mStep, 0x10);
    BOTW_CHECK_OFFSET(DecompContext, mHeaderSize, 0x16);

    static u32 getDecompSize(const void* src);
    static u32 getDecompAlignment(const void* src);

    /// Returns the size of the decompressed data or an Error.
    static s32 decomp(void* dst, u32 dstSize, const void* src);
    /// Decompresses the next part of a file. Returns the number of missing bytes or an Error.
    static s32 streamDecomp(DecompContext* context, const void* src, u32 len);

  private:
    friend struct SZSDecompressorExports;

    static s32 readHeader_(DecompContext* context, const u8* src, u32 len);
    static s32 decodeSZS_(void* dst, const void* src);
};

} // namespace sead
