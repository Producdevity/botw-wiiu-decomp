// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/AI/aiPlayerNormal.h"

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

#include <array>
#include <bit>
#include <type_traits>
#include <utility>

namespace uking::ai {

namespace {

#if BOTW_GUEST_LAYOUT
constexpr u32 kNullCharAddr = 0x10263a00u;
constexpr u32 kBlockMove = 0x04004fd0u;

void initVec3(void* base, u32 offset, f32 x, f32 y, f32 z) {
    fieldAt<be<f32>>(base, offset) = x;
    fieldAt<be<f32>>(base, offset + 4u) = y;
    fieldAt<be<f32>>(base, offset + 8u) = z;
}

void initSub20(void* base, u32 offset, u32 vtable) {
    fieldAt<be<u32>>(base, offset) = 0u;
    fieldAt<be<u32>>(base, offset + 4u) = 0u;
    fieldAt<be<u32>>(base, offset + 8u) = 0u;
    fieldAt<be<u32>>(base, offset + 12u) = 0u;
    fieldAt<be<u32>>(base, offset + 16u) = vtable;
}
#endif

template <typename R, typename... Args>
R vcallOff(const void* obj, u32 vptr_off, u32 fn_off, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    const u32 vtbl = fieldAt<be<u32>>(obj, vptr_off);
    const u32 fn = *botw::guest_to_host<be<u32>>(vtbl + fn_off);
    return botw::abi::call<R>(fn, obj, std::forward<Args>(args)...);
#else
    (void)obj;
    (void)vptr_off;
    (void)fn_off;
    ((void)args, ...);
    if constexpr (!std::is_void_v<R>)
        return R{};
#endif
}

u32 readGuestBits(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u32>(*botw::guest_to_host<const be<u32>>(addr));
#else
    (void)addr;
    return 0u;
#endif
}

u8* readGuestPtr(u32 addr) {
#if BOTW_GUEST_LAYOUT
    const u32 raw = readGuestBits(addr);
    return raw ? botw::guest_to_host<u8>(raw) : nullptr;
#else
    (void)addr;
    return nullptr;
#endif
}

const char* guestCStr(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return botw::guest_to_host<const char>(addr);
#else
    (void)addr;
    return "";
#endif
}

bool safeStringEqual(const sead::SafeString& lhs, const sead::SafeString& rhs) {
#if BOTW_GUEST_LAYOUT
    lhs.callAssureTermination();
    lhs.callAssureTermination();
    const u32 lhs_raw = lhs.mStringTop.raw();
    rhs.callAssureTermination();
    const u32 rhs_raw = rhs.mStringTop.raw();
    if (lhs_raw == rhs_raw)
        return true;
    const u8 nul = *botw::guest_to_host<const u8>(kNullCharAddr);
    const auto* a = botw::guest_to_host<const u8>(lhs_raw);
    const auto* b = botw::guest_to_host<const u8>(rhs_raw);
    for (s32 i = 0; i <= sead::SafeString::kMaxLength; ++i) {
        if (a[i] != b[i])
            return false;
        if (a[i] == nul)
            return true;
    }
    return false;
#else
    return lhs.isEqual(rhs);
#endif
}

void copySafeString(sead::BufferedSafeString& dst, const sead::SafeString& src) {
#if BOTW_GUEST_LAYOUT
    const u32 dst_addr = dst.mStringTop.raw();
    src.callAssureTermination();
    const u32 src_addr = src.mStringTop.raw();
    if (dst_addr == src_addr)
        return;
    src.callAssureTermination();
    const u8 nul = *botw::guest_to_host<const u8>(kNullCharAddr);
    const auto* scan = botw::guest_to_host<const u8>(src_addr);
    s32 len = 0;
    if (*scan != nul) {
        while (true) {
            ++len;
            if (len > sead::SafeString::kMaxLength) {
                len = 0;
                break;
            }
            ++scan;
            if (*scan == nul)
                break;
        }
    }
    const s32 buf_size = static_cast<s32>(dst.mBufferSize);
    if (len >= buf_size)
        len = static_cast<s32>(static_cast<u32>(buf_size) - 1u);
    botw::abi::call<void>(kBlockMove, dst_addr, src_addr, static_cast<u32>(len), 0u);
    *botw::guest_to_host<u8>(dst_addr + static_cast<u32>(len)) = nul;
#else
    dst.assignCopy(src);
#endif
}

void setBitsU32(void* base, u32 offset, u32 clear_mask, u32 set_mask) {
    const u32 val = static_cast<u32>(fieldAt<be<u32>>(base, offset));
    fieldAt<be<u32>>(base, offset) = (val & ~clear_mask) | set_mask;
}

} // namespace

PlayerNormal* PlayerNormal::construct(PlayerNormal* self, const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<PlayerNormal*>(kOperatorNew, 0x158u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(kAiCtor, self, arg);
    self->mVtable = gptr<const void>::from_raw(0x101e115cu);

    initVec3(self, 0x20u, 0.0f, 0.0f, -1.0f);
    initVec3(self, 0x2cu, 0.0f, 0.0f, -1.0f);
    initVec3(self, 0x38u, 0.0f, 0.0f, -1.0f);

    for (u32 off = 0x44u; off <= 0x98u; off += 4u)
        fieldAt<be<u32>>(self, off) = 0u;

    fieldAt<be<u32>>(self, 0xbcu) = 0x101dfe94u;
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x9cu);
    fieldAt<be<u32>>(self, 0xa8u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0xacu) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0xb0u) = 0u;
    fieldAt<be<u32>>(self, 0xb4u) = 0u;
    fieldAt<u8>(self, 0xb8u) = 0u;
    fieldAt<be<u32>>(self, 0xbcu) = 0x101ad020u;
    fieldAt<be<u32>>(self, 0xc0u) = 0x01800004u;
    fieldAt<u8>(self, 0xc4u) = 0u;
    fieldAt<be<u32>>(self, 0xbcu) = 0x101ad3d8u;

