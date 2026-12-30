#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstdint>

namespace ksys {

#if BOTW_GUEST_LAYOUT
namespace detail_ksysUnit0384a458 {

inline u8* offsetPtr(u8* base, s32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + static_cast<u32>(offset));
}

inline const u8* offsetPtr(const u8* base, s32 offset) {
    return botw::guest_to_host<const u8>(botw::host_to_guest(base) + static_cast<u32>(offset));
}

inline u8 readU8(const u8* ptr) { return *ptr; }

inline void writeU8(u8* ptr, u8 value) { *ptr = value; }

inline u16 readU16(const u8* ptr) {
    return static_cast<u16>(*reinterpret_cast<const botw::be<u16>*>(ptr));
}

inline void writeU16(u8* ptr, u16 value) { *reinterpret_cast<botw::be<u16>*>(ptr) = value; }

inline u32 readU32(const u8* ptr) {
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(ptr));
}

inline void writeU32(u8* ptr, u32 value) { *reinterpret_cast<botw::be<u32>*>(ptr) = value; }

inline f32 readF32(const u8* ptr) { return std::bit_cast<f32>(readU32(ptr)); }

inline void writeF32(u8* ptr, f32 value) { writeU32(ptr, std::bit_cast<u32>(value)); }

inline u8 readGlobalU8(u32 addr) { return readU8(botw::guest_to_host<const u8>(addr)); }

inline u32 readGlobalU32(u32 addr) { return readU32(botw::guest_to_host<const u8>(addr)); }

inline f32 readGlobalF32(u32 addr) { return readF32(botw::guest_to_host<const u8>(addr)); }

inline u8* readGuestPtr(const u8* ptr) { return botw::guest_to_host<u8>(readU32(ptr)); }

inline u8* readGlobalPtr(u32 addr) { return botw::guest_to_host<u8>(readGlobalU32(addr)); }

inline void copyVec3Bits(u8* dst, const u8* src) {
    writeU32(dst, readU32(src));
    writeU32(offsetPtr(dst, 4), readU32(offsetPtr(src, 4)));
    writeU32(offsetPtr(dst, 8), readU32(offsetPtr(src, 8)));
}

inline void copyGlobalVec3Bits(u8* dst, u32 globalAddr) {
    copyVec3Bits(dst, botw::guest_to_host<const u8>(globalAddr));
}

inline s32 ppcFctiwz(f32 x) {
    if (std::isnan(x) || x <= -2147483648.0f)
        return static_cast<s32>(0x80000000u);
    if (x >= 2147483648.0f)
        return 0x7fffffff;
    return static_cast<s32>(x);
}

inline s32 ppcFloorToS32(f32 x, f32 zeroConst) {
    s32 iv = ppcFctiwz(x);
    if (static_cast<f32>(iv) != x && x < zeroConst)
        iv = static_cast<s32>(static_cast<u32>(iv) - 1u);
    return iv;
}

inline f32 invSqrtGrass(f32 x) {
    if (std::isinf(x))
        return std::bit_cast<f32>(0x7fc00000u);
    const f64 est = 1.0 / std::sqrt(static_cast<f64>(x));
    const f32 halfEst = static_cast<f32>(est) * readGlobalF32(0x10326110u);
    const f32 estSq = static_cast<f32>(est) * static_cast<f32>(est);
    const f32 refined = std::fmaf(-estSq, x, readGlobalF32(0x10326114u));
    return refined * halfEst;
}

inline void initZeroPair(u8* ptr) {
    if (ptr == nullptr)
        ptr = botw::abi::call<u8*>(0x0308e578u, 8u);
    if (ptr != nullptr) {
        writeU32(offsetPtr(ptr, 4), 0u);
        writeU32(ptr, 0u);
    }
}

inline void initZeroWord(u8* ptr) {
    if (ptr == nullptr)
        ptr = botw::abi::call<u8*>(0x0308e578u, 4u);
    if (ptr != nullptr)
        writeU32(ptr, 0u);
}

inline void recycleCellMeshes(u8* layer, u8* cell) {
    for (u32 slot = 0; slot < 3u; ++slot) {
        u8* meshField = offsetPtr(cell, static_cast<s32>(28u + slot * 4u));
        const u32 meshPtr = readU32(meshField);
        if (meshPtr != 0u) {
            const u32 bank = readU32(offsetPtr(layer, 3260));
            u8* bankBase = offsetPtr(layer, static_cast<s32>(bank * 980u));
            const u32 writeIdx = readU32(offsetPtr(bankBase, 4572));
            writeU32(offsetPtr(bankBase, 4572), writeIdx + 1u);
            const u32 ringSlot = writeIdx % 243u;
            writeU32(offsetPtr(bankBase, static_cast<s32>(3596u + ringSlot * 4u)), meshPtr);
            writeU32(meshField, 0u);
        }
    }
}

inline void resetGridCell(u8* layer, u8* cell) {
    writeU32(offsetPtr(cell, 4), 0u);
    writeU32(offsetPtr(cell, 16), 0xffffffffu);
    writeU32(offsetPtr(cell, 20), 0xffffffffu);
    writeU32(cell, 0u);
    writeU32(offsetPtr(cell, 8), readGlobalU32(0x10549c38u));
    writeU32(offsetPtr(cell, 12), readGlobalU32(0x10549c3cu));

    const u32 nodeList = readU32(offsetPtr(cell, 24));
    if (nodeList != 0u) {
        const u32 writeIdx = readU32(offsetPtr(layer, 3592));
        writeU32(offsetPtr(layer, 3592), writeIdx + 1u);
        const u32 ringSlot = writeIdx % 81u;
        writeU32(offsetPtr(layer, static_cast<s32>(3264u + ringSlot * 4u)), nodeList);
        writeU32(offsetPtr(cell, 24), 0u);
    }

    recycleCellMeshes(layer, cell);
}

inline u8* validateGridCellOwner(u8* cell, s32 gx, s32 gz) {
    const u32 cellBlock = readU32(offsetPtr(cell, 4));
    if (cellBlock == 0u)
        return nullptr;
    if (readU32(offsetPtr(cell, 8)) != static_cast<u32>(gx))
        return nullptr;
    if (readU32(offsetPtr(cell, 12)) != static_cast<u32>(gz))
        return nullptr;

    u8* owner = readGuestPtr(cell);
    if (owner == nullptr)
        return nullptr;
    if (readU32(offsetPtr(owner, 72)) != 0u)
        return nullptr;
    if (readU32(offsetPtr(owner, 52)) != 1u)
        return nullptr;

    const u32 blockCount = readU32(owner);
    if (blockCount == 0u)
        return nullptr;

    const u32 slotIdx = readU32(offsetPtr(cell, 16));
    u8* blockTable = readGuestPtr(offsetPtr(owner, 4));
    u8* slotPtr =
        (slotIdx < blockCount) ? offsetPtr(blockTable, static_cast<s32>(slotIdx * 4u)) : blockTable;
    if (readU32(offsetPtr(cell, 4)) != readU32(slotPtr))
        return nullptr;

    return owner;
}

} // namespace detail_ksysUnit0384a458
#endif

