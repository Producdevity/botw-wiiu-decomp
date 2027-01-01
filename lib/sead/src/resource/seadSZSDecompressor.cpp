// Class and member names follow open-ead/sead (see CREDITS.md). Verified against Wii U v208.
#include "resource/seadSZSDecompressor.h"

#include <cstring>

#include "botw/abi.h"

namespace sead {

namespace {

constexpr u32 cMagic = 0x59617a30; // "Yaz0"
constexpr u32 cCacheLineSize = 32;
constexpr u32 cFirstFlag = 0x80;

bool isCacheLineStart(const u8* ptr) {
    return (reinterpret_cast<uintptr_t>(ptr) & (cCacheLineSize - 1)) == 0;
}

/// The original clears cache lines before it writes to them, so that they are not read from memory.
/// This is visible: the rest of the last line is filled with zeros.
void zeroCacheLine(u8* ptr) {
    std::memset(ptr - (reinterpret_cast<uintptr_t>(ptr) & (cCacheLineSize - 1)), 0, cCacheLineSize);
}

/// The source and the destination may overlap, which repeats the bytes in between.
void copyBytes(u8* dst, const u8* src, u32 count) {
    do {
        *dst++ = *src++;
    } while (--count != 0);
}

u32 readHeaderWord(const be<u32>* word) {
#if BOTW_GUEST_LAYOUT
    // Conversion functions, indexed by the endianness of the host.
    constexpr u32 cHostEndianAddr = 0x10549fe8u;
    constexpr u32 cConvertFunctionsAddr = 0x102630e8u;
    const u32 endian = *botw::guest_to_host<be<u32>>(cHostEndianAddr);
    const u32 convert = *botw::guest_to_host<be<u32>>(cConvertFunctionsAddr + endian * 4u);
    return botw::abi::call<u32>(convert, static_cast<u32>(*word));
#else
    u8 bytes[4];
    std::memcpy(bytes, word, sizeof(bytes));
    return u32(bytes[0]) << 24 | u32(bytes[1]) << 16 | u32(bytes[2]) << 8 | u32(bytes[3]);
#endif
}

} // namespace

SZSDecompressor::DecompContext* SZSDecompressor::DecompContext::construct(DecompContext* self) {
    constexpr u32 cOperatorNewAddr = 0x0308e578u;
    if (!self) {
        self = botw::abi::call<DecompContext*>(cOperatorNewAddr,
                                               static_cast<u32>(sizeof(DecompContext)));
        if (!self)
            return nullptr;
    }
    self->initialize(nullptr);
    return self;
}

void SZSDecompressor::DecompContext::initialize(void* dst) {
    mDst = static_cast<u8*>(dst);
    mDstCount = 0;
    mForceDstCount = 0;
    mFlagMask = 0;
    mFlags = 0;
    mPackHigh = 0;
    mStep = Step::Normal;
    mLzOffset = 0;
    mHeaderSize = sizeof(Header);
}

u32 SZSDecompressor::getDecompSize(const void* src) {
    return readHeaderWord(&static_cast<const Header*>(src)->mDecompSize);
}

u32 SZSDecompressor::getDecompAlignment(const void* src) {
    return readHeaderWord(&static_cast<const Header*>(src)->mAlignment);
}

s32 SZSDecompressor::decomp(void* dst, u32 dstSize, const void* src) {
    if (readHeaderWord(&static_cast<const Header*>(src)->mMagic) != cMagic)
        return cError_InvalidData;
    if (dstSize < getDecompSize(src))
        return cError_BufferTooSmall;
    return decodeSZS_(dst, src);
}

/// Returns the number of bytes that were read or an error.
s32 SZSDecompressor::readHeader_(DecompContext* context, const u8* src, u32 len) {
    s32 numRead = 0;
    while (context->mHeaderSize != 0) {
        --context->mHeaderSize;
        const u32 remaining = context->mHeaderSize;
        if (remaining >= 12 && remaining < 16) {
            if (*src != ((cMagic >> ((remaining - 12) * 8)) & 0xffu))
                return cError_InvalidData;
        } else if (remaining >= 8) {
            // Invalid header sizes lead to larger shifts, which wrap around at 64 on PowerPC.
            const u32 shift = ((remaining - 8) * 8) & 0x3fu;
            const u32 value = *src;
            const u32 bits = shift < 32 ? value << shift : 0;
            context->mDstCount =
                static_cast<s32>(static_cast<u32>(static_cast<s32>(context->mDstCount)) | bits);
        }
        ++src;
        ++numRead;
        if (--len == 0 && context->mHeaderSize != 0)
            return numRead;
    }
    if (context->mForceDstCount > 0 && context->mForceDstCount < context->mDstCount)
        context->mDstCount = static_cast<s32>(context->mForceDstCount);
    return numRead;
}

s32 SZSDecompressor::streamDecomp(DecompContext* context, const void* srcData, u32 len) {
    using Step = DecompContext::Step;
    const u8* src = static_cast<const u8*>(srcData);

    if (context->mHeaderSize != 0) {
        const s32 numRead = readHeader_(context, src, len);
        if (numRead < 0)
            return numRead;
        src += numRead;
        len -= static_cast<u32>(numRead);
        if (len == 0) {
            if (context->mHeaderSize != 0)
                return cError_InvalidData;
            return context->mDstCount;
        }
    }

    u8* dst = context->mDst;
    s32 dstCount = context->mDstCount;
    u32 flagMask = context->mFlagMask;
    u32 flags = context->mFlags;
    u32 packHigh = context->mPackHigh;
    Step step = context->mStep;
    u32 lzOffset = context->mLzOffset;

    // Copies that exceed the output are an error, unless only a part of the file is wanted.
    const auto limitCount = [&](u32* count) {
        if (*count <= static_cast<u32>(dstCount))
            return true;
        *count = static_cast<u32>(dstCount) & 0xffffu;
        return context->mForceDstCount != 0;
    };

    while (dstCount > 0) {
        if (step == Step::CopyLong) {
            u32 count = *src++ + 18u;
            --len;
            if (!limitCount(&count))
                return cError_BufferTooSmall;
            dstCount = static_cast<s32>(static_cast<u32>(dstCount) - count);
            for (u32 offset = cCacheLineSize; offset < count; offset += cCacheLineSize)
                zeroCacheLine(dst + offset);
            copyBytes(dst, dst - lzOffset, count);
            dst += count;
            step = Step::Normal;
        } else if (step == Step::CopyShort) {
            const u32 pack = packHigh << 8 | *src++;
            --len;
            lzOffset = (pack & 0xfffu) + 1;
            u32 count = pack >> 12;
            if (count == 0) {
                step = Step::CopyLong;
            } else {
                count += 2;
                if (!limitCount(&count))
                    return cError_BufferTooSmall;
                dstCount = static_cast<s32>(static_cast<u32>(dstCount) - count);
                const u32 lineOffset =
                    static_cast<u32>(reinterpret_cast<uintptr_t>(dst)) & (cCacheLineSize - 1);
                if (lineOffset + count > cCacheLineSize)
                    zeroCacheLine(dst + count);
                copyBytes(dst, dst - lzOffset, count);
                dst += count;
                step = Step::Normal;
            }
        } else {
            if (flagMask == 0) {
                flagMask = cFirstFlag;
                flags = *src++;
                if (--len == 0)
                    break;
            }
            if ((flags & flagMask) != 0) {
                if (isCacheLineStart(dst))
                    zeroCacheLine(dst);
                *dst++ = *src++;
                --dstCount;
            } else {
                packHigh = *src++;
                step = Step::CopyShort;
            }
            --len;
            flagMask >>= 1;
        }
        if (len == 0)
            break;
    }

    context->mDst = dst;
    context->mDstCount = dstCount;
    context->mFlagMask = static_cast<u8>(flagMask);
    context->mFlags = static_cast<u8>(flags);
    context->mPackHigh = static_cast<u8>(packHigh);
    context->mStep = step;
    context->mLzOffset = static_cast<u16>(lzOffset);

    // Files are padded to 32 bytes.
    constexpr u32 cMaxPadding = 32;
    if (dstCount == 0 && context->mForceDstCount == 0 && len > cMaxPadding)
        return cError_InvalidData;
    return dstCount;
}

/// Decompresses a complete file. This is a handwritten assembly function in the original.
s32 SZSDecompressor::decodeSZS_(void* dstData, const void* srcData) {
    // Cache lines are only cleared as long as the end of the output is further away than the
    // longest possible copy and a cache line.
    constexpr s32 cUnclearedSize = 255 + 18 + 33;

    const s32 size =
        static_cast<s32>(static_cast<u32>(static_cast<const Header*>(srcData)->mDecompSize));
    const u8* src = static_cast<const u8*>(srcData) + sizeof(Header);
    u8* dst = static_cast<u8*>(dstData);
    u32 flagMask = 0;
    u32 flags = 0;

    const auto decode = [&](s32 remaining, bool clearLines) {
        const auto put = [&](u8 value) {
            if (clearLines && isCacheLineStart(dst - 1))
                zeroCacheLine(dst - 1 + cCacheLineSize);
            *dst++ = value;
        };
        while (true) {
            flagMask >>= 1;
            if (flagMask == 0) {
                flags = *src++;
                flagMask = cFirstFlag;
            }
            const u32 first = *src++;
            if ((flags & flagMask) != 0) {
                put(static_cast<u8>(first));
                // Files with a negative size only end with a copy.
                if (--remaining == 0)
                    break;
                continue;
            }
            const u32 distance = ((first & 0xfu) << 8 | *src++) + 1;
            u32 count = first >> 4;
            if (count == 0)
                count = *src++ + 16u;
            count += 2;
            remaining -= static_cast<s32>(count);
            if (!clearLines && remaining < 0)
                break;
            for (; count != 0; --count)
                put(*(dst - distance));
            if (remaining <= 0)
                break;
        }
        return remaining;
    };

    s32 remaining = size;
    if (size > cUnclearedSize) {
        remaining = decode(size - cUnclearedSize, true) + cUnclearedSize;
        if (remaining <= 0)
            return size;
    }
    decode(remaining, false);
    return size;
}

/// Loads a file in blocks. A worker thread decompresses each block while the next one is read.
class ParallelSZSDecompressor {
  public:
    void decompressBlock(u32 blockNumber);