    fieldAt<be<u32>>(self, 0xe8u) = 0x101dfe94u;
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0xc8u);
    fieldAt<be<u32>>(self, 0xd4u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0xd8u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0xdcu) = 0u;
    fieldAt<be<u32>>(self, 0xe0u) = 0u;
    fieldAt<u8>(self, 0xe4u) = 0u;
    fieldAt<be<u32>>(self, 0xe8u) = 0x101ad6b8u;
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0xecu);
    fieldAt<sead::Vector3f>(self, 0xf8u) = botw::global_at<sead::Vector3f, 0x10549dd0u>();
    fieldAt<be<u32>>(self, 0x104u) = 0u;

    fieldAt<u8>(self, 0x108u) = 0u;
    fieldAt<u8>(self, 0x109u) = 0u;

    initSub20(self, 0x118u, 0x101e4170u);
    initSub20(self, 0x12cu, 0x101b1c0cu);
    initSub20(self, 0x140u, 0x101b2014u);

    initVec3(self, 0x10cu, 0.0f, 0.0f, -1.0f);
    fieldAt<be<f32>>(self, 0x154u) = -1.0f;
    return self;
#else
    (void)arg;
    return self;
#endif
}

bool PlayerNormal::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490224u, 0x104911bcu, 0x101dfe3cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101dfe2cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101dfdb4u>>(type);
}

bool PlayerNormal::init_(sead::Heap* heap) { return true; }

