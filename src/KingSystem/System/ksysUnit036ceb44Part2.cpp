#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

#include <array>
#include <cstdint>
#include <utility>

#if BOTW_GUEST_LAYOUT
namespace detail_ksys036ceb44_p2 {

constexpr u32 kRecordLodDrawAddr = 0x036c3d00u;
constexpr u32 kGetGlobalTerrainMgrAddr = 0x036faa04u;
constexpr u32 kCheckTerrainReadyAddr = 0x039ddfc4u;
constexpr u32 kInitDlRecorderAddr = 0x03a4d518u;
constexpr u32 kSetDlRecorderTargetAddr = 0x03a4d510u;
constexpr u32 kFlushBufferRangeAddr = 0x03a4d724u;
constexpr u32 kAdvanceChunkAddr = 0x03a4d73cu;
constexpr u32 kAlignChunkAddr = 0x03a4d754u;
constexpr u32 kSetDisplayListBufferAddr = 0x03a74610u;
constexpr u32 kBeginDisplayListAddr = 0x03a748a4u;
constexpr u32 kEndDisplayListAddr = 0x03a748fcu;
constexpr u32 kGetUniformLocationAddr = 0x03a786d8u;
constexpr u32 kInitFrustumStateAddr = 0x03b26d6cu;
constexpr u32 kApplyFrustumTransformAddr = 0x03b27000u;
constexpr u32 kMulMat34Addr = 0x03c6fe90u;
constexpr u32 kGX2SetGeometryUniformBlockAddr = 0x04004818u;
constexpr u32 kGX2SetPixelUniformBlockAddr = 0x04004848u;
constexpr u32 kGX2SetVertexUniformBlockAddr = 0x04004918u;
constexpr u32 kBzeroAddr = 0x04211384u;

constexpr u32 kCullerVtableNullAddr = 0x10305aa4u;
constexpr u32 kCullerVtableBaseAddr = 0x10305ad4u;
constexpr u32 kCullerVtableTerrainAAddr = 0x10305b0cu;
constexpr u32 kCullerVtableTerrainBAddr = 0x10305b44u;
constexpr u32 kCullerVtableStdAddr = 0x10305b7cu;
constexpr u32 kCullerVtableStdExtAddr = 0x10305bbcu;
constexpr u32 kCullerVtableType7Addr = 0x10305bfcu;
constexpr u32 kCullerVtableFullAddr = 0x10305c3cu;
constexpr u32 kCullerVtableClipAddr = 0x10305c7cu;

constexpr u32 kInitBoundMinValAddr = 0x10305d84u;
constexpr u32 kInitBoundMaxValAddr = 0x10305d88u;
constexpr u32 kFloatOneAddr = 0x10305d90u;
constexpr u32 kGlobalTerrainCtxPtrAddr = 0x1047bf14u;

struct ChunkHeaderRaw {
    botw::be<u32> baseAddr;
    botw::be<u32> offset;
    botw::be<u32> size;
};
BOTW_CHECK_SIZE(ChunkHeaderRaw, 0x0c);

inline u32 readGuestU32(u32 addr) {
    return static_cast<u32>(*botw::guest_to_host<botw::be<u32>>(addr));
}

inline f32 readGuestF32(u32 addr) {
    return static_cast<f32>(*botw::guest_to_host<botw::be<f32>>(addr));
}

inline u8* guestAddrToPtr(u32 addr) { return addr != 0u ? botw::guest_to_host<u8>(addr) : nullptr; }

inline u8* addOffset(u8* base, u32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + offset);
}

inline u8 readU8(const u8* ptr) { return *ptr; }

inline u32 readU32(const u8* ptr) {
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(ptr));
}

inline f32 readF32(const u8* ptr) {
    return static_cast<f32>(*reinterpret_cast<const botw::be<f32>*>(ptr));
}

inline u8* readPtr(const u8* ptr) {
    const u32 target = readU32(ptr);
    return target != 0u ? botw::guest_to_host<u8>(target) : nullptr;
}

inline void writeU8(u8* ptr, u8 val) { *ptr = val; }

inline void writeU32(u8* ptr, u32 val) { *reinterpret_cast<botw::be<u32>*>(ptr) = val; }

template <typename Ret, typename... Args> inline Ret callGuest(u32 addr, Args&&... args) {
    return botw::abi::call<Ret>(addr, std::forward<Args>(args)...);
}

