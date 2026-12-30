#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <cstdint>
#include <utility>

namespace {

[[maybe_unused]] inline u32 readGuestU32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u32>(*botw::guest_to_host<be<u32>>(addr));
#else
    (void)addr;
    return 0u;
#endif
}

[[maybe_unused]] inline u32 readGuestU8(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u32>(*botw::guest_to_host<u8>(addr));
#else
    (void)addr;
    return 0u;
#endif
}

[[maybe_unused]] inline f32 readGuestF32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<f32>(*botw::guest_to_host<be<f32>>(addr));
#else
    (void)addr;
    return 0.0f;
#endif
}

[[maybe_unused]] inline u32 readU32(const u8* p) {
    return static_cast<u32>(*reinterpret_cast<const be<u32>*>(p));
}

[[maybe_unused]] inline u32 readU16(const u8* p) {
    return static_cast<u32>(*reinterpret_cast<const be<u16>*>(p));
}

[[maybe_unused]] inline u32 readU8(const u8* p) { return static_cast<u32>(*p); }

[[maybe_unused]] inline f32 readF32(const u8* p) {
    return static_cast<f32>(*reinterpret_cast<const be<f32>*>(p));
}

[[maybe_unused]] inline void writeU32(u8* p, u32 v) { *reinterpret_cast<be<u32>*>(p) = v; }

[[maybe_unused]] inline void writeU16(u8* p, u16 v) { *reinterpret_cast<be<u16>*>(p) = v; }

[[maybe_unused]] inline void writeU8(u8* p, u8 v) { *p = v; }

[[maybe_unused]] inline void writeF32(u8* p, f32 v) { *reinterpret_cast<be<f32>*>(p) = v; }

[[maybe_unused]] inline u8* toHostPtr(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return botw::guest_to_host<u8>(addr);
#else
    return reinterpret_cast<u8*>(static_cast<uintptr_t>(addr));
#endif
}

template <typename... Args> inline u32 callU32(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u32>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0u;
#endif
}

template <typename... Args> inline u8* callPtr(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u8*>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return nullptr;
#endif
}

template <typename... Args> inline void callVoid(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
#endif
}

struct UniformSlotDesc {
    u32 nameAddr;
    u32 blockIdx;
    u32 flags;
    u32 memberOffset;
    u32 flagA;
    u32 flagB;
    u32 fieldOffset;
};

struct ShaderProgramSlotDesc {
    u32 fieldOffset;
    u32 nameAddr;
};

} // namespace