u8* createGrassGridStorage(u8* self, u8* heap, u32 optArg, u32 allocArg, s32 layerCount) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_ksysUnit0384a458;
    (void)self;

    u8* storage = botw::abi::call<u8*>(0x0308e5a0u, 56u, heap, 4u);
    if (storage != nullptr)
        initZeroPair(offsetPtr(storage, 48));

    for (u32 idx = 0; idx < 4u; ++idx) {
        u8* slot = botw::abi::call<u8*>(0x0308e5a0u, 96u, heap, 4u);
        if (slot != nullptr) {
            initZeroPair(slot);
            initZeroPair(offsetPtr(slot, 8));
            initZeroPair(offsetPtr(slot, 16));
            initZeroPair(offsetPtr(slot, 24));
            initZeroPair(offsetPtr(slot, 32));
            initZeroPair(offsetPtr(slot, 40));
            initZeroWord(offsetPtr(slot, 52));
            if (offsetPtr(slot, 56) == nullptr)
                botw::abi::call<u8*>(0x0308e578u, 8u);
            if (offsetPtr(slot, 64) == nullptr)
                botw::abi::call<u8*>(0x0308e578u, 8u);
            initZeroWord(offsetPtr(slot, 72));
            initZeroWord(offsetPtr(slot, 92));
        }

        writeU32(offsetPtr(storage, static_cast<s32>(idx * 4u)), botw::host_to_guest(slot));
        u8* helperObj = botw::abi::call<u8*>(0x0308e5a0u, 48u, heap, 4u);
        if (helperObj != nullptr)
            helperObj = botw::abi::call<u8*>(0x037e5ec0u, helperObj);
        writeU32(offsetPtr(storage, static_cast<s32>(32u + idx * 4u)),
                 botw::host_to_guest(helperObj));
        writeU32(offsetPtr(storage, static_cast<s32>(16u + idx * 4u)),
                 readU32(offsetPtr(storage, static_cast<s32>(idx * 4u))));
    }

    if (layerCount > 0) {
        u8* allocHeap = heap;
        if (allocHeap == nullptr)
            allocHeap = botw::abi::call<u8*>(0x030aa1acu, readGlobalU32(0x1046c8b0u));
        const u32 allocFn = readU32(offsetPtr(readGuestPtr(offsetPtr(allocHeap, 12)), 52));
        u8* layers =
            botw::abi::call<u8*>(allocFn, allocHeap, static_cast<u32>(layerCount * 5556), 4u);
        if (layers != nullptr) {
            for (s32 layerIdx = 0; layerIdx < layerCount; ++layerIdx) {
                u8* layer = offsetPtr(layers, layerIdx * 5556);
                if (layer == nullptr)
                    continue;
                botw::abi::call<void>(0x04211384u, layer, 3240u);
                botw::abi::call<void>(0x0420cbd8u, layer, 9u, 360u, 0x0384b154u);
                writeU32(offsetPtr(layer, 3240), readGlobalU32(0x10549c38u));
                writeU32(offsetPtr(layer, 3244), readGlobalU32(0x10549c3cu));
                copyGlobalVec3Bits(offsetPtr(layer, 3248), 0x10549dd0u);
                writeU32(offsetPtr(layer, 3260), 0u);
                botw::abi::call<void>(0x04211384u, offsetPtr(layer, 3264), 332u);
                botw::abi::call<void>(0x04211384u, offsetPtr(layer, 3596), 1960u);
                writeU32(offsetPtr(layer, 3588), 0u);
                writeU32(offsetPtr(layer, 3592), 0u);
                for (u32 bank = 0; bank < 2u; ++bank) {
                    u8* bankBase = offsetPtr(layer, static_cast<s32>(3596u + bank * 980u));
                    writeU32(offsetPtr(bankBase, 972), 0u);
                    writeU32(offsetPtr(bankBase, 976), 0u);
                }
            }
            writeU32(offsetPtr(storage, 52), botw::host_to_guest(layers));
            writeU32(offsetPtr(storage, 48), static_cast<u32>(layerCount));
        }
    }

    for (s32 layerIdx = 0; layerIdx < static_cast<s32>(readU32(offsetPtr(storage, 48)));
         ++layerIdx) {
        u8* baseLayers = readGuestPtr(offsetPtr(storage, 52));
        u8* layer = (static_cast<u32>(layerIdx) < readU32(offsetPtr(storage, 48)))
                        ? offsetPtr(baseLayers, layerIdx * 5556)
                        : baseLayers;
        for (u32 row = 0; row < 9u; ++row) {
            const u32 defaultCoordX = readGlobalU32(0x10549c38u);
            const u32 defaultCoordZ = readGlobalU32(0x10549c3cu);
            for (u32 col = 0; col < 9u; ++col) {
                u8* cell = offsetPtr(layer, static_cast<s32>(row * 360u + col * 40u));
                writeU32(offsetPtr(cell, 24), 0u);
                writeU32(offsetPtr(cell, 28), 0u);
                writeU32(offsetPtr(cell, 32), 0u);
                writeU32(offsetPtr(cell, 36), 0u);
                writeU32(cell, 0u);
                writeU32(offsetPtr(cell, 4), 0u);
                writeU32(offsetPtr(cell, 8), defaultCoordX);
                writeU32(offsetPtr(cell, 12), defaultCoordZ);
                writeU32(offsetPtr(cell, 16), 0xffffffffu);
                writeU32(offsetPtr(cell, 20), 0xffffffffu);
            }
        }
    }

    for (u32 idx = 0; idx < 4u; ++idx) {
        u8* slot = readGuestPtr(offsetPtr(storage, static_cast<s32>(16u + idx * 4u)));
        writeU32(offsetPtr(slot, 52), 0u);
        writeU32(offsetPtr(slot, 88), 0u);
        writeU32(offsetPtr(slot, 80), 0u);
        writeU32(offsetPtr(slot, 76), 0u);
        writeU32(offsetPtr(slot, 84), 0u);

        botw::GuestLocal<std::array<u8, 8>> nameStr;
        writeU32(nameStr.ptr()->data(), 0x103260c4u);
        writeU32(offsetPtr(nameStr.ptr()->data(), 4), 0x10263910u);

        u32 handle = 0u;
        if (optArg != 0u) {
            handle = botw::abi::call<u32>(0x03625220u, allocArg, nameStr.ptr()->data(), heap,
                                          optArg, 4u, 1u, 0u);
        } else {
            handle = botw::abi::call<u32>(0x030a8734u, allocArg, nameStr.ptr()->data(), heap, 4u,
                                          1u, 0u);
        }
        writeU32(offsetPtr(slot, 48), handle);
    }

    return storage;
#else
    (void)self;
    (void)heap;
    (void)optArg;
    (void)allocArg;
    (void)layerCount;
    return nullptr;
#endif
}

