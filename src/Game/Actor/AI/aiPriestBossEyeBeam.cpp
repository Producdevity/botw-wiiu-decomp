// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiPriestBossEyeBeam.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

using ActorTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x1013d270u>;
using EnemyTypeNode = sead::RuntimeTypeInfo::TypeNode<0x104867bcu, 0x104867b8u, 0x1013d2b0u>;

struct EyeBeamLinkLocal {
    be<u8> acquired{};
    u8 pad0[3]{};
    be<u32> actor{};
    be<u8> flag{};
    u8 pad1[3]{};
};
BOTW_CHECK_SIZE(EyeBeamLinkLocal, 0x0c);

struct EyeBeamLinkData {
    gptr<void> mgr;
    be<s32> handleId;
    be<u8> handleFlag;
    u8 pad9[3];
};
BOTW_CHECK_SIZE(EyeBeamLinkData, 0x0c);

} // namespace

void PriestBossEyeBeam::destroy(PriestBossEyeBeam* self, u32 flags) {
    if (!self)
        return;

#if BOTW_GUEST_LAYOUT
    self->mVtable = gptr<const void>::from_raw(0x1013d4b8u);
#endif

    void* actor = rawPtr(self->mActor);
    if (dynamicCast<EnemyTypeNode>(actor, 0xe8u) != nullptr && actor != nullptr) {
        void* part_mgr = reinterpret_cast<u8*>(actor) + 0xbf0u;
        void* key_ptr = reinterpret_cast<u8*>(self) + 0x54u;
        void* ref_check = botw::abi::call<void*>(0x031271f0u, part_mgr, key_ptr);
        if (botw::abi::call<u32>(0x0378db34u, ref_check) != 0u) {
            botw::GuestLocal<EyeBeamLinkLocal> ref{};
            ref->acquired = 0u;
            ref->actor = 0u;
            ref->flag = 0u;

            auto* link = botw::abi::call<EyeBeamLinkData*>(0x031271f0u, part_mgr, key_ptr);
            if (static_cast<s32>(link->handleId) == -1) {
                botw::abi::call<void>(0x031f9dc0u, ref.ptr(), nullptr);
            } else {
                void* lock = botw::abi::call<void*>(0x0378d87cu, rawPtr(link->mgr));
                void* proc = botw::abi::call<void*>(0x0378d8dcu, rawPtr(link->mgr),
                                                    static_cast<s32>(link->handleId),
                                                    static_cast<u32>(link->handleFlag));
                if (proc != nullptr) {
                    void* target = dynamicCast<ActorTypeNode>(proc, 0xe8u);
                    botw::abi::call<void>(0x031f9dc0u, ref.ptr(), target);
                }
                if (lock != nullptr)
                    botw::abi::call<void>(0x030bb69cu, lock);
            }

            botw::abi::call<void>(0x030e0984u, ref.ptr(), 0u);
            botw::abi::call<void>(0x031f9d70u, ref.ptr(), 2u);
        }
        botw::abi::call<void>(0x03126cb0u, part_mgr, key_ptr);
    }

    botw::abi::call<void>(0x0378da14u, reinterpret_cast<u8*>(self) + 0x48u);
    botw::abi::call<void>(kAiDtor, self, 0u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(ksys::act::ai::ActionBase::kOperatorDelete, self);
}

void PriestBossEyeBeam::loadParams_() {
    getStaticParam(&mAtMinDamage_s, "AtMinDamage");
    getStaticParam(&mAttackPower_s, "AttackPower");
    getStaticParam(&mAttackPowerForPlayer_s, "AttackPowerForPlayer");
    getStaticParam(&mShotReviseAngleXU_s, "ShotReviseAngleXU");
    getStaticParam(&mShotReviseAngleXD_s, "ShotReviseAngleXD");
    getStaticParam(&mShotReviseAngleY_s, "ShotReviseAngleY");
    getStaticParam(&mIsCreateGuardEffect_s, "IsCreateGuardEffect");
    getStaticParam(&mIsChangeable_s, "IsChangeable");
    getStaticParam(&mReflectOffset_s, "ReflectOffset");
    getStaticParam(&mShotOffset_s, "ShotOffset");
}

bool PriestBossEyeBeam::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d334u, 0x1048d330u, 0x1013d260u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1013d250u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1013d240u>>(type);
}

BOTW_EXPORT(0x028154e0, &PriestBossEyeBeam::destroy);
BOTW_EXPORT(0x028162a4, &PriestBossEyeBeam::loadParams_);

BOTW_EXPORT(0x02817514, &PriestBossEyeBeam::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
