#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

#include <array>
#include <utility>

namespace ksys {

#if BOTW_GUEST_LAYOUT
namespace detail_0322e354_part2 {

constexpr u32 kAddrHeapMgrPtr = 0x1046c8b0u;

constexpr u32 kFnPtrArrayAllocBuffer = 0x0308eaccu;
constexpr u32 kFnAllocWithHeap = 0x0308e5a0u;
constexpr u32 kFnGetCurrentHeap = 0x030aa1acu;
constexpr u32 kFnBuildResetFlagList = 0x0320b704u;
constexpr u32 kFnBuildFlagHashMap = 0x0320d0acu;

constexpr std::array<u32, 9> kCopyFlagArrayFns = {
    0x03232a10u, 0x03232d14u, 0x03233018u, 0x03233338u, 0x03233780u,
    0x03233bc8u, 0x03234010u, 0x0323435cu, 0x032346d0u,
};

inline u8* guestOffset(u8* base, u32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + offset);
}

inline const u8* guestConstOffset(const u8* base, u32 offset) {
    return botw::guest_to_host<const u8>(botw::host_to_guest(base) + offset);
}

inline u32 readGuestU32(u32 addr) {
    return static_cast<u32>(*botw::guest_to_host<const botw::be<u32>>(addr));
}

inline u8* readGuestPtr(u32 addr) { return *botw::guest_to_host<const botw::gptr<u8>>(addr); }

inline u32 readU32(const u8* base, u32 off) {
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(guestConstOffset(base, off)));
}

inline s32 readS32(const u8* base, u32 off) {
    return static_cast<s32>(*reinterpret_cast<const botw::be<s32>*>(guestConstOffset(base, off)));
}

inline u8* readPtr(const u8* base, u32 off) {
    return *reinterpret_cast<const botw::gptr<u8>*>(guestConstOffset(base, off));
}

inline void writeU32(u8* base, u32 off, u32 val) {
    *reinterpret_cast<botw::be<u32>*>(guestOffset(base, off)) = val;
}

inline void writeS32(u8* base, u32 off, s32 val) {
    *reinterpret_cast<botw::be<s32>*>(guestOffset(base, off)) = val;
}

inline void writePtr(u8* base, u32 off, u8* val) {
    *reinterpret_cast<botw::gptr<u8>*>(guestOffset(base, off)) = val;
}

template <typename... Args> inline void callVoid(u32 target, Args&&... args) {
    botw::abi::call<void>(target, std::forward<Args>(args)...);
}

template <typename... Args> inline u8* callPtr(u32 target, Args&&... args) {
    return botw::abi::call<u8*>(target, std::forward<Args>(args)...);
}

template <typename R, typename... Args>
inline R vcallAt(const u8* obj, u32 vptrOff, u32 slotOff, Args&&... args) {
    const u32 vtbl = readU32(obj, vptrOff);
    const u32 fnAddr = readGuestU32(vtbl + slotOff);
    return botw::abi::call<R>(fnAddr, const_cast<u8*>(obj), std::forward<Args>(args)...);
}

inline u8* getPtrArrayElem(const u8* arrObj, u32 idx) {
    if (idx < readU32(arrObj, 0x00u)) {
        return readPtr(readPtr(arrObj, 0x08u), idx << 2u);
    }
    return nullptr;
}

} // namespace detail_0322e354_part2
#endif

void copyFlags_0320d280(u8* self, const u8* src, u8* heap, s32 buildLists) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_0322e354_part2;

    writeU32(self, 0x00u, readU32(src, 0x00u));

    s32 totalCount = 0;
    for (u32 typeIdx = 0u; typeIdx < 9u; ++typeIdx) {
        const u32 off = 0x04u + typeIdx * 0x0cu;
        const s32 count = readS32(src, off);
        if (count > 0) {
            callVoid(kFnPtrArrayAllocBuffer, guestOffset(self, off), count, heap, 4);
            callVoid(kCopyFlagArrayFns[typeIdx], guestOffset(self, off), guestConstOffset(src, off),
                     count, heap, 0);
            totalCount += count;
        }
    }

    for (u32 typeIdx = 0u; typeIdx < 9u; ++typeIdx) {
        const u32 off = 0x70u + typeIdx * 0x0cu;
        const s32 outerCount = readS32(src, off);
        if (outerCount > 0) {
            callVoid(kFnPtrArrayAllocBuffer, guestOffset(self, off), outerCount, heap, 4);
            for (u32 idx = 0u; idx < static_cast<u32>(outerCount); ++idx) {
                u8* const srcInner = getPtrArrayElem(guestConstOffset(src, off), idx);
                const s32 innerCount = readS32(srcInner, 0x00u);
                if (innerCount > 0) {
                    u8* const innerObj = callPtr(kFnAllocWithHeap, 0x0cu, heap, 4);
                    if (innerObj != nullptr) {
                        writeU32(innerObj, 0x04u, 0u);
                        writeU32(innerObj, 0x00u, 0u);
                        writeU32(innerObj, 0x08u, 0u);
                    }
                    s32 curSize = readS32(self, off);
                    const s32 curCap = readS32(self, off + 0x04u);
                    if (curSize < curCap) {
                        writePtr(readPtr(self, off + 0x08u), static_cast<u32>(curSize) << 2u,
                                 innerObj);
                        curSize = readS32(self, off) + 1;
                        writeS32(self, off, curSize);
                    }

                    u8* const dstInner = (idx < static_cast<u32>(curSize))
                                             ? readPtr(readPtr(self, off + 0x08u), idx << 2u)
                                             : nullptr;
                    callVoid(kFnPtrArrayAllocBuffer, dstInner, innerCount, heap, 4);

                    u8* const dstInnerCopy = getPtrArrayElem(guestConstOffset(self, off), idx);
                    u8* const srcInnerCopy = getPtrArrayElem(guestConstOffset(src, off), idx);
                    callVoid(kCopyFlagArrayFns[typeIdx], dstInnerCopy, srcInnerCopy, innerCount,
                             heap, 0);
                    totalCount += outerCount;
                }
            }
        }
    }

    if (buildLists != 0) {
        if (totalCount > 0) {
            for (u32 listIdx = 0u; listIdx < 3u; ++listIdx) {
                u8* const entry = guestOffset(self, 0xdcu + (listIdx << 3u));
                u8* allocHeap = heap;
                if (allocHeap == nullptr) {
                    allocHeap = callPtr(kFnGetCurrentHeap, readGuestPtr(kAddrHeapMgrPtr));
                }
                u8* const buf =
                    vcallAt<u8*>(allocHeap, 0x0cu, 0x34u, static_cast<u32>(totalCount) << 3u, 4u);
                if (buf != nullptr) {
                    writePtr(entry, 0x04u, buf);
                    writeS32(entry, 0x00u, totalCount);
                }
            }
        }
        callVoid(kFnBuildResetFlagList, self, heap);
        callVoid(kFnBuildFlagHashMap, self, heap);
    }

    writePtr(self, 0x1bcu, heap);
#else
    (void)self;
    (void)src;
    (void)heap;
    (void)buildLists;
#endif
}

} // namespace ksys

BOTW_EXPORT(0x0320d280, &ksys::copyFlags_0320d280);