void initGrassMgr(u8* self, const u8* config) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_ksysUnit0384a458;

    writeU32(offsetPtr(self, 1804), readU32(offsetPtr(self, 1804)) | 0x40080001u);

    u8* sphereObj = readGuestPtr(offsetPtr(self, 56));
    copyGlobalVec3Bits(sphereObj, 0x10549dd0u);

    writeU32(offsetPtr(self, 136), readGlobalU32(0x10580ca8u));
    writeU32(offsetPtr(self, 140), readGlobalU32(0x10580cacu));
    writeU32(offsetPtr(self, 144), 0u);

    u32 flags = readU32(offsetPtr(self, 1804));
    if (readU32(offsetPtr(config, 16)) != 0u)
        flags |= 2u;
    else
        flags &= ~2u;
    writeU32(offsetPtr(self, 1804), flags);

    u8* provider = readGuestPtr(offsetPtr(config, 16));
    if (provider != nullptr) {
        const u32 mode =
            botw::abi::call<u32>(readU32(offsetPtr(readGuestPtr(provider), 12)), provider);
        flags = readU32(offsetPtr(self, 1804));
        if (mode == 1u)
            flags &= ~8u;
        else
            flags |= 8u;
        writeU32(offsetPtr(self, 1804), flags);
    } else {
        flags = readU32(offsetPtr(self, 1804)) & ~8u;
        writeU32(offsetPtr(self, 1804), flags);
    }

    provider = readGuestPtr(offsetPtr(config, 16));
    if (provider != nullptr) {
        botw::abi::call<void>(readU32(offsetPtr(readGuestPtr(provider), 20)), provider,
                              offsetPtr(self, 160));
        flags = readU32(offsetPtr(self, 1804));
    }

    constexpr u32 kSafeStringVtable = 0x10263910u;

    if (((flags >> 1) & 1u) != 0u) {
        u8* parentHeap = readGuestPtr(config);
        const u32 requestedSize = (readU32(offsetPtr(config, 24)) << 2) + 0x00400000u;
        const u32 availSize = botw::abi::call<u32>(
            readU32(offsetPtr(readGuestPtr(offsetPtr(parentHeap, 12)), 132)), parentHeap, 4u);
        const u32 heapSize = (requestedSize < availSize) ? requestedSize : availSize;

        botw::GuestLocal<std::array<u8, 8>> heapName;
        writeU32(heapName.ptr()->data(), 0x1032612cu);
        writeU32(offsetPtr(heapName.ptr()->data(), 4), kSafeStringVtable);
        u8* subHeap = botw::abi::call<u8*>(0x030a5fa0u, heapSize, heapName.ptr()->data(),
                                           readGuestPtr(config), 4u, 1u, 0u);
        botw::abi::call<u32>(readU32(offsetPtr(readGuestPtr(offsetPtr(subHeap, 12)), 132)), subHeap,
                             4u);

        const s32 layerCount =
            static_cast<s32>(readU32(offsetPtr(readGuestPtr(offsetPtr(config, 12)), 152)));
        u8* storage = createGrassGridStorage(self, subHeap, readU32(offsetPtr(config, 8)),
                                             readU32(offsetPtr(config, 24)), layerCount);
        writeU32(offsetPtr(self, 144), botw::host_to_guest(storage));

        u8* pool = botw::abi::call<u8*>(0x0308e60cu, 80u, subHeap, 4u, 0x10325cc4u);
        if (pool != nullptr) {
            writeU32(offsetPtr(self, 248), botw::host_to_guest(pool));
            for (u32 idx = 0; idx < 3u; ++idx) {
                writeU32(offsetPtr(pool, static_cast<s32>(idx * 20u)),
                         botw::host_to_guest(offsetPtr(pool, static_cast<s32>((idx + 1u) * 20u))));
            }
            writeU32(offsetPtr(pool, 60), 0u);
            writeU32(offsetPtr(self, 252), botw::host_to_guest(pool));
            writeU32(offsetPtr(self, 256), 4u);
        }

        u8* sceneObj = readGuestPtr(offsetPtr(config, 12));
        if (sceneObj != nullptr) {
            botw::abi::call<void>(0x03999488u, self, 1u, readU32(offsetPtr(sceneObj, 152)),
                                  subHeap);

            botw::GuestLocal<std::array<u8, 8>> unitName;
            writeU32(unitName.ptr()->data(), 0x1032615cu);
            writeU32(offsetPtr(unitName.ptr()->data(), 4), kSafeStringVtable);
            botw::abi::call<void>(0x039995b8u, self, 0u, unitName.ptr()->data());
            botw::abi::call<void>(0x039995dcu, self, 0u, 0u);
            botw::abi::call<void>(0x039e4aecu, self, 0u, 1u, 0xffffffffu);

            writeU16(offsetPtr(self, 10), static_cast<u16>(readU16(offsetPtr(self, 10)) & 0xfff8u));

            const f32 inv = invSqrtGrass(readGlobalF32(0x1032610cu));
            const f32 boundRad = readGlobalF32(0x10326118u) * (inv + inv);
            u8* boundSphere = readGuestPtr(offsetPtr(self, 56));
            copyGlobalVec3Bits(boundSphere, 0x10549dd0u);
            writeF32(offsetPtr(boundSphere, 12), boundRad);

            u8* matA = botw::abi::call<u8*>(
                readU32(offsetPtr(readGuestPtr(offsetPtr(self, 116)), 468)), self, 0u);
            writeU32(offsetPtr(matA, 4), (readU32(offsetPtr(matA, 4)) & 0xfc3fffffu) | 0x03800000u);

            u8* matB = botw::abi::call<u8*>(
                readU32(offsetPtr(readGuestPtr(offsetPtr(self, 116)), 468)), self, 0u);
            writeU32(offsetPtr(matB, 4), (readU32(offsetPtr(matB, 4)) & 0xffc0ffffu) | 0x00300000u);

            botw::GuestLocal<std::array<u8, 8>> shaderName;
            writeU32(shaderName.ptr()->data(), 0x1032611cu);
            writeU32(offsetPtr(shaderName.ptr()->data(), 4), kSafeStringVtable);
            botw::abi::call<void>(0x039e6c9cu, self, shaderName.ptr()->data());

            botw::GuestLocal<std::array<u8, 16>> modelArg;
            botw::abi::call<void>(0x03987f08u, modelArg.ptr()->data());
            writeU32(modelArg.ptr()->data(), 1u);
            writeU32(offsetPtr(modelArg.ptr()->data(), 4),
                     readU32(offsetPtr(readGuestPtr(offsetPtr(config, 12)), 152)));

            botw::GuestLocal<std::array<u8, 8>> modelName;
            writeU32(modelName.ptr()->data(), 0x1032612cu);
            writeU32(offsetPtr(modelName.ptr()->data(), 4), kSafeStringVtable);
            u8* model = botw::abi::call<u8*>(0x03984674u, modelName.ptr()->data(),
                                             modelArg.ptr()->data(), subHeap);
            u8* modelInst = botw::abi::call<u8*>(0x03984d28u, model, 0u, subHeap, 1u);
            writeU32(offsetPtr(self, 156), botw::host_to_guest(modelInst));
            botw::abi::call<void>(0x03986ce0u, modelInst, 1u, 1u);
            botw::abi::call<void>(0x03984eb0u, readGuestPtr(offsetPtr(self, 156)), self, 0u,
                                  subHeap);
            botw::abi::call<void>(0x03985468u, readGuestPtr(offsetPtr(self, 156)),
                                  readGuestPtr(offsetPtr(config, 12)));
        }

        const u32 cfgCount = readU32(offsetPtr(config, 20));
        writeU32(offsetPtr(self, 1708), (cfgCount == 0xffffffffu) ? 20u : cfgCount);

        botw::GuestLocal<std::array<u8, 8>> subHeapName;
        writeU32(subHeapName.ptr()->data(), 0x10326138u);
        writeU32(offsetPtr(subHeapName.ptr()->data(), 4), kSafeStringVtable);
        u8* tempHeap =
            botw::abi::call<u8*>(0x030a5fa0u, 0u, subHeapName.ptr()->data(), subHeap, 4u, 1u, 0u);
        writeU32(offsetPtr(self, 1712), botw::host_to_guest(tempHeap));
        botw::abi::call<void>(0x03841c9cu, self);

        u8* tempHeapReload = readGuestPtr(offsetPtr(self, 1712));
        botw::abi::call<void>(readU32(offsetPtr(readGuestPtr(offsetPtr(tempHeapReload, 12)), 44)),
                              tempHeapReload);

        botw::abi::call<void>(0x03a4db98u, offsetPtr(self, 1616), 0x00200000u, subHeap, 256u, 2u);

        botw::GuestLocal<std::array<u8, 12>> gpuBufInfo;
        botw::abi::call<void>(0x03a4d844u, gpuBufInfo.ptr()->data(), offsetPtr(self, 1616), 0u);
        const u32 nodeBaseAddr =
            readU32(gpuBufInfo.ptr()->data()) + readU32(offsetPtr(gpuBufInfo.ptr()->data(), 4));
        writeU32(offsetPtr(self, 1644), nodeBaseAddr);
        for (u32 idx = 0; idx < 8191u; ++idx) {
            writeU32(botw::guest_to_host<u8>(nodeBaseAddr + idx * 256u),
                     nodeBaseAddr + (idx + 1u) * 256u);
        }
        writeU32(botw::guest_to_host<u8>(nodeBaseAddr + 8191u * 256u), 0u);
        writeU32(offsetPtr(self, 1648), nodeBaseAddr);

        u8* meshPool = botw::abi::call<u8*>(
            readU32(offsetPtr(readGuestPtr(offsetPtr(subHeap, 12)), 52)), subHeap, 32400u, 4u);
        writeU32(offsetPtr(self, 1652), botw::host_to_guest(meshPool));
        for (u32 idx = 0; idx < 323u; ++idx) {
            writeU32(offsetPtr(meshPool, static_cast<s32>(idx * 100u)),
                     botw::host_to_guest(offsetPtr(meshPool, static_cast<s32>((idx + 1u) * 100u))));
        }
        writeU32(offsetPtr(meshPool, 32300), 0u);
        writeU32(offsetPtr(self, 1656), botw::host_to_guest(meshPool));

        u8* dynBuf = botw::abi::call<u8*>(0x0308e5a0u, 28u, subHeap, 4u);
        botw::GuestLocal<std::array<u8, 12>> dynBufInfo;
        if (dynBuf != nullptr) {
            botw::abi::call<void>(0x03a4d9f4u, dynBuf);
            writeU32(offsetPtr(dynBuf, 24), 0x10325f40u);
            botw::abi::call<void>(0x03a4db98u, dynBuf, 0x00080000u, subHeap, 32u, 1u);
            botw::abi::call<void>(0x03a4d844u, dynBufInfo.ptr()->data(), dynBuf, 0u);
        } else {
            botw::abi::call<void>(0x03a4db98u, 0u, 0x00080000u, subHeap, 32u, 1u);
            botw::abi::call<void>(0x03a4d844u, dynBufInfo.ptr()->data(), 0u, 0u);
        }
        writeU32(offsetPtr(self, 1680), readU32(offsetPtr(dynBufInfo.ptr()->data(), 8)));
        writeU32(offsetPtr(self, 1676), readU32(offsetPtr(dynBufInfo.ptr()->data(), 4)));
        writeU32(offsetPtr(self, 1672), readU32(dynBufInfo.ptr()->data()));
        writeU32(offsetPtr(self, 1688), readU32(offsetPtr(config, 28)));

        botw::abi::call<void>(readU32(offsetPtr(readGuestPtr(offsetPtr(subHeap, 12)), 44)),
                              subHeap);
        writeU32(offsetPtr(self, 148), botw::host_to_guest(subHeap));

        if (readU32(offsetPtr(config, 4)) != 0u) {
            const u32 hasExtra = (readU32(offsetPtr(config, 28)) != 0u) ? 1u : 0u;
            botw::abi::call<void>(0x03841ea0u, self, readU32(offsetPtr(config, 4)), hasExtra);
        }
        flags = readU32(offsetPtr(self, 1804));
    }

    if (((flags >> 1) & 1u) != 0u && ((flags >> 3) & 1u) == 0u) {
        u8* storage = readGuestPtr(offsetPtr(self, 144));

        botw::GuestLocal<std::array<u8, 268>> pathBuf;
        writeU32(pathBuf.ptr()->data(), botw::host_to_guest(offsetPtr(pathBuf.ptr()->data(), 12)));
        writeU32(offsetPtr(pathBuf.ptr()->data(), 4), 0x10263950u);
        writeU32(offsetPtr(pathBuf.ptr()->data(), 8), 256u);
        botw::abi::call<void>(0x030b0fbcu, pathBuf.ptr()->data());
        writeU8(readGuestPtr(pathBuf.ptr()->data()), readGlobalU8(0x10263a00u));
        writeU32(offsetPtr(pathBuf.ptr()->data(), 4), 0x10325d90u);

        botw::GuestLocal<std::array<u8, 80>> loadArg;
        botw::abi::call<void>(0x037e5bfcu, loadArg.ptr()->data());

        botw::abi::call<void>(readU32(offsetPtr(readGuestPtr(offsetPtr(self, 164)), 28)),
                              offsetPtr(self, 160));

        u8* globalCfg = readGlobalPtr(0x1046ca64u);
        const u32 fieldName = readU32(offsetPtr(self, 160));
        const u32 suffixAddr =
            (globalCfg != nullptr && ((readU32(offsetPtr(globalCfg, 24)) >> 28) & 1u) != 0u)
                ? 0x10326078u
                : 0x10326088u;
        botw::abi::call<void>(0x030b0e10u, pathBuf.ptr()->data(), 0x10326044u, 0x10325cb4u,
                              fieldName, suffixAddr, 0x10325cc8u);
        writeU32(offsetPtr(loadArg.ptr()->data(), 4), 2u);

        botw::GuestLocal<std::array<u8, 8>> unitName;
        writeU32(unitName.ptr()->data(), 0x1032615cu);
        writeU32(offsetPtr(unitName.ptr()->data(), 4), kSafeStringVtable);
        botw::abi::call<void>(0x030b0cb8u, offsetPtr(loadArg.ptr()->data(), 8),
                              unitName.ptr()->data());
        writeU8(offsetPtr(loadArg.ptr()->data(), 22), 1u);

        botw::abi::call<void>(0x037e63a4u, readU32(offsetPtr(storage, 32)), pathBuf.ptr()->data(),
                              loadArg.ptr()->data(), 0u);
        botw::abi::call<void>(0x03841f6cu, self, readU32(offsetPtr(storage, 16)),
                              readU32(offsetPtr(storage, 32)));
        writeU32(offsetPtr(self, 1804), readU32(offsetPtr(self, 1804)) | 4u);
        botw::abi::call<void>(0x037e5be8u, loadArg.ptr()->data(), 0u);
        flags = readU32(offsetPtr(self, 1804));
    }

    writeU32(offsetPtr(self, 1804), flags | 48u);
