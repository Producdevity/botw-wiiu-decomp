#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

#include <utility>

namespace ksys {

#if BOTW_GUEST_LAYOUT
namespace detail_0322e354 {

constexpr u32 kAddrHeapMgrPtr = 0x1046c8b0u;

constexpr u32 kFnGetCurrentHeap = 0x030aa1acu;
constexpr u32 kFnGetResetType = 0x0324d27cu;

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

inline void writeU8(u8* base, u32 off, u8 val) { *guestOffset(base, off) = val; }

inline void writeU32(u8* base, u32 off, u32 val) {
    *reinterpret_cast<botw::be<u32>*>(guestOffset(base, off)) = val;
}

inline void writePtr(u8* base, u32 off, u8* val) {
    *reinterpret_cast<botw::gptr<u8>*>(guestOffset(base, off)) = val;
}

template <typename... Args> inline s32 callS32(u32 target, Args&&... args) {
    return botw::abi::call<s32>(target, std::forward<Args>(args)...);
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

inline u8* getFlagElemForReset(const u8* self, u32 arrOff, u32 idx, bool isArray) {
    u8* const outer = getPtrArrayElem(guestConstOffset(self, arrOff), idx);
    if (!isArray) {
        return outer;
    }
    if (readU32(outer, 0x00u) != 0u) {
        return readPtr(readPtr(outer, 0x08u), 0x00u);
    }
    return nullptr;
}

inline s32 queryFlagResetType(u8* elem) {
    u8* const props = vcallAt<u8*>(elem, 0x00u, 0x34u);
    return callS32(kFnGetResetType, props);
}

} // namespace detail_0322e354
#endif

void buildResetFlagList_0320b704(u8* self, u8* heap) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_0322e354;

    u32 total = 0u;
    for (u32 typeId = 0u; typeId < 18u; ++typeId) {
        const bool isArray = typeId >= 9u;
        const u32 arrOff = 0x04u + typeId * 0x0cu;
        for (u32 idx = 0u; static_cast<s32>(idx) < readS32(self, arrOff); ++idx) {
            u8* const elem = getFlagElemForReset(self, arrOff, idx, isArray);
            if (queryFlagResetType(elem) > 0) {
                ++total;
            }
        }
    }

    if (total == 0u) {
        return;
    }

    if (static_cast<s32>(total) > 0) {
        if (heap == nullptr) {
            heap = callPtr(kFnGetCurrentHeap, readGuestPtr(kAddrHeapMgrPtr));
        }
        u8* const buf = vcallAt<u8*>(heap, 0x0cu, 0x34u, total << 3u, 4u);
        if (buf != nullptr) {
            writePtr(self, 0x1acu, buf);
            writeU32(self, 0x1a8u, total);
        }
    }

    u32 outIdx = 0u;
    for (u32 typeId = 0u; typeId < 18u; ++typeId) {
        const bool isArray = typeId >= 9u;
        const u32 arrOff = 0x04u + typeId * 0x0cu;
        for (u32 idx = 0u; static_cast<s32>(idx) < readS32(self, arrOff); ++idx) {
            u8* const elem = getFlagElemForReset(self, arrOff, idx, isArray);
            if (queryFlagResetType(elem) > 0) {
                u8* const basePtr = readPtr(self, 0x1acu);
                const u32 entryOff = (outIdx < readU32(self, 0x1a8u)) ? (outIdx << 3u) : 0u;
                writeU8(basePtr, entryOff + 0x00u, static_cast<u8>(typeId));

                u8* const basePtr2 = readPtr(self, 0x1acu);
                const u32 entryOff2 = (outIdx < readU32(self, 0x1a8u)) ? (outIdx << 3u) : 0u;
                const u32 storedIdx =
                    (typeId == 0x0eu) ? static_cast<u32>(static_cast<s32>(static_cast<s16>(idx)))
                                      : idx;
                writeU32(basePtr2, entryOff2 + 0x04u, storedIdx);

                u8* const basePtr3 = readPtr(self, 0x1acu);
                const u32 entryOff3 = (outIdx < readU32(self, 0x1a8u)) ? (outIdx << 3u) : 0u;
                u8* const elem2 = getFlagElemForReset(self, arrOff, idx, isArray);
                const u8 resetType = static_cast<u8>(queryFlagResetType(elem2));
                writeU8(basePtr3, entryOff3 + 0x01u, resetType);

                ++outIdx;
                if (outIdx == total) {
                    return;
                }
            }
        }
    }
#else
    (void)self;
    (void)heap;
#endif
}

} // namespace ksys

BOTW_EXPORT(0x0320b704, &ksys::buildResetFlagList_0320b704);