inline void bindUniformBlockLoc(const u8* locBytes, u32 dataPtr, u32 dataSize) {
    if (static_cast<s32>(readU32(locBytes)) == -1) {
        return;
    }
    const s8 pixelSlot = static_cast<s8>(readU8(addOffset(const_cast<u8*>(locBytes), 1u)));
    if (pixelSlot != -1) {
        callGuest<void>(kGX2SetPixelUniformBlockAddr, static_cast<s32>(pixelSlot), dataPtr,
                        dataSize);
    }
    const s8 vertexSlot = static_cast<s8>(readU8(locBytes));
    if (vertexSlot != -1) {
        callGuest<void>(kGX2SetVertexUniformBlockAddr, static_cast<s32>(vertexSlot), dataPtr,
                        dataSize);
    }
    const s8 geomSlot = static_cast<s8>(readU8(addOffset(const_cast<u8*>(locBytes), 2u)));
    if (geomSlot != -1) {
        callGuest<void>(kGX2SetGeometryUniformBlockAddr, static_cast<s32>(geomSlot), dataPtr,
                        dataSize);
    }
}

inline u8* allocAlignedFromScratch(u8* scratchBuf, u32 allocSize) {
    const u32 baseAddr = botw::host_to_guest(scratchBuf);
    const u32 curOff = readU32(addOffset(scratchBuf, 0x400u));
    const u32 alignedAddr = (baseAddr + curOff + 0x3fu) & 0xffffffc0u;
    writeU32(addOffset(scratchBuf, 0x400u), alignedAddr + allocSize - baseAddr);
    return guestAddrToPtr(alignedAddr);
}

inline void initCullerBase(u8* obj, u32 boundMin, u32 boundMax) {
    writeU32(addOffset(obj, 0x00u), kCullerVtableBaseAddr);
    writeU32(addOffset(obj, 0x08u), boundMin);
    writeU32(addOffset(obj, 0x04u), boundMin);
    writeU32(addOffset(obj, 0x10u), boundMax);
    writeU32(addOffset(obj, 0x0cu), boundMin);
    writeU32(addOffset(obj, 0x18u), boundMax);
    writeU32(addOffset(obj, 0x14u), boundMax);
}

inline void initCullerStd(u8* obj, u32 boundMin, u32 boundMax) {
    initCullerBase(obj, boundMin, boundMax);
    writeU32(addOffset(obj, 0x00u), kCullerVtableStdAddr);
    callGuest<void>(kInitFrustumStateAddr, addOffset(obj, 0x38u));
    writeU32(addOffset(obj, 0x274u), boundMin);
    writeU32(addOffset(obj, 0x284u), boundMax);
    writeU32(addOffset(obj, 0x27cu), boundMax);
    writeU32(addOffset(obj, 0x280u), boundMax);
    writeU32(addOffset(obj, 0x270u), boundMin);
    writeU32(addOffset(obj, 0x278u), boundMin);
}

inline bool beginDlSection(u8* dlRec, u8* chunkHdr, u8* remSizePtr, u8* dlObj, u32& flagsWord) {
    callGuest<void>(kSetDlRecorderTargetAddr, dlRec, dlObj);
    if (dlObj != nullptr) {
        const u32 curAddr = readU32(chunkHdr) + readU32(addOffset(chunkHdr, 0x04u));
        const u32 alignedAddr = (curAddr + 0x1fu) & 0xffffffe0u;
        writeU32(remSizePtr, readU32(remSizePtr) - (alignedAddr - curAddr));
        callGuest<void>(kAlignChunkAddr, chunkHdr, alignedAddr);

        botw::GuestLocal<ChunkHeaderRaw> hdrCopy;
        hdrCopy->baseAddr = readU32(chunkHdr);
        hdrCopy->offset = readU32(addOffset(chunkHdr, 0x04u));
        hdrCopy->size = readU32(addOffset(chunkHdr, 0x08u));
        callGuest<void>(kSetDisplayListBufferAddr, dlObj, hdrCopy.ptr(), 0x20000u);
        const u32 begun = callGuest<u32>(kBeginDisplayListAddr, dlObj);
        flagsWord = (begun << 31) | (flagsWord & 0x7fffffffu);
        if ((flagsWord >> 30) == 3u) {
            callGuest<void>(kFlushBufferRangeAddr, chunkHdr, 0x20000u);
        }
    }
    return static_cast<s32>(flagsWord) < 0;
}