void PlayerNormal::leave_() {
    ksys::act::Actor* const actor = rawPtr(mActor);
    if (u8* ctrl = vcallOff<u8*>(actor, 0xe8u, 0x3fcu)) {
        vcallOff<void>(ctrl, 0x1cu, 0x64u, reinterpret_cast<u8*>(this) + 0x118u);
        vcallOff<void>(ctrl, 0x1cu, 0x64u, reinterpret_cast<u8*>(this) + 0x12cu);
        vcallOff<void>(ctrl, 0x1cu, 0x64u, reinterpret_cast<u8*>(this) + 0x140u);
    }

    botw::abi::call<void>(0x02c1b4c0u, actor, reinterpret_cast<u8*>(actor) + 0x2318u);
    botw::abi::call<void>(0x0294f828u, actor, reinterpret_cast<u8*>(actor) + 0x232cu);

    if (botw::abi::call<s32>(0x02d33698u, actor) == 0 || fieldAt<u8>(actor, 0x54u) == 3u) {
        return;
    }

    const u32 c_101e0114 = readGuestBits(0x101e0114u);
    const f32 c_101e0118 = std::bit_cast<f32>(readGuestBits(0x101e0118u));

    u8* sub = vcallOff<u8*>(actor, 0xe8u, 0x30cu);
    fieldAt<be<u32>>(sub, 0x114u) = c_101e0114;
    botw::abi::call<void>(0x02d4b72cu, actor, c_101e0118);

    {
        u8* player = reinterpret_cast<u8*>(actor);
        auto* src = botw::abi::call<sead::SafeString*>(0x02d331b4u, player, 0u);
        copySafeString(*reinterpret_cast<sead::BufferedSafeString*>(player + 0x948u), *src);
    }

    u8* const state_mgr = botw::abi::call<u8*>(0x031cb9ecu, readGuestPtr(0x1046d3acu));
    if ((static_cast<u32>(fieldAt<be<u32>>(state_mgr, 0x27cu)) & 0x20000000u) == 0u &&
        (static_cast<u32>(fieldAt<be<u32>>(actor, 0x848u)) & 0x10u) == 0u &&
        vcallOff<s32>(actor, 0xe8u, 0x834u) != 0 && vcallOff<s32>(actor, 0xe8u, 0xbb4u) == 0) {
        botw::abi::call<void>(0x02d9a938u, actor);
    }

    if ((static_cast<u32>(fieldAt<be<u32>>(actor, 0x8dcu)) & 0x20000u) != 0u) {
        u8* player = reinterpret_cast<u8*>(actor);
        auto* other = botw::abi::call<sead::SafeString*>(0x02d331b4u, player, 3u);
        if (safeStringEqual(*reinterpret_cast<const sead::SafeString*>(player + 0x91cu), *other))
            botw::abi::call<void>(0x02d9a348u, actor);
    }

    if ((static_cast<u32>(fieldAt<be<u32>>(state_mgr, 0x278u)) & 1u) == 0u) {
        if (vcallOff<s32>(actor, 0xe8u, 0x63cu) != 0)
            botw::abi::call<void>(0x02d4ad40u, actor, guestCStr(0x101e0f60u), 1u, c_101e0118);
        setBitsU32(actor, 0x8dcu, 0x4u, 0u);
    }

    if (vcallOff<s32>(actor, 0xe8u, 0x59cu) != 0) {
        botw::abi::call<void>(0x02d8b0a8u, actor);
        if ((static_cast<u32>(fieldAt<be<u32>>(state_mgr, 0x27cu)) & 0x20000000u) == 0u) {
            const u32 idx = botw::abi::call<u32>(0x02d8d0e4u, actor);
            if (botw::abi::call<s32>(0x0294d88cu, actor, idx) != 0) {
                const u32 idx2 = botw::abi::call<u32>(0x02d8d0e4u, actor);
                const u32 c_101e011c = readGuestBits(0x101e011cu);
                botw::GuestLocal<std::array<u8, 0x40>> param_buf;
                u8* buf = param_buf.ptr()->data();
                fieldAt<be<u32>>(buf, 0x00u) = 0xffffffffu;
                fieldAt<be<u32>>(buf, 0x04u) = 0u;
                fieldAt<be<u32>>(buf, 0x08u) = c_101e0114;
                fieldAt<be<u32>>(buf, 0x0cu) = c_101e0114;
                fieldAt<be<u32>>(buf, 0x10u) = c_101e0114;
                fieldAt<be<u32>>(buf, 0x14u) = c_101e0114;
                fieldAt<be<u32>>(buf, 0x18u) = c_101e0114;
                fieldAt<be<u32>>(buf, 0x1cu) = c_101e0114;
                botw::abi::call<void>(0x0378dca0u, buf + 0x20u);
                fieldAt<be<u32>>(buf, 0x2cu) = c_101e011c;
                fieldAt<be<u32>>(buf, 0x30u) = c_101e011c;
                fieldAt<be<u32>>(buf, 0x34u) = 0xffffffffu;
                fieldAt<u8>(buf, 0x38u) = 0u;
                fieldAt<be<u32>>(buf, 0x3cu) = 0u;
                fieldAt<be<u32>>(buf, 0x00u) = 5u;
                botw::abi::call<void>(0x0294caa0u, actor, idx2, buf);
                botw::abi::call<void>(0x0378da14u, buf + 0x20u);
            }
        }
    }

    const bool bit_40 = (static_cast<u32>(fieldAt<be<u32>>(state_mgr, 0x27cu)) & 0x40000000u) != 0u;
    if (!bit_40 || fieldAt<u8>(actor, 0x901u) == 0u) {
        if (fieldAt<u8>(actor, 0x901u) != 0u) {
            if (botw::abi::call<s32>(0x02d94010u, actor) != 0 &&
                (static_cast<u32>(fieldAt<be<u32>>(actor, 0x848u)) & 0x10u) == 0u) {
                botw::abi::call<void>(0x02d9a348u, actor);
            }
            if (fieldAt<u8>(actor, 0x903u) != 0u) {
                botw::abi::call<void>(0x02a2c548u, readGuestPtr(0x10463798u), 1u);
            } else if (fieldAt<u8>(actor, 0x902u) != 0u) {
                botw::abi::call<void>(0x02a2c548u, readGuestPtr(0x10463798u), 0u);
            }
        }
        botw::abi::call<void>(0x02d4b3d4u, actor, 1u);
    }

    botw::abi::call<void>(0x02d4b63cu, actor, c_101e0118);
    botw::abi::call<void>(0x02da33b0u, actor);

    if ((static_cast<u32>(fieldAt<be<u32>>(actor, 0x8e0u)) & 0x100u) == 0u) {
        u8* sub_ctrl = reinterpret_cast<u8*>(actor) + 0x1e7cu;
        for (u32 i = 0; i < 12u; ++i)
            vcallOff<void>(sub_ctrl, 0x0cu, 0x6cu, i);
    }

    setBitsU32(actor, 0x840u, 0x8000u, 0u);
    setBitsU32(actor, 0x844u, 0x00800000u, 0u);
    botw::abi::call<void>(0x02a2d570u, readGuestPtr(0x10463798u), actor);
    botw::abi::call<void>(0x02a2d650u, readGuestPtr(0x10463798u), actor);

    if (u8* rb = botw::abi::call<u8*>(0x037966a8u, actor)) {
        if (botw::abi::call<s32>(0x02d82148u, actor) != 0 &&
            (static_cast<u32>(fieldAt<be<u32>>(actor, 0x8dcu)) & 0x80000000u) == 0u) {
            botw::abi::call<void>(0x0344ae90u, rb,
                                  botw::global_ptr_at<const sead::Vector3f, 0x10549dd0u>());
        }
        botw::abi::call<void>(0x0344afc8u, rb,
                              botw::global_ptr_at<const sead::Vector3f, 0x10549dd0u>());
        fieldAt<be<u32>>(this, 0x154u) = static_cast<u32>(fieldAt<be<u32>>(rb, 0x120u));
        fieldAt<be<u32>>(rb, 0x120u) = c_101e0114;
        botw::abi::call<void>(0x03448a5cu, rb, 0u);
    }
}