#else
    (void)self;
    (void)config;
#endif
}

u32 cutGrassInRadius(u8* self, const u8* pos, u32 stateVal, u8* callback, f32 radius) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_ksysUnit0384a458;

    u8* storage = readGuestPtr(offsetPtr(self, 144));
    const f32 originX = readGlobalF32(0x10549db0u);
    const f32 originZ = readGlobalF32(0x10549db4u);
    const f32 cellSize = readGlobalF32(0x103261acu);
    const f32 zeroConst = readGlobalF32(0x103260bcu);
    const f32 radiusSq = radius * radius;

    const f32 posX = readF32(pos);
    const f32 posZ = readF32(offsetPtr(pos, 8));
    const s32 minX = ppcFloorToS32(((posX - radius) - originX) / cellSize, zeroConst);
    const s32 minZ = ppcFloorToS32(((posZ - radius) - originZ) / cellSize, zeroConst);
    const s32 maxX = ppcFloorToS32(((posX + radius) - originX) / cellSize, zeroConst);
    const s32 maxZ = ppcFloorToS32(((posZ + radius) - originZ) / cellSize, zeroConst);

    u32 totalCount = 0u;
    const s32 layerCount = static_cast<s32>(readU32(offsetPtr(storage, 48)));
    if (layerCount <= 0)
        return 0u;

    const f32 initA = readGlobalF32(0x10326198u);
    const f32 initB = readGlobalF32(0x103261b0u);

    for (s32 layerIdx = 0; layerIdx < layerCount; ++layerIdx) {
        u8* baseLayers = readGuestPtr(offsetPtr(storage, 52));
        u8* layer = (static_cast<u32>(layerIdx) < readU32(offsetPtr(storage, 48)))
                        ? offsetPtr(baseLayers, layerIdx * 5556)
                        : baseLayers;

        const s32 centerX = static_cast<s32>(readU32(offsetPtr(layer, 3240)));
        const s32 centerZ = static_cast<s32>(readU32(offsetPtr(layer, 3244)));
        const s32 x0 = (minX > centerX - 4) ? minX : (centerX - 4);
        const s32 z0 = (minZ > centerZ - 4) ? minZ : (centerZ - 4);
        const s32 x1 = (maxX < centerX + 4) ? maxX : (centerX + 4);
        const s32 z1 = (maxZ < centerZ + 4) ? maxZ : (centerZ + 4);

        for (s32 z = z0; z <= z1; ++z) {
            for (s32 x = x0; x <= x1; ++x) {
                const s32 gx = x + static_cast<s32>(readGlobalU32(0x10580ca0u));
                const s32 gz = z + static_cast<s32>(readGlobalU32(0x10580ca4u));
                u8* cell = offsetPtr(layer, (gz % 9) * 360 + (gx % 9) * 40);

                u8* owner = validateGridCellOwner(cell, gx, gz);
                if (owner == nullptr)
                    continue;

                u8* node = readGuestPtr(offsetPtr(cell, 24));
                u32 cellHits = 0u;
                if (node != nullptr) {
                    if (callback != nullptr) {
                        while (node != nullptr) {
                            if (readU8(offsetPtr(node, 84)) != stateVal) {
                                const f32 distSq =
                                    botw::abi::call<f32>(0x03c6fcc8u, pos, offsetPtr(node, 68));
                                if (distSq < radiusSq) {
                                    const u32 typeIdx = readU32(offsetPtr(node, 64));
                                    u8* typeArr = readGuestPtr(offsetPtr(owner, 12));
                                    u8* typeInfo =
                                        (typeIdx < readU32(offsetPtr(owner, 8)))
                                            ? offsetPtr(typeArr, static_cast<s32>(typeIdx * 40u))
                                            : typeArr;
                                    bool markNode = true;
                                    if (readU32(typeInfo) != 0u) {
                                        botw::GuestLocal<std::array<u8, 104>> hitInfo;
                                        writeU32(hitInfo.ptr()->data(), 0x10263a00u);
                                        writeU32(offsetPtr(hitInfo.ptr()->data(), 4), 0x10263910u);
                                        writeF32(offsetPtr(hitInfo.ptr()->data(), 80), initA);
                                        writeF32(offsetPtr(hitInfo.ptr()->data(), 84), initA);
                                        writeF32(offsetPtr(hitInfo.ptr()->data(), 88), initA);
                                        writeF32(offsetPtr(hitInfo.ptr()->data(), 92), initB);
                                        writeF32(offsetPtr(hitInfo.ptr()->data(), 96), initB);
                                        writeF32(offsetPtr(hitInfo.ptr()->data(), 100), initB);
                                        botw::abi::call<void>(0x03844484u, hitInfo.ptr()->data(),
                                                              owner, node);
                                        markNode =
                                            (botw::abi::call<u32>(
                                                 readU32(offsetPtr(readGuestPtr(callback), 12)),
                                                 callback, hitInfo.ptr()->data()) != 0u);
                                    }
                                    if (markNode) {
                                        ++cellHits;
                                        writeU8(offsetPtr(node, 84), static_cast<u8>(stateVal));
                                    }
                                }
                            }
                            node = readGuestPtr(offsetPtr(node, 132));
                        }
                    } else {
                        while (node != nullptr) {
                            if (readU8(offsetPtr(node, 84)) != stateVal) {
                                const f32 distSq =
                                    botw::abi::call<f32>(0x03c6fcc8u, pos, offsetPtr(node, 68));
                                if (distSq < radiusSq) {
                                    ++cellHits;
                                    writeU8(offsetPtr(node, 84), static_cast<u8>(stateVal));
                                }
                            }
                            node = readGuestPtr(offsetPtr(node, 132));
                        }
                    }
                    if (cellHits != 0u)
                        writeU32(offsetPtr(cell, 20), 0xfffffffeu);
                }
                totalCount += cellHits;
            }
        }
    }

    return totalCount;