inline void endDlSection(u8* dlRec, u8* chunkHdr, u8* remSizePtr, u8* dlObj, u32& flagsWord) {
    if ((flagsWord >> 31) == 0u) {
        return;
    }
    const u32 written = callGuest<u32>(kEndDisplayListAddr, dlObj);
    writeU32(remSizePtr, readU32(remSizePtr) - written);
    callGuest<void>(kAdvanceChunkAddr, chunkHdr, written);
    const u32 nextAddr = readU32(chunkHdr) + readU32(addOffset(chunkHdr, 0x04u)) + written;
    callGuest<void>(kAlignChunkAddr, chunkHdr, nextAddr);
    const u32 vtable = readU32(dlRec);
    callGuest<void>(readGuestU32(vtable + 0x1cu), dlRec, 2u);
    flagsWord &= 0x7fffffffu;
}

} // namespace detail_ksys036ceb44_p2
#endif

namespace ksys {

void recordLodDisplayLists036c4118(u8* self, u8* chunkHdr, u8* remSizePtr, u8* dlPair,
                                   u8* configPtr, u8* shaderArr, s32 lodIdx) {
#if !BOTW_GUEST_LAYOUT
    (void)self;
    (void)chunkHdr;
    (void)remSizePtr;
    (void)dlPair;
    (void)configPtr;
    (void)shaderArr;
    (void)lodIdx;
#else
    using namespace detail_ksys036ceb44_p2;

    u8* terrainCtx = readPtr(guestAddrToPtr(kGlobalTerrainCtxPtrAddr));
    u8* shaderProg = readPtr(addOffset(readPtr(addOffset(terrainCtx, 0x2c0u)), 0x4a4cu));
    u8* progObj = addOffset(shaderProg, 0x08u);
    const u32 progVtable = readU32(addOffset(shaderProg, 0x0cu));
    const u32 getUniformFn = readGuestU32(progVtable + 0x2cu);

    botw::GuestLocal<std::array<u8, 4>> loc1;
    botw::GuestLocal<std::array<u8, 4>> loc2;
    botw::GuestLocal<std::array<u8, 4>> loc3;
    botw::GuestLocal<std::array<u8, 4>> loc4;

    callGuest<void>(kGetUniformLocationAddr, loc1.ptr(), callGuest<u32>(getUniformFn, progObj, 1u));
    callGuest<void>(kGetUniformLocationAddr, loc2.ptr(), callGuest<u32>(getUniformFn, progObj, 2u));
    callGuest<void>(kGetUniformLocationAddr, loc3.ptr(), callGuest<u32>(getUniformFn, progObj, 3u));
    callGuest<void>(kGetUniformLocationAddr, loc4.ptr(), callGuest<u32>(getUniformFn, progObj, 4u));

    u32 flagsWord = 0x40000000u;
    botw::GuestLocal<std::array<u8, 20>> dlRecStorage;
    u8* dlRec = callGuest<u8*>(kInitDlRecorderAddr, dlRecStorage.ptr());

    if (beginDlSection(dlRec, chunkHdr, remSizePtr, dlPair, flagsWord)) {
        u8* blkA = addOffset(self, 0x9fcu + static_cast<u32>(lodIdx) * 0x2cu);
        bindUniformBlockLoc(loc1.ptr()->data(), readU32(addOffset(blkA, 0x08u)),
                            readU32(addOffset(blkA, 0x04u)));
        const s32 prevLod = lodIdx != 0 ? lodIdx - 1 : 0;
        u8* blkB = addOffset(self, 0x9fcu + static_cast<u32>(prevLod) * 0x2cu);
        bindUniformBlockLoc(loc2.ptr()->data(), readU32(addOffset(blkB, 0x08u)),
                            readU32(addOffset(blkB, 0x04u)));
    }
    endDlSection(dlRec, chunkHdr, remSizePtr, dlPair, flagsWord);

    u8* dlSecond = addOffset(dlPair, 0x20u);
    dlRec = callGuest<u8*>(kInitDlRecorderAddr, dlRecStorage.ptr());
    if (beginDlSection(dlRec, chunkHdr, remSizePtr, dlSecond, flagsWord)) {
        callGuest<void>(kRecordLodDrawAddr, self, dlRec, configPtr, shaderArr, loc3.ptr(),
                        loc4.ptr(), lodIdx, 0u, 0u);
    }
    endDlSection(dlRec, chunkHdr, remSizePtr, dlSecond, flagsWord);
#endif
}

u8* createTerrainCuller036c7044(u8* self, u8* scratchBuf, const u8* viewWrap, s32 passIdx) {
#if !BOTW_GUEST_LAYOUT
    (void)self;
    (void)scratchBuf;
    (void)viewWrap;
    (void)passIdx;
    return nullptr;
#else
    using namespace detail_ksys036ceb44_p2;

    const u32 boundMin = readGuestU32(kInitBoundMinValAddr);
    const u32 boundMax = readGuestU32(kInitBoundMaxValAddr);
    u8* viewObj = readPtr(viewWrap);
    const u32 viewIdx = static_cast<u32>(readU8(addOffset(viewObj, 0x29u)));
    const u8* srcFrustum = addOffset(readPtr(addOffset(readPtr(addOffset(viewObj, 0x10u)), 0x0cu)),
                                     viewIdx * 0x31cu + 0x60u);

    botw::GuestLocal<std::array<botw::be<u32>, 142>> frustumCopy;
    for (u32 i = 0u; i < 142u; ++i) {
        (*frustumCopy)[i] = readU32(addOffset(const_cast<u8*>(srcFrustum), i * 4u));
    }

    const u32 ctxFlags = readU32(addOffset(
        readPtr(addOffset(readPtr(guestAddrToPtr(kGlobalTerrainCtxPtrAddr)), 0x940u)), 0x0cu));
    const u8 flagBit26 = static_cast<u8>((ctxFlags >> 26) & 1u);

    if (((ctxFlags >> 13) & 1u) != 0u) {
        u8* culler = allocAlignedFromScratch(scratchBuf, 4u);
        if (culler != nullptr) {
            writeU32(culler, kCullerVtableNullAddr);
        }
        return culler;
    }

    const f32 viewParam = readF32(addOffset(
        readPtr(addOffset(readPtr(addOffset(viewObj, 0x10u)), 0x0cu)), viewIdx * 0x31cu + 0xfcu));
    if (passIdx == 0xff && viewParam == readGuestF32(kFloatOneAddr)) {
        u8* culler = allocAlignedFromScratch(scratchBuf, 0x288u);
        if (culler != nullptr) {
            callGuest<void>(kBzeroAddr, culler, 0x288u);
            initCullerStd(culler, boundMin, boundMax);
            writeU32(culler, kCullerVtableFullAddr);
        }
        callGuest<void>(readGuestU32(readU32(culler) + 0x3cu), culler, frustumCopy.ptr());
        writeU8(addOffset(culler, 0x34u), flagBit26);
        return culler;
    }

    if (readU8(addOffset(viewObj, 0x19u)) == 7u) {
        u8* culler = allocAlignedFromScratch(scratchBuf, 0x270u);
        if (culler != nullptr) {
            callGuest<void>(kBzeroAddr, culler, 0x270u);
            initCullerBase(culler, boundMin, boundMax);
            writeU32(culler, kCullerVtableType7Addr);
            callGuest<void>(kInitFrustumStateAddr, addOffset(culler, 0x38u));
        }
        u8* xformPtr = readPtr(addOffset(self, 0x5404u));
        if (xformPtr != nullptr) {
            botw::GuestLocal<std::array<u8, 44>> tmpMat;
            callGuest<void>(kMulMat34Addr, frustumCopy.ptr(), xformPtr, tmpMat.ptr());
            callGuest<void>(kApplyFrustumTransformAddr, frustumCopy.ptr(), tmpMat.ptr());
        }
        callGuest<void>(readGuestU32(readU32(culler) + 0x3cu), culler, frustumCopy.ptr());
        writeU8(addOffset(culler, 0x34u), flagBit26);
        return culler;
    }

    u8* clipObj = readPtr(addOffset(self, 0x53fcu));
    if (clipObj != nullptr) {
        u8* culler = allocAlignedFromScratch(scratchBuf, 0x298u);
        if (culler != nullptr) {
            callGuest<void>(kBzeroAddr, culler, 0x298u);
            initCullerStd(culler, boundMin, boundMax);
            writeU32(culler, kCullerVtableClipAddr);
            writeU32(addOffset(culler, 0x28cu), boundMin);
            writeU32(addOffset(culler, 0x290u), boundMax);
            writeU32(addOffset(culler, 0x288u), boundMin);
            writeU32(addOffset(culler, 0x294u), boundMax);
        }
        callGuest<void>(readGuestU32(readU32(culler) + 0x3cu), culler, frustumCopy.ptr());
        writeU8(addOffset(culler, 0x34u), flagBit26);
        u8* clip2 = readPtr(addOffset(self, 0x53fcu));
        writeU32(addOffset(culler, 0x288u), readU32(addOffset(clip2, 0x17cu)));
        writeU32(addOffset(culler, 0x28cu), readU32(addOffset(clip2, 0x180u)));
        writeU32(addOffset(culler, 0x290u), readU32(addOffset(clip2, 0x184u)));
        writeU32(addOffset(culler, 0x294u), readU32(addOffset(clip2, 0x188u)));
        return culler;
    }

    const bool hasBit27 =
        flagBit26 != 0u &&
        ((readU32(addOffset(
              readPtr(addOffset(readPtr(guestAddrToPtr(kGlobalTerrainCtxPtrAddr)), 0x940u)),
              0x0cu)) >>
          27) &
         1u) != 0u;

    if (passIdx == 0xff || ((readU32(viewObj) >> 7) & 1u) != 0u) {
        if (hasBit27) {
            u8* culler = allocAlignedFromScratch(scratchBuf, 0x28cu);
            if (culler != nullptr) {
                callGuest<void>(kBzeroAddr, culler, 0x28cu);
                initCullerStd(culler, boundMin, boundMax);
                writeU32(culler, kCullerVtableStdExtAddr);
            }
            callGuest<void>(readGuestU32(readU32(culler) + 0x3cu), culler, frustumCopy.ptr());
            writeU8(addOffset(culler, 0x34u), flagBit26);
            return culler;
        }
        u8* culler = allocAlignedFromScratch(scratchBuf, 0x288u);
        if (culler != nullptr) {
            callGuest<void>(kBzeroAddr, culler, 0x288u);
            initCullerStd(culler, boundMin, boundMax);
        }
        callGuest<void>(readGuestU32(readU32(culler) + 0x3cu), culler, frustumCopy.ptr());
        writeU8(addOffset(culler, 0x34u), flagBit26);
        return culler;
    }

    u8* terrainMgr = callGuest<u8*>(kGetGlobalTerrainMgrAddr);
    const u32 slotIdx = static_cast<u32>(readU8(addOffset(readPtr(viewWrap), 0x18u)));
    const u32 mgrAddr = terrainMgr != nullptr ? botw::host_to_guest(terrainMgr) : 0u;
    if (mgrAddr + 0x1240u == 0u ||
        callGuest<u32>(kCheckTerrainReadyAddr, guestAddrToPtr(mgrAddr + 0x1240u)) == 0u ||
        (readU32(addOffset(terrainMgr, 0x1688u)) & (1u << (slotIdx & 0x3fu))) == 0u) {
        return nullptr;
    }

    u8* culler = nullptr;
    if (hasBit27) {
        culler = allocAlignedFromScratch(scratchBuf, 0x44u);
        if (culler != nullptr) {
            callGuest<void>(kBzeroAddr, culler, 0x44u);
            initCullerBase(culler, boundMin, boundMax);
            writeU32(culler, kCullerVtableTerrainBAddr);
        }
    } else {
        culler = allocAlignedFromScratch(scratchBuf, 0x40u);
        if (culler != nullptr) {
            callGuest<void>(kBzeroAddr, culler, 0x40u);
            initCullerBase(culler, boundMin, boundMax);
            writeU32(culler, kCullerVtableTerrainAAddr);
        }
    }
    writeU8(addOffset(culler, 0x34u), flagBit26);
    const u32 maxSlots = readU32(addOffset(terrainMgr, 0x15f4u));
    u32 slotPtr = readU32(addOffset(terrainMgr, 0x15f8u));
    if (slotIdx < maxSlots) {
        slotPtr += slotIdx * 0x122cu;
    }
    writeU32(addOffset(culler, 0x38u), slotPtr);
    writeU32(addOffset(culler, 0x3cu), static_cast<u32>(passIdx));
    return culler;
#endif
}

} // namespace ksys

BOTW_EXPORT(0x036c4118, &ksys::recordLodDisplayLists036c4118);
BOTW_EXPORT(0x036c7044, &ksys::createTerrainCuller036c7044);