void PlayerNormal::loadParams_() {
    getStaticParam(&mEquipNoiseValue_s, "EquipNoiseValue");
    getStaticParam(&mAttackNoiseValue_s, "AttackNoiseValue");
    getStaticParam(&mArrowReadyNoiseValue_s, "ArrowReadyNoiseValue");
    getStaticParam(&mParashawlInvalidHeight_s, "ParashawlInvalidHeight");
    getStaticParam(&mParashawlInvalidHeightSurfing_s, "ParashawlInvalidHeightSurfing");
    getStaticParam(&mForceSlipSpeed_s, "ForceSlipSpeed");
    getStaticParam(&mDoForbidTime_s, "DoForbidTime");
    getStaticParam(&mNoRideJumpDiffY_s, "NoRideJumpDiffY");
    getStaticParam(&mDashUpEnableSpeed_s, "DashUpEnableSpeed");
    getStaticParam(&mEnergyPerChargeLv_s, "EnergyPerChargeLv");
    getStaticParam(&mEnergyChargeStart_s, "EnergyChargeStart");
    getStaticParam(&mWallSlipEnableSpeed_s, "WallSlipEnableSpeed");
    getStaticParam(&mCutAddSpeedRate_s, "CutAddSpeedRate");
    getStaticParam(&mCutAddSpeedMax_s, "CutAddSpeedMax");
    getStaticParam(&mCutAddSpeedDec_s, "CutAddSpeedDec");
    getStaticParam(&mHorseCallTime_s, "HorseCallTime");
    getStaticParam(&mSwordSearchAngle_s, "SwordSearchAngle");
    getStaticParam(&mDoClimbForbidTime_s, "DoClimbForbidTime");
    getStaticParam(&mDoClimbForbidAngVel_s, "DoClimbForbidAngVel");
    getStaticParam(&mInWaterTimeForRagdoll_s, "InWaterTimeForRagdoll");
    getStaticParam(&mToFallHeightForJustRush_s, "ToFallHeightForJustRush");
}

BOTW_EXPORT(0x02d0a120, &PlayerNormal::construct);
BOTW_EXPORT(0x02d21930, &PlayerNormal::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02d21b48, &PlayerNormal::init_);
BOTW_EXPORT(0x02d1fecc, &PlayerNormal::leave_);
BOTW_EXPORT(0x02d204ac, &PlayerNormal::loadParams_);

} // namespace uking::ai
