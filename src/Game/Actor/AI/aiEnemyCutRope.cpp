// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiEnemyCutRope.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

struct CutRopeActorRef {
    be<u8> mFlag0{};
    BOTW_PAD(0x01, 0x03);
    gptr<void> mPtr4{};
    be<u8> mFlag8{};
    BOTW_PAD(0x09, 0x03);
};
BOTW_CHECK_SIZE(CutRopeActorRef, 0x0c);

void resolveTargetActor(CutRopeActorRef* ref, const void* link) {
    const s32 link_id = detail::readField<s32>(link, 0x4);
    if (link_id == -1) {
        botw::abi::call<void>(0x031f9dc0u, ref, nullptr);
        return;
    }

    void* pool = detail::readPtr(link, 0x0);
    void* lock = botw::abi::call<void*>(0x0378d87cu, pool);
    const u8 flag = detail::readField<u8>(link, 0x8);
    void* proc = botw::abi::call<void*>(0x0378d8dcu, pool, link_id, static_cast<u32>(flag));
    if (proc != nullptr) {
        if (detail::readGlobal<u32>(0x10485cd8u) == 0u) {
            detail::writeGlobal<u32>(0x10485cd8u, 1u);
            detail::writeGlobal<u32>(0x10485cdcu, 0x100e955cu);
        }
        if (detail::vcallAt<u32>(proc, 0xe8, 0x0c, detail::globalPtr(0x10485cdcu)) == 0u)
            proc = nullptr;
        botw::abi::call<void>(0x031f9dc0u, ref, proc);
    }
    if (lock != nullptr)
        botw::abi::call<void>(0x030bb69cu, lock);
}

void setDynamicVec3Param(ksys::act::ai::ActionBase* action, sead::Vector3f* vec,
                         const sead::SafeString* key) {
    const ksys::act::ai::GhsPmf setter{0, -1, 0x0259fc30u};
    while (action != nullptr) {
        if (action->mFlags.isOn(ksys::act::ai::ActionBase::Flag_80)) {
            const s32 count = action->vcallGetNumChildren();
            for (s32 i = 0; i < count; ++i) {
                ksys::act::ai::ActionBase* child = action->vcallGetChild(i);
                botw::GuestLocal<ksys::act::ai::GhsPmf> pmf_copy(setter);
                botw::abi::call<void>(0x025a0110u, child, vec, key, pmf_copy.ptr());
            }
            break;
        }
        botw::abi::call<void>(0x0259fc30u, &action->mParams, vec, key);
        if (action->mFlags.isOff(ksys::act::ai::ActionBase::Flag_DynamicParamChild))
            break;
        action = action->vcallGetCurrentChild();
    }
}

} // namespace

bool EnemyCutRope::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bc84u, 0x1048bc80u, 0x100e954cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100e953cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100e952cu>>(type);
}

bool EnemyCutRope::init_(sead::Heap* heap) { return true; }

void EnemyCutRope::calc_() {
    ksys::act::ai::ActionBase* cur_child = vcallGetCurrentChild();
    if (detail::vcallAt<u32>(cur_child, 0x0c, 0x2c) == 0u &&
        detail::vcallAt<u32>(cur_child, 0x0c, 0x24) == 0u) {
        if (detail::vcallAt<u32>(cur_child, 0x0c, 0x34) != 0u) {
            const botw::GuestLocal<sead::SafeString> key_cut(
                sead::SafeString::fromGuestAddr(0x100e95c0u));
            if (botw::abi::call<u32>(0x037b82e8u, this, key_cut.ptr()) != 0u &&
                botw::abi::call<u32>(0x0259e768u, this) != 0u) {
                botw::abi::call<void>(0x0259e924u, this);
            }
        }
    } else {
        const botw::GuestLocal<sead::SafeString> key_cut(
            sead::SafeString::fromGuestAddr(0x100e95c0u));
        if (botw::abi::call<u32>(0x037b82e8u, this, key_cut.ptr()) != 0u) {
            if (botw::abi::call<u32>(0x0259e768u, this) != 0u) {
                botw::abi::call<void>(0x0259e924u, this);
            } else if (detail::vcallAt<u32>(this, 0x0c, 0x2c) == 0u) {
                setFailed();
            } else {
                botw::abi::call<void>(0x0259ec08u, this);
            }
        } else {
            botw::GuestLocal<CutRopeActorRef> target_ref{};
            resolveTargetActor(target_ref.ptr(), detail::ptrOf(mTargetActor_d));
            if (botw::abi::call<u32>(0x0338b1dcu, target_ref.ptr()) != 0u) {
                setFinished();
                botw::abi::call<void>(0x031f9d70u, target_ref.ptr(), 2u);
            } else if (botw::abi::call<u32>(0x0259e768u, this) == 0u) {
                setFailed();
                botw::abi::call<void>(0x031f9d70u, target_ref.ptr(), 2u);
            } else {
                const botw::GuestLocal<sead::SafeString> key_retry(
                    sead::SafeString::fromGuestAddr(0x100e95c8u));
                if (botw::abi::call<u32>(0x037b82e8u, this, key_retry.ptr()) != 0u) {
                    const s32 rem = detail::readField<s32>(this, 0x38);
                    if (rem <= 0) {
                        setFailed();
                        botw::abi::call<void>(0x031f9d70u, target_ref.ptr(), 2u);
                        return;
                    }
                    detail::writeField<s32>(this, 0x38, rem - 1);
                }
                botw::abi::call<void>(0x0259e924u, this);
                botw::abi::call<void>(0x031f9d70u, target_ref.ptr(), 2u);
            }
        }
    }

    botw::GuestLocal<CutRopeActorRef> rope_ref{};
    resolveTargetActor(rope_ref.ptr(), detail::ptrOf(mTargetActor_d));

    const botw::GuestLocal<sead::SafeString> key_cut(sead::SafeString::fromGuestAddr(0x100e95c0u));
    f32 offset_dist = detail::readGlobal<f32>(0x100e9570u);
    if (botw::abi::call<u32>(0x037b82e8u, this, key_cut.ptr()) == 0u &&
        detail::readBool(*detail::ptrOf(mCutFlyAttack_s))) {
        offset_dist = detail::readGlobal<f32>(0x100e9578u);
    }

    botw::GuestLocal<sead::Vector3f> target_pos;
    botw::abi::call<void>(0x0338b2d4u, target_pos.ptr(), rope_ref.ptr(), offset_dist);
    const botw::GuestLocal<sead::SafeString> param_key(
        sead::SafeString::fromGuestAddr(0x100e95d4u));
    setDynamicVec3Param(cur_child, target_pos.ptr(), param_key.ptr());
    botw::abi::call<void>(0x031f9d70u, rope_ref.ptr(), 2u);
}

void EnemyCutRope::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mCutDist_s, "CutDist");
    getStaticParam(&mCutAngle_s, "CutAngle");
    getStaticParam(&mCutFlyAttack_s, "CutFlyAttack");
    getDynamicParam(&mTargetActor_d, "TargetActor");
    getDynamicParam(&mCommanderID_d, "CommanderID");
}

BOTW_EXPORT(0x025a02a4, &EnemyCutRope::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0259e53c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0259e590, &EnemyCutRope::init_);
BOTW_EXPORT(0x0259f0a8, &EnemyCutRope::calc_);
BOTW_EXPORT(0x0259f86c, &EnemyCutRope::loadParams_);

} // namespace uking::ai