    BOTW_PAD(0x000, 0x98);
    SZSDecompressor::DecompContext mContext;
    BOTW_PAD(0x0b0, 0x34);
    BOTW_PAD(0x0e4, 0x34);
    gptr<u8> mReadBuffers; // Two buffers that are used in turn.
    be<u32> mFileSize;
    be<u32> mBlockSize;
    be<s32> mStatus;
};
BOTW_CHECK_OFFSET(ParallelSZSDecompressor, mContext, 0x98);
BOTW_CHECK_OFFSET(ParallelSZSDecompressor, mReadBuffers, 0x118);
BOTW_CHECK_OFFSET(ParallelSZSDecompressor, mStatus, 0x124);

/// Block numbers start at 1.
void ParallelSZSDecompressor::decompressBlock(u32 blockNumber) {
#if BOTW_GUEST_LAYOUT
    constexpr u32 cSetEventSignalAddr = 0x030deb24u;
    constexpr u32 cFinishedEventOffset = 0xb0;
    constexpr u32 cBlockDoneEventOffset = 0xe4;
    u8* self = reinterpret_cast<u8*>(this);

    if (mStatus >= 0) {
        const u32 index = blockNumber - 1;
        const u32 blockSize = mBlockSize;
        u32 size = mFileSize - index * blockSize;
        if (blockSize < size)
            size = blockSize;
        const u32 buffer = mReadBuffers.raw() + (index & 1u) * blockSize;
        const s32 result =
            SZSDecompressor::streamDecomp(&mContext, botw::guest_to_host<const void>(buffer), size);
        if (result <= 0) {
            if (result < 0)
                mStatus = result;
            botw::abi::call<void>(cSetEventSignalAddr, self + cFinishedEventOffset);
        }
        botw::abi::call<void>(cSetEventSignalAddr, self + cBlockDoneEventOffset);
    }
#endif
}

struct SZSDecompressorExports {
    static constexpr auto readHeader = &SZSDecompressor::readHeader_;
    static constexpr auto decodeSZS = &SZSDecompressor::decodeSZS_;
};

BOTW_EXPORT(0x042146a8, &ParallelSZSDecompressor::decompressBlock);
BOTW_EXPORT(0x04215458, &SZSDecompressor::getDecompSize);
BOTW_EXPORT(0x04215480, SZSDecompressorExports::decodeSZS);
BOTW_EXPORT(0x042155d4, &SZSDecompressor::decomp);
BOTW_EXPORT(0x04215688, SZSDecompressorExports::readHeader);
BOTW_EXPORT(0x04215778, &SZSDecompressor::streamDecomp);
BOTW_EXPORT(0x04215a24, &SZSDecompressor::getDecompAlignment);
BOTW_EXPORT(0x04215a48, &SZSDecompressor::DecompContext::initialize);
BOTW_EXPORT(0x04215ab0, &SZSDecompressor::DecompContext::construct);

} // namespace sead