#else
    (void)self;
    (void)pos;
    (void)stateVal;
    (void)callback;
    (void)radius;
    return 0u;
#endif
}

void queryGrassInRadius(u8* self, const u8* pos, u32 checkDist, u8* callback, f32 radius) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_ksysUnit0384a458;

    u8* storage = readGuestPtr(offsetPtr(self, 144));
    const f32 originX = readGlobalF32(0x10549db0u);
    const f32 originZ = readGlobalF32(0x10549db4u);
    const f32 cellSize = readGlobalF32(0x103261acu);
    const f32 zeroConst = readGlobalF32(0x103260bcu);
    const f32 radiusSq = radius * radius;

    const f32 posX = readF32(pos);
    const f32 posZ = readF32(offsetPtr(pos, 8));
    const s32 minX = ppcFloorToS32(((posX - radius) - originX) / cellSize, zeroConst);
    const s32 minZ = ppcFloorToS32(((posZ - radius) - originZ) / cellSize, zeroConst);
    const s32 maxX = ppcFloorToS32(((posX + radius) - originX) / cellSize, zeroConst);
    const s32 maxZ = ppcFloorToS32(((posZ + radius) - originZ) / cellSize, zeroConst);

    const s32 layerCount = static_cast<s32>(readU32(offsetPtr(storage, 48)));
    if (layerCount <= 0)
        return;

    const f32 initA = readGlobalF32(0x10326198u);
    const f32 initB = readGlobalF32(0x103261b0u);

    for (s32 layerIdx = 0; layerIdx < layerCount; ++layerIdx) {
        u8* baseLayers = readGuestPtr(offsetPtr(storage, 52));
        u8* layer = (static_cast<u32>(layerIdx) < readU32(offsetPtr(storage, 48)))
                        ? offsetPtr(baseLayers, layerIdx * 5556)
                        : baseLayers;

        const s32 centerX = static_cast<s32>(readU32(offsetPtr(layer, 3240)));
        const s32 centerZ = static_cast<s32>(readU32(offsetPtr(layer, 3244)));
        const s32 x0 = (minX > centerX - 4) ? minX : (centerX - 4);
        const s32 z0 = (minZ > centerZ - 4) ? minZ : (centerZ - 4);
        const s32 x1 = (maxX < centerX + 4) ? maxX : (centerX + 4);
        const s32 z1 = (maxZ < centerZ + 4) ? maxZ : (centerZ + 4);

        for (s32 z = z0; z <= z1; ++z) {
            for (s32 x = x0; x <= x1; ++x) {
                const s32 gx = x + static_cast<s32>(readGlobalU32(0x10580ca0u));
                const s32 gz = z + static_cast<s32>(readGlobalU32(0x10580ca4u));
                u8* cell = offsetPtr(layer, (gz % 9) * 360 + (gx % 9) * 40);

                u8* owner = validateGridCellOwner(cell, gx, gz);
                if (owner == nullptr)
                    continue;

                u8* node = readGuestPtr(offsetPtr(cell, 24));
                while (node != nullptr) {
                    const u32 typeIdx = readU32(offsetPtr(node, 64));
                    u8* typeArr = readGuestPtr(offsetPtr(owner, 12));
                    u8* typeInfo = (typeIdx < readU32(offsetPtr(owner, 8)))
                                       ? offsetPtr(typeArr, static_cast<s32>(typeIdx * 40u))
                                       : typeArr;
                    if (readU32(typeInfo) != 0u) {
                        bool inRange = true;
                        if (checkDist != 0u) {
                            const f32 distSq =
                                botw::abi::call<f32>(0x03c6fcc8u, pos, offsetPtr(node, 68));
                            inRange = (distSq < radiusSq);
                        }
                        if (inRange) {
                            botw::GuestLocal<std::array<u8, 104>> hitInfo;
                            writeU32(hitInfo.ptr()->data(), 0x10263a00u);
                            writeU32(offsetPtr(hitInfo.ptr()->data(), 4), 0x10263910u);
                            writeF32(offsetPtr(hitInfo.ptr()->data(), 80), initA);
                            writeF32(offsetPtr(hitInfo.ptr()->data(), 84), initA);
                            writeF32(offsetPtr(hitInfo.ptr()->data(), 88), initA);
                            writeF32(offsetPtr(hitInfo.ptr()->data(), 92), initB);
                            writeF32(offsetPtr(hitInfo.ptr()->data(), 96), initB);
                            writeF32(offsetPtr(hitInfo.ptr()->data(), 100), initB);
                            botw::abi::call<void>(0x03844484u, hitInfo.ptr()->data(), owner, node);
                            if (botw::abi::call<u32>(readU32(offsetPtr(readGuestPtr(callback), 12)),
                                                     callback, hitInfo.ptr()->data()) == 0u) {
                                break;
                            }
                        }
                    }
                    node = readGuestPtr(offsetPtr(node, 132));
                }
            }
        }
    }