namespace agl {

void initDebugShaderUniformsAndPrograms(u8* shaderProgram) {
    static constexpr std::array<UniformSlotDesc, 27> kUniformSlots{{
        {0x103a5dacU, 0u, 0x813u, 0u, 0u, 0u, 0x4c0u},
        {0x103a5c30U, 2u, 0x811u, 0u, 0u, 0u, 0x4c4u},
        {0x103a5db8U, 15u, 0x813u, 0u, 0u, 0u, 0x4c8u},
        {0x103a5b08U, 3u, 0x813u, 0u, 0u, 0u, 0x4ccu},
        {0x103a5b1cU, 4u, 0x813u, 0u, 0u, 0u, 0x4d0u},
        {0x103a5ad8U, 5u, 0x813u, 0u, 0u, 0u, 0x4d4u},
        {0x103a5dc8U, 10u, 0x813u, 0u, 1u, 1u, 0x4dcu},
        {0x103a5dd4U, 11u, 0x813u, 0u, 1u, 1u, 0x4e0u},
        {0x103a5c40U, 6u, 0x813u, 0u, 0u, 0u, 0x4e4u},
        {0x103a5c58U, 7u, 0x813u, 0u, 0u, 0u, 0x4e8u},
        {0x103a5c70U, 12u, 0x813u, 0u, 0u, 0u, 0x4ecu},
        {0x103a5c88U, 13u, 0x813u, 0u, 0u, 0u, 0x4f0u},
        {0x103a5ca0U, 14u, 0x813u, 0u, 0u, 0u, 0x4f4u},
        {0x103a5ae8U, 8u, 0x813u, 0u, 1u, 0u, 0x4f8u},
        {0x103a5af8U, 8u, 0x813u, 4u, 1u, 0u, 0x4fcu},
        {0x103a5de0U, 8u, 0x813u, 8u, 1u, 0u, 0x500u},
        {0x103a5df4U, 9u, 0x813u, 0u, 1u, 0u, 0x504u},
        {0x103a5cb8U, 9u, 0x813u, 4u, 1u, 0u, 0x508u},
        {0x103a5cc8U, 9u, 0x813u, 8u, 1u, 0u, 0x50cu},
        {0x103a5cdcU, 9u, 0x813u, 12u, 1u, 0u, 0x510u},
        {0x103a5cecU, 9u, 0x813u, 16u, 1u, 0u, 0x514u},
        {0x103a5e04U, 9u, 0x813u, 20u, 1u, 0u, 0x518u},
        {0x103a5e14U, 9u, 0x813u, 24u, 1u, 0u, 0x51cu},
        {0x103a5e24U, 9u, 0x813u, 28u, 1u, 0u, 0x520u},
        {0x103a5e34U, 9u, 0x813u, 32u, 1u, 0u, 0x524u},
        {0x103a5e48U, 9u, 0x813u, 36u, 1u, 0u, 0x528u},
        {0x103a5e5cU, 9u, 0x813u, 40u, 1u, 0u, 0x52cu},
    }};

    static constexpr std::array<ShaderProgramSlotDesc, 34> kProgramSlots{{
        {0x614u, 0x103a5e70U}, {0x61cu, 0x103a5e84U}, {0x624u, 0x103a5e98U}, {0x62cu, 0x103a5cfcU},
        {0x634u, 0x103a5d14U}, {0x63cu, 0x103a5eacU}, {0x534u, 0x103a5ec8U}, {0x53cu, 0x103a5ee8U},
        {0x544u, 0x103a5f08U}, {0x54cu, 0x103a5f28U}, {0x554u, 0x103a5b30U}, {0x55cu, 0x103a5b54U},
        {0x564u, 0x103a5b78U}, {0x56cu, 0x103a5b9cU}, {0x574u, 0x103a5f48U}, {0x57cu, 0x103a5f6cU},
        {0x584u, 0x103a5f90U}, {0x58cu, 0x103a5fb4U}, {0x594u, 0x103a5bc0U}, {0x59cu, 0x103a5bdcU},
        {0x5a4u, 0x103a5bf8U}, {0x5acu, 0x103a5c14U}, {0x5b4u, 0x103a5fd8U}, {0x5bcu, 0x103a5ffcU},
        {0x5c4u, 0x103a6020U}, {0x5ccu, 0x103a6044U}, {0x5d4u, 0x103a5d2cU}, {0x5dcu, 0x103a5d4cU},
        {0x5e4u, 0x103a5d6cU}, {0x5ecu, 0x103a5d8cU}, {0x5f4u, 0x103a6068U}, {0x5fcu, 0x103a608cU},
        {0x604u, 0x103a60b0U}, {0x60cu, 0x103a60d4U},
    }};

    writeU32(shaderProgram + 0x4d4u, 0xffffffffu);
    for (const auto& desc : kUniformSlots) {
        const u32 slotVal = callU32(0x03b64f70u, shaderProgram, desc.nameAddr, desc.blockIdx,
                                    desc.flags, desc.memberOffset, desc.flagA, desc.flagB);
        writeU32(shaderProgram + desc.fieldOffset, slotVal);
    }
    for (const auto& prog : kProgramSlots) {
        callVoid(0x03b681d0u, shaderProgram + prog.fieldOffset, shaderProgram, prog.nameAddr);
    }
}

void initSkyAtmosphereLut(u8* skyObj, u8* params, u8* heap) {
    callVoid(0x03b22da8u, skyObj);

    const u32 p0 = readU32(params + 0u);
    const u32 p1 = readU32(params + 4u);
    const u32 p2 = readU32(params + 8u);
    writeU32(skyObj + 0xb50u, p0);
    writeU32(skyObj + 0xb54u, p0);
    writeU32(skyObj + 0xd78u, p0);
    writeU32(skyObj + 0xd7cu, p1);
    writeU32(skyObj + 0xd80u, p2);
    writeU32(skyObj + 0xb84u, p1);
    writeU32(skyObj + 0xb88u, p2);

    botw::GuestLocal<std::array<u8, 164>> localTex;
    u8* localTexPtr = localTex.ptr()->data();
    callVoid(0x03a7e38cu, localTexPtr);
    callVoid(0x03a7e618u, localTexPtr, 1u, p2, p0, p0, 1u, 1u, 0u, 0u, 1u);

    const u32 texSize = readU32(localTexPtr + 56u);
    const u32 texAlign = readU32(localTexPtr + 80u);
    u8* handle = callPtr(0x0308e5a0u, 0x1cu, heap, 4u);

    if (handle != nullptr) {
        callVoid(0x03a4d9f4u, handle);
        writeU32(handle + 0x18u, 0x10372660u);
    }
    callVoid(0x03a4db98u, handle, texSize, heap, texAlign, 0u);

    botw::GuestLocal<std::array<u8, 12>> allocInfo;
    u8* allocInfoPtr = allocInfo.ptr()->data();
    callVoid(0x03a4d844u, allocInfoPtr, handle, 0u);
    writeU32(skyObj + 0x9fcu, readU32(allocInfoPtr + 0u));
    writeU32(skyObj + 0xa00u, readU32(allocInfoPtr + 4u));
    writeU32(skyObj + 0xa04u, readU32(allocInfoPtr + 8u));

    callVoid(0x03a4d73cu, skyObj + 0x9fcu, readU32(localTexPtr + 56u));
    callVoid(0x03a7e618u, skyObj + 0x95cu, 1u, readU32(skyObj + 0xb88u), readU32(skyObj + 0xb54u),
             readU32(skyObj + 0xb54u), 1u, 1u, 0u, 0u, 1u);

    botw::GuestLocal<std::array<u8, 12>> copyBlock;
    u8* copyBlockPtr = copyBlock.ptr()->data();
    writeU32(copyBlockPtr + 0u, readU32(skyObj + 0x9fcu));
    writeU32(copyBlockPtr + 4u, readU32(skyObj + 0xa00u));
    writeU32(copyBlockPtr + 8u, readU32(skyObj + 0xa04u));
    callVoid(0x03a7e6f8u, skyObj + 0x95cu, copyBlockPtr, 0u);

    callVoid(0x02f4c3c0u, skyObj + 0x374u, skyObj + 0x95cu, readU8(skyObj + 0x41au),
             readU16(skyObj + 0x418u));
    callVoid(0x03a82dc8u, skyObj + 0x4ccu, skyObj + 0x95cu);

    botw::GuestLocal<std::array<u8, 8>> strEntry;
    u8* strEntryPtr = strEntry.ptr()->data();
    writeU32(strEntryPtr + 0u, 0x1037268cu);
    writeU32(strEntryPtr + 4u, 0x10263910u);
    callVoid(0x03abd63cu, skyObj + 0xb90u, 1u, strEntryPtr, heap);
}

void dumpRenderStateInfo(u8* stateObj) {
    callVoid(0x03b5b894u, 0x103a58d0u, readU32(stateObj + 0xcu));
    callVoid(0x03b5b894u, 0x103a587cu, readGuestU32(readU32(stateObj + 0x18u) + 0xcu) + 0x10u);
    callVoid(0x03b5b894u, 0x103a58ecu, readU32(stateObj + 0x10u));
    callVoid(0x03b5b894u, 0x103a5908u, readU32(stateObj + 0x14u));
    callVoid(0x03b5b894u, 0x103a5924u, readU32(stateObj + 0x6acu));
    callVoid(0x03b5b894u, 0x103a5940u, readU32(stateObj + 0x38u));
    callVoid(0x03b5b894u, 0x103a595cu, readU32(stateObj + 0x4cu));
    callVoid(0x03b5b894u, 0x103a5924u, readU32(stateObj + 0x54u));
    callVoid(0x03b5b894u, 0x103a5978u, readU32(stateObj + 0x50u));
    callVoid(0x03b5b894u, 0x103a5924u, readU32(stateObj + 0x58u));
    callVoid(0x03b5b894u, 0x103a5994u, readU32(stateObj + 0x28u));
    callVoid(0x03b5b894u, 0x103a5924u, readU32(stateObj + 0x6b0u));
    callVoid(0x03b5b894u, 0x103a59b0u, readU32(stateObj + 0x20u));
    callVoid(0x03b5b894u, 0x103a5924u, readU32(stateObj + 0x6b4u));
    callVoid(0x03b5b894u, 0x103a5898u);
    callVoid(0x03b5b894u, 0x103a58b4u, readU32(stateObj + 0xcu));
    callVoid(0x03b5b894u, 0x103a59ccu, readU32(stateObj + 0x6c4u));
    callVoid(0x03b5b894u, 0x103a59e8u, readU32(stateObj + 0x6c8u));
    callVoid(0x03b5b894u, 0x103a5a04u, readU32(stateObj + 0x6d0u));
    callVoid(0x03b5b894u, 0x103a5a20u, readU32(stateObj + 0x6d4u));
    callVoid(0x03b5b894u, 0x103a5a3cu, readU32(stateObj + 0x6d8u));
    callVoid(0x03b5b894u, 0x103a5a58u, readU32(stateObj + 0x6dcu));
    callVoid(0x03b5b894u, 0x103a5a74u, readU32(stateObj + 0x6e0u));
    callVoid(0x03b5b894u, 0x103a5a90u, readU32(stateObj + 0x6ccu));
    callVoid(0x03b5b894u, 0x103a5aacu, readU32(stateObj + 0x6e4u));
    callVoid(0x03b5b894u, 0x103a5898u);
}

void renderSkyAtmospherePass(u8* skyObj, u8* drawCtx) {
    callVoid(0x03a77f4cu, skyObj + 0x48u, drawCtx);
    callVoid(0x03a7e618u, skyObj + 0x95cu, 1u, readU32(skyObj + 0xb88u), readU32(skyObj + 0xb54u),
             readU32(skyObj + 0xb54u), 1u, 1u, 0u, 0u, 1u);

    botw::GuestLocal<std::array<u8, 12>> texBlock;
    u8* texBlockPtr = texBlock.ptr()->data();
    writeU32(texBlockPtr + 0u, readU32(skyObj + 0x9fcu));
    writeU32(texBlockPtr + 4u, readU32(skyObj + 0xa00u));
    writeU32(texBlockPtr + 8u, readU32(skyObj + 0xa04u));
    callVoid(0x03a7e6f8u, skyObj + 0x95cu, texBlockPtr, 0u);

    callVoid(0x02f4c3c0u, skyObj + 0x374u, skyObj + 0x95cu, readU8(skyObj + 0x41au),
             readU16(skyObj + 0x418u));
    callVoid(0x03a82dc8u, skyObj + 0x4ccu, skyObj + 0x95cu);

    botw::GuestLocal<std::array<u8, 152>> depthBlendState;
    u8* statePtr = depthBlendState.ptr()->data();
    callVoid(0x030c0928u, statePtr);
    writeU32(statePtr + 4u, readU32(statePtr + 4u) & 0xfffffff9u);
    writeU32(statePtr + 24u, readU32(statePtr + 24u) & 0xfffffeffu);
    callVoid(0x030c0a80u, statePtr, drawCtx);

    callVoid(0x030c078cu, skyObj + 0x334u, drawCtx);
    botw::GuestLocal<std::array<u8, 24>> stateBackup;
    u8* backupPtr = stateBackup.ptr()->data();
    callVoid(0x030c4190u, backupPtr, skyObj + 0x334u);
    callVoid(0x030c44ccu, backupPtr, drawCtx, skyObj + 0x334u);

    const u32 shaderMgr = readGuestU32(0x1047ed58u);
    u32 progAddr = 0u;
    if (readGuestU32(shaderMgr + 0x14u) > 0x5eu) {
        progAddr = readGuestU32(readGuestU32(shaderMgr + 0x1cu) + 0x178u);
    }
    u8* progPtr = toHostPtr(progAddr);
    callVoid(0x03a7ad10u, progPtr, drawCtx, 1u);

    botw::GuestLocal<std::array<u8, 384>> uniformScope;
    u8* scopePtr = uniformScope.ptr()->data();
    callVoid(0x03a83008u, scopePtr, readU32(skyObj + 0x32cu));
    callVoid(0x03a7acecu, progPtr);
    callVoid(0x03a833ecu, scopePtr, drawCtx, toHostPtr(readU32(progPtr + 0x4cu)), 0xffffffffu, 0u);

    const f32 nearDist = readF32(skyObj + 0xb7cu);
    const f32 farDist = readF32(skyObj + 0xb80u);
    const f32 oneVal = readGuestF32(0x10372674u);
    botw::GuestLocal<std::array<u8, 16>> clipParams;
    u8* clipPtr = clipParams.ptr()->data();
    writeF32(clipPtr + 0u, nearDist);
    writeF32(clipPtr + 4u, oneVal - (nearDist / farDist));
    writeF32(clipPtr + 8u, nearDist);
    writeF32(clipPtr + 12u, oneVal / (farDist - nearDist));

    const u32 uniformLocAddr = readU32(progPtr + 0x34u);
    if (static_cast<s32>(readGuestU32(uniformLocAddr)) != -1) {
        callVoid(0x03a788f8u, toHostPtr(uniformLocAddr), drawCtx, 4u, clipPtr);
    }

    const u32 globalResMgr = readGuestU32(0x1047ec50u);
    callVoid(0x03a84740u, toHostPtr(globalResMgr + 0x4fcu), drawCtx);

    const u32 globalDrawMgr = readGuestU32(0x1047ebc0u);
    if (readGuestU32(globalDrawMgr + 0x1d8u) != 0u) {
        callVoid(0x040045f0u, readGuestU32(globalDrawMgr + 0x1c8u),
                 readGuestU32(globalDrawMgr + 0x1d8u), readGuestU32(globalDrawMgr + 0x1c4u),
                 readGuestU32(globalDrawMgr + 0x1ccu) + readGuestU32(globalDrawMgr + 0x1d0u), 0u,
                 1u, 0u);
    }

    callVoid(0x03a775ecu, skyObj + 0x374u, drawCtx);
}

void drawDebugPrimitive(u8* ctx, u8* drawCtx, u8* meshObj, u8* colorA, u8* colorB) {
    const u32 shaderMgr = readGuestU32(0x1047ed58u);
    u32 progHolderAddr = 0u;
    if (readGuestU32(shaderMgr + 0x14u) > 0x3eu) {
        progHolderAddr = readGuestU32(readGuestU32(shaderMgr + 0x1cu) + 0xf8u);
    }
    const u32 progAddr = readGuestU32(readGuestU32(progHolderAddr) + 8u);
    u8* progPtr = toHostPtr(progAddr);

    callVoid(0x03a7ad10u, progPtr, drawCtx, 1u);

    botw::GuestLocal<std::array<u8, 16>> premulColor;
    u8* premulPtr = premulColor.ptr()->data();
    const f32 alphaA = readF32(colorA + 12u);
    writeF32(premulPtr + 0u, readF32(colorA + 0u) * alphaA);
    writeF32(premulPtr + 4u, readF32(colorA + 4u) * alphaA);
    writeF32(premulPtr + 8u, readF32(colorA + 8u) * alphaA);
    writeF32(premulPtr + 12u, alphaA);

    u32 uniformLocAddr = readU32(progPtr + 0x34u);
    if (readU32(progPtr + 0x30u) > 5u) {
        uniformLocAddr += 0x3cu;
    }
    if (static_cast<s32>(readGuestU32(uniformLocAddr)) != -1) {
        callVoid(0x03a788f8u, toHostPtr(uniformLocAddr), drawCtx, 4u, premulPtr);
    }

    botw::GuestLocal<std::array<u8, 152>> samplerState;
    u8* statePtr = samplerState.ptr()->data();
    callVoid(0x030c0928u, statePtr);
    writeU32(statePtr + 4u, readU32(statePtr + 4u) & 0xfffffff9u);
    writeU32(statePtr + 32u, (readU32(statePtr + 32u) & 0xe0e0e0e0u) | 0x0d010d01u);

    const f32 alphaB = readF32(colorB + 12u);
    const f32 rB = readF32(colorB + 0u) * alphaB;
    const f32 gB = readF32(colorB + 4u) * alphaB;
    const f32 bB = readF32(colorB + 8u) * alphaB;
    writeF32(statePtr + 92u, rB);
    writeF32(statePtr + 96u, gB);
    writeF32(statePtr + 100u, bB);
    writeF32(statePtr + 104u, alphaB);
    writeF32(statePtr + 132u, rB);
    writeF32(statePtr + 136u, gB);
    writeF32(statePtr + 140u, bB);
    writeF32(statePtr + 144u, alphaB);

    callVoid(0x030c0a80u, statePtr, drawCtx);
    callVoid(0x03a9e934u, ctx, drawCtx, progPtr, meshObj);
}

void setupDebugDrawStateAndRender(u8* renderer, u8* drawCtx, u8* renderItem) {
    botw::GuestLocal<std::array<u8, 152>> stateObj;
    botw::GuestLocal<std::array<u8, 28>> backupObj;
    u8* statePtr = stateObj.ptr()->data();
    u8* backupPtr = backupObj.ptr()->data();

    callVoid(0x030c0928u, statePtr);
    const u32 val108 = (readU32(statePtr + 108u) & 0xfffffff0u) | 7u;
    writeU32(statePtr + 108u, val108);
    writeU32(statePtr + 4u, readU32(statePtr + 4u) & 0xfffffff9u);
    const u32 val24Mask = (val108 != 0u) ? 0u : 0x10u;
    writeU32(statePtr + 24u, (val24Mask & 0x70u) | (readU32(statePtr + 24u) & 0xffffff8fu));

    const u32 itemCfgAddr = readU32(renderItem + 0xcu);
    const u32 blendMode = readGuestU32(itemCfgAddr + 0x1d0u);
    if (blendMode == 0u) {
        writeU32(statePtr + 32u, (readU32(statePtr + 32u) & 0xe000e000u) | 0x05040504u);
    } else if (blendMode == 1u) {
        writeU32(statePtr + 32u, (readU32(statePtr + 32u) & 0xe000e000u) | 0x01040104u);
    } else if (blendMode < 3u) {
        writeU32(statePtr + 32u, (readU32(statePtr + 32u) & 0xe000e000u) | 0x02000200u);
    } else if (blendMode == 3u) {
        writeU32(statePtr + 32u, (readU32(statePtr + 32u) & 0xe000e000u) | 0x01090109u);
    }

    callVoid(0x030c0a80u, statePtr, drawCtx);
    u8* itemSub = toHostPtr(readU32(renderItem + 0x10u));
    callVoid(0x030c4190u, backupPtr, itemSub);
    callVoid(0x030c44ccu, backupPtr, drawCtx, itemSub);
    callVoid(0x030c078cu, itemSub, drawCtx);

    u8* progPtr = toHostPtr(readGuestU32(itemCfgAddr + 0x2ccu));
    callVoid(0x03a7ad10u, progPtr, drawCtx, 1u);
    callVoid(0x03aaa450u, renderer, drawCtx, renderItem, progPtr);
    callVoid(0x03aa8c70u, renderer, drawCtx, renderItem);
}

void addUniformBlockMember(u8* blockObj, u32 type, u32 arrayCount, u32 vecSize, u32 alignBytes) {
    u8* headerPtr = toHostPtr(readU32(blockObj + 0u));
    const u32 memberIdx = readU16(headerPtr + 6u);
    u8* membersArr = toHostPtr(readU32(headerPtr + 0u));
    u8* member = membersArr + memberIdx * 0xcu;

    writeU8(member + 8u, static_cast<u8>(type));
    writeU32(member + 0u, arrayCount);

    u32 elemWords = 0u;
    u32 align = 0u;
    if (type == 0x11u) {
        elemWords = vecSize >> 2;
        align = (alignBytes >> 2) << 2;
        writeU16(member + 6u, static_cast<u16>(elemWords));
    } else if (arrayCount == 1u) {
        const u32 typeByte = readU8(member + 8u);
        const u32 tableAddr = 0x10362a70u + typeByte * 4u;
        elemWords = readGuestU8(tableAddr + 0u);
        align = readGuestU8(tableAddr + 1u) << 2;
        writeU16(member + 6u, static_cast<u16>(elemWords));
    } else {
        const u32 vtblAddr = readU32(blockObj + 0x28u);
        elemWords =
            callU32(readGuestU32(vtblAddr + 0x1cu), blockObj, readU8(member + 8u)) & 0xffffu;
        writeU16(member + 6u, static_cast<u16>(elemWords));
        align = readU16(member + 6u) << 2;
    }

    u32 curOff = (readU32(blockObj + 8u) + align - 1u) & ~(align - 1u);
    writeU32(blockObj + 8u, curOff);
    writeU16(member + 4u, static_cast<u16>(curOff));

    curOff += (readU16(member + 6u) << 2) * readU32(member + 0u);
    writeU32(blockObj + 8u, curOff);

    // The virtual function above may have replaced the header.
    headerPtr = toHostPtr(readU32(blockObj + 0u));
    const u16 nextIdx = static_cast<u16>(readU16(headerPtr + 6u) + 1u);
    writeU16(headerPtr + 6u, nextIdx);

    if (nextIdx == static_cast<u16>(readU16(headerPtr + 4u))) {
        curOff = (curOff + 0x1fu) & 0xffffffe0u;
        writeU32(blockObj + 8u, curOff);
    }

    const u32 vtblAddr = readU32(blockObj + 0x28u);
    const u32 a0 = callU32(readGuestU32(vtblAddr + 0x24u), blockObj);
    const u32 a1 = callU32(readGuestU32(vtblAddr + 0x24u), blockObj);
    writeU32(blockObj + 0xcu, (curOff + a0 - 1u) & ~(a1 - 1u));
}

BOTW_EXPORT(0x03b639f4, &initDebugShaderUniformsAndPrograms);
BOTW_EXPORT(0x03b22ecc, &initSkyAtmosphereLut);
BOTW_EXPORT(0x03b63680, &dumpRenderStateInfo);
BOTW_EXPORT(0x03b239c0, &renderSkyAtmospherePass);
BOTW_EXPORT(0x03a9f934, &drawDebugPrimitive);
BOTW_EXPORT(0x03aab048, &setupDebugDrawStateAndRender);
BOTW_EXPORT(0x03a83d34, &addUniformBlockMember);

} // namespace agl