#else
    (void)self;
    (void)pos;
    (void)checkDist;
    (void)callback;
    (void)radius;
#endif
}

void updateGrassLayerCells(u8* self, u8* layer, u8* areaData, u8* drawCtx) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_ksysUnit0384a458;

    const u8 buildMesh = static_cast<u8>(((readU32(offsetPtr(self, 1804)) >> 7) & 1u) ^ 1u);
    const f32 cellSize = readGlobalF32(0x103261acu);
    const f32 zeroConst = readGlobalF32(0x103260bcu);

    const s32 cellX = ppcFloorToS32(
        (readF32(offsetPtr(layer, 3248)) - readF32(offsetPtr(areaData, 64))) / cellSize, zeroConst);
    const s32 cellZ = ppcFloorToS32(
        (readF32(offsetPtr(layer, 3256)) - readF32(offsetPtr(areaData, 68))) / cellSize, zeroConst);

    if (static_cast<u32>(cellX + 4) >= 28u || static_cast<u32>(cellZ + 4) >= 28u) {
        const u32 areaAddr = botw::host_to_guest(areaData);
        for (u32 row = 0; row < 9u; ++row) {
            for (u32 col = 0; col < 9u; ++col) {
                u8* cell = offsetPtr(layer, static_cast<s32>(row * 360u + col * 40u));
                if (readU32(cell) == areaAddr)
                    resetGridCell(layer, cell);
            }
        }
        return;
    }

    botw::GuestLocal<std::array<u8, 12>> gpuBufInfo;
    botw::abi::call<void>(0x03a4d844u, gpuBufInfo.ptr()->data(), offsetPtr(self, 1616), 0u);

    const f32 halfConst = readGlobalF32(0x10326110u);
    const f32 maxDistSq = readGlobalF32(0x103261f4u);
    const f32 drawParamF = readGlobalF32(0x103261f0u);

    for (s32 dz = -4; dz <= 4; ++dz) {
        for (s32 dx = -4; dx <= 4; ++dx) {
            const s32 localX = cellX + dx;
            const s32 localZ = cellZ + dz;
            if (static_cast<u32>(localX) >= 20u || static_cast<u32>(localZ) >= 20u)
                continue;
            const s32 flatIdx = localZ * 20 + localX;
            if (flatIdx < 0)
                continue;

            const s32 gx = static_cast<s32>(readU32(offsetPtr(layer, 3240))) + dx +
                           static_cast<s32>(readGlobalU32(0x10580ca0u));
            const s32 gz = static_cast<s32>(readU32(offsetPtr(layer, 3244))) + dz +
                           static_cast<s32>(readGlobalU32(0x10580ca4u));
            u8* cell = offsetPtr(layer, (gz % 9) * 360 + (gx % 9) * 40);

            u8* block = nullptr;
            const u32 areaCount = readU32(areaData);
            if (areaCount != 0u) {
                u8* blockTable = readGuestPtr(offsetPtr(areaData, 4));
                u8* blockSlot = (static_cast<u32>(flatIdx) < areaCount)
                                    ? offsetPtr(blockTable, flatIdx * 4)
                                    : blockTable;
                block = readGuestPtr(blockSlot);
            }

            const u32 prevBlock = readU32(offsetPtr(cell, 4));
            if (prevBlock != 0u) {
                if (prevBlock == botw::host_to_guest(block) &&
                    readU32(offsetPtr(cell, 8)) == static_cast<u32>(gx) &&
                    readU32(offsetPtr(cell, 12)) == static_cast<u32>(gz)) {
                    bool clearMeshes = (buildMesh == 0u);
                    if (!clearMeshes) {
                        u8* cellArea = readGuestPtr(cell);
                        const u32 cellVer = readU32(offsetPtr(cell, 20));
                        if (readU32(offsetPtr(cellArea, 80)) != cellVer) {
                            u8* maskA = readGuestPtr(offsetPtr(block, 48));
                            const u32 wordCount = readU32(maskA);
                            u8* maskB = readGuestPtr(offsetPtr(cellArea, 84));
                            for (u32 w = 0; w < wordCount; ++w) {
                                if ((readU32(offsetPtr(maskA, static_cast<s32>(4u + w * 4u))) &
                                     readU32(offsetPtr(maskB, static_cast<s32>(4u + w * 4u)))) !=
                                    0u) {
                                    clearMeshes = true;
                                    break;
                                }
                            }
                        }
                        if (!clearMeshes && cellVer == 0xfffffffeu)
                            clearMeshes = true;
                    }
                    if (clearMeshes)
                        recycleCellMeshes(layer, cell);
                } else {
                    resetGridCell(layer, cell);
                }
            }

            if (block == nullptr)
                continue;

            writeU32(offsetPtr(cell, 20), readU32(offsetPtr(areaData, 80)));

            const f32 centerX = (readF32(block) + readF32(offsetPtr(block, 12))) * halfConst;
            const f32 centerZ =
                (readF32(offsetPtr(block, 8)) + readF32(offsetPtr(block, 20))) * halfConst;
            const f32 diffX = centerX - readF32(offsetPtr(layer, 3248));
            const f32 diffZ = centerZ - readF32(offsetPtr(layer, 3256));
            const f32 distSq = std::fmaf(diffX, diffX, diffZ * diffZ);
            if (distSq > maxDistSq)
                continue;

            const u32 lodIdx = botw::abi::call<u32>(0x038478ccu, self, distSq);
            u8* lodSlot = offsetPtr(cell, static_cast<s32>(28u + lodIdx * 4u));
            if (readU32(lodSlot) != 0u)
                continue;

            recycleCellMeshes(layer, cell);

            writeU32(offsetPtr(cell, 4), botw::host_to_guest(block));
            writeU32(offsetPtr(cell, 16), static_cast<u32>(flatIdx));
            writeU32(cell, botw::host_to_guest(areaData));
            writeU32(offsetPtr(cell, 8), static_cast<u32>(gx));
            writeU32(offsetPtr(cell, 12), static_cast<u32>(gz));

            u8* nodeHeadField = offsetPtr(cell, 24);
            if (readU32(nodeHeadField) == 0u) {
                const s32 instCount = static_cast<s32>(readU32(offsetPtr(block, 52)));
                if (instCount > 0) {
                    const f32 c0 = readGlobalF32(0x10549e0cu);
                    const f32 c1 = readGlobalF32(0x10549e10u);
                    const f32 c2 = readGlobalF32(0x10549e14u);
                    const f32 c3 = readGlobalF32(0x10549e18u);

                    u8* prevLink = nodeHeadField;
                    for (s32 instIdx = 0; instIdx < static_cast<s32>(readU32(offsetPtr(block, 52)));
                         ++instIdx) {
                        u8* instBase = readGuestPtr(offsetPtr(block, 56));
                        u8* srcInst = (static_cast<u32>(instIdx) < readU32(offsetPtr(block, 52)))
                                          ? offsetPtr(instBase, instIdx * 68)
                                          : instBase;

                        u8* node = readGuestPtr(offsetPtr(self, 1644));
                        if (node != nullptr) {
                            writeU32(offsetPtr(self, 1644), readU32(node));
                            if (offsetPtr(node, 48) == nullptr)
                                botw::abi::call<u8*>(0x0308e578u, 16u);
                            if (offsetPtr(node, 68) == nullptr)
                                botw::abi::call<u8*>(0x0308e578u, 12u);
                            botw::abi::call<void>(0x03a83618u, offsetPtr(node, 88));
                        }

                        for (u32 w = 0; w < 12u; ++w) {
                            writeU32(offsetPtr(node, static_cast<s32>(w * 4u)),
                                     readU32(offsetPtr(srcInst, static_cast<s32>(w * 4u))));
                        }

                        botw::abi::call<void>(0x03a4d754u, gpuBufInfo.ptr()->data(), node);

                        botw::GuestLocal<std::array<u8, 12>> copyInfo;
                        copyVec3Bits(copyInfo.ptr()->data(), gpuBufInfo.ptr()->data());
                        botw::abi::call<void>(0x03a83a78u, offsetPtr(node, 88),
                                              copyInfo.ptr()->data(), 64u);

                        const u32 stride = static_cast<u32>(readU8(offsetPtr(node, 121))) *
                                           static_cast<u32>(readU16(offsetPtr(node, 124)));
                        const u32 byteSize =
                            readU32(offsetPtr(node, 100)) * stride + readU32(offsetPtr(node, 112));
                        botw::GuestLocal<std::array<u8, 12>> flushDesc;
                        writeU32(flushDesc.ptr()->data(), readU32(offsetPtr(node, 108)));
                        writeU32(offsetPtr(flushDesc.ptr()->data(), 4), byteSize);
                        writeU32(offsetPtr(flushDesc.ptr()->data(), 8),
                                 readU32(offsetPtr(node, 116)));
                        botw::abi::call<void>(0x03a4d724u, flushDesc.ptr()->data(),
                                              readU32(offsetPtr(node, 96)));

                        writeF32(offsetPtr(node, 48), c0);
                        writeF32(offsetPtr(node, 52), c1);
                        writeF32(offsetPtr(node, 56), c2);
                        writeF32(offsetPtr(node, 60), c3);

                        writeU32(offsetPtr(node, 64), readU32(offsetPtr(srcInst, 48)));
                        writeU32(offsetPtr(node, 68), readU32(offsetPtr(srcInst, 52)));
                        writeU32(offsetPtr(node, 72), readU32(offsetPtr(srcInst, 56)));
                        writeU32(offsetPtr(node, 76), readU32(offsetPtr(srcInst, 60)));
                        writeU32(offsetPtr(node, 80), readU32(offsetPtr(srcInst, 64)));
                        writeU8(offsetPtr(node, 84), 1u);
                        writeU32(offsetPtr(node, 132), 0u);

                        writeU32(prevLink, botw::host_to_guest(node));
                        prevLink = offsetPtr(node, 132);
                    }
                }
            }

            if (buildMesh == 0u)
                continue;

            u8* meshObj = readGuestPtr(offsetPtr(self, 1652));
            if (meshObj != nullptr) {
                writeU32(offsetPtr(self, 1652), readU32(meshObj));
                botw::abi::call<void>(0x04211384u, meshObj, 100u);
                botw::abi::call<void>(0x0420cbd8u, meshObj, 3u, 32u, 0x03a74684u);
                initZeroWord(offsetPtr(meshObj, 96));
            }
            writeU32(lodSlot, botw::host_to_guest(meshObj));

            for (u32 pass = 0; pass < 3u; ++pass) {
                u8* passObj = offsetPtr(meshObj, static_cast<s32>(pass * 32u));
                if (readU32(offsetPtr(drawCtx, 8)) == 0u) {
                    botw::GuestLocal<std::array<u8, 12>> dynDesc;
                    copyVec3Bits(dynDesc.ptr()->data(), offsetPtr(self, 1672));
                    botw::abi::call<void>(0x03a4d724u, dynDesc.ptr()->data(), 0x00080000u);
                    copyVec3Bits(offsetPtr(drawCtx, 8), dynDesc.ptr()->data());
                    writeU32(offsetPtr(drawCtx, 20), 0x00080000u);
                }

                botw::abi::call<void>(0x030c08e0u, readGlobalU32(0x1046c92cu));

                writeU32(drawCtx, readU32(offsetPtr(self, 1684)));
                writeU32(offsetPtr(drawCtx, 4), botw::host_to_guest(passObj));
                u32 alignedObj = (botw::host_to_guest(drawCtx) + 31u) & ~3u;
                if (alignedObj != 0u)
                    alignedObj = botw::abi::call<u32>(0x03a4d518u, alignedObj);
                writeU32(offsetPtr(drawCtx, 24), alignedObj);
                botw::abi::call<void>(0x03a4d510u, alignedObj, readU32(offsetPtr(drawCtx, 4)));

                botw::GuestLocal<std::array<u8, 12>> bufArg;
                copyVec3Bits(bufArg.ptr()->data(), offsetPtr(drawCtx, 8));
                const u8 ok =
                    botw::abi::call<u8>(0x03a7496cu, readU32(offsetPtr(drawCtx, 4)),
                                        bufArg.ptr()->data(), readU32(offsetPtr(drawCtx, 20)), 0u);
                writeU8(offsetPtr(drawCtx, 48), ok);

                botw::GuestLocal<std::array<u8, 20>> drawParam;
                writeU32(drawParam.ptr()->data(), 0u);
                writeU32(offsetPtr(drawParam.ptr()->data(), 4), 0u);
                writeU32(offsetPtr(drawParam.ptr()->data(), 8), 0u);
                writeU32(offsetPtr(drawParam.ptr()->data(), 12), 0xffffffffu);
                writeF32(offsetPtr(drawParam.ptr()->data(), 16), drawParamF);

                u8* node = readGuestPtr(nodeHeadField);
                if (node != nullptr) {
                    const u32 passKind = readGlobalU32(0x10326038u + pass * 4u);
                    if (passKind == 8u) {
                        while (node != nullptr) {
                            if (readU8(offsetPtr(node, 84)) != 0u) {
                                const u32 typeIdx = readU32(offsetPtr(node, 64));
                                u8* typeArr = readGuestPtr(offsetPtr(areaData, 12));
                                u8* typeInfo =
                                    (typeIdx < readU32(offsetPtr(areaData, 8)))
                                        ? offsetPtr(typeArr, static_cast<s32>(typeIdx * 40u))
                                        : typeArr;
                                const u32 typePtr = readU32(typeInfo);
                                if (typePtr != 0u && readU8(offsetPtr(typeInfo, 32)) != 0u) {
                                    botw::abi::call<void>(0x0340a9dcu, readGlobalU32(0x1046f428u),
                                                          readU32(offsetPtr(drawCtx, 24)), typePtr,
                                                          readGlobalU32(0x10326038u + pass * 4u),
                                                          lodIdx, 0u, 0u, offsetPtr(node, 88), 1u,
                                                          drawParam.ptr()->data());
                                }
                            }
                            node = readGuestPtr(offsetPtr(node, 132));
                        }
                    } else {
                        while (node != nullptr) {
                            if (readU8(offsetPtr(node, 84)) != 0u) {
                                const u32 typeIdx = readU32(offsetPtr(node, 64));
                                u8* typeArr = readGuestPtr(offsetPtr(areaData, 12));
                                u8* typeInfo =
                                    (typeIdx < readU32(offsetPtr(areaData, 8)))
                                        ? offsetPtr(typeArr, static_cast<s32>(typeIdx * 40u))
                                        : typeArr;
                                const u32 typePtr = readU32(typeInfo);
                                if (typePtr != 0u) {
                                    botw::abi::call<void>(0x0340a9dcu, readGlobalU32(0x1046f428u),
                                                          readU32(offsetPtr(drawCtx, 24)), typePtr,
                                                          readGlobalU32(0x10326038u + pass * 4u),
                                                          lodIdx, 0u, 0u, offsetPtr(node, 88), 1u,
                                                          drawParam.ptr()->data());
                                }
                            }
                            node = readGuestPtr(offsetPtr(node, 132));
                        }
                    }
                }

                botw::abi::call<void>(0x03a74b3cu, readU32(offsetPtr(drawCtx, 4)),
                                      readU32(drawCtx));
                writeU8(offsetPtr(drawCtx, 48), 0u);
                u8* dynObj = readGuestPtr(offsetPtr(drawCtx, 24));
                writeU32(drawCtx, 0u);
                writeU32(offsetPtr(drawCtx, 4), 0u);
                botw::abi::call<void>(readU32(offsetPtr(readGuestPtr(dynObj), 28)), dynObj, 2u);
                writeU32(offsetPtr(drawCtx, 24), 0u);

                const u32 passBit = 1u << pass;
                if ((readU8(offsetPtr(passObj, 16)) & 1u) != 0u)
                    writeU32(offsetPtr(meshObj, 96), readU32(offsetPtr(meshObj, 96)) | passBit);
                else
                    writeU32(offsetPtr(meshObj, 96), readU32(offsetPtr(meshObj, 96)) & ~passBit);

                const u32 passBytes = readU32(offsetPtr(passObj, 20));
                if (readU32(offsetPtr(self, 1796)) < passBytes) {
                    writeU32(offsetPtr(self, 1784), readU32(offsetPtr(areaData, 56)));
                    writeU32(offsetPtr(self, 1788), readU32(offsetPtr(areaData, 60)));
                    writeU32(offsetPtr(self, 1792), static_cast<u32>(flatIdx));
                    writeU32(offsetPtr(self, 1796), passBytes);
                }

                botw::abi::call<void>(0x030c0900u, readGlobalU32(0x1046c92cu));
            }
        }
    }
#else
    (void)self;
    (void)layer;
    (void)areaData;
    (void)drawCtx;
#endif
}

BOTW_EXPORT(0x038414c0, &createGrassGridStorage);
BOTW_EXPORT(0x0384204c, &initGrassMgr);
BOTW_EXPORT(0x038445d0, &cutGrassInRadius);
BOTW_EXPORT(0x03844c08, &queryGrassInRadius);
BOTW_EXPORT(0x03847db4, &updateGrassLayerCells);

} // namespace ksys
