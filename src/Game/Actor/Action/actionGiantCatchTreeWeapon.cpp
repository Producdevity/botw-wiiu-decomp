// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGiantCatchTreeWeapon.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"
#include "Game/Actor/Action/actorCastView.h"

namespace uking::action {

namespace {

struct GiantTreeActorView {
    BOTW_PAD(0x00, 0xee4);
    gptr<void> mWeaponMgr{};
};
BOTW_CHECK_OFFSET(GiantTreeActorView, mWeaponMgr, 0xee4);

struct GiantHeldWeaponView {
    BOTW_PAD(0x00, 0x70);
    be<u8> mHeldFlag{};
};
BOTW_CHECK_OFFSET(GiantHeldWeaponView, mHeldFlag, 0x70);

} // namespace

void GiantCatchTreeWeapon::leave_() {
    if (auto* giant = dynamicCastActor<GiantTreeActorView, 0x10486b78u, 0x10486b7cu, 0x10064064u>(
            detail::ptrOf(mActor))) {
        auto* weaponMgr = detail::ptrOf(giant->mWeaponMgr);
        void* held = weaponMgr ? detail::vcallAt<void*>(weaponMgr, 0x04, 0x3c) : nullptr;
        auto* guard = reinterpret_cast<be<u32>*>(detail::globalPtr(0x10486b34u));
        auto* typeInfo = reinterpret_cast<be<u32>*>(detail::globalPtr(0x10486b38u));
        if (static_cast<u32>(*guard) == 0) {
            *guard = 1u;
            *typeInfo = 0x10064024u;
        }
        if (held && detail::vcallAt<u32>(held, 0x00, 0x14, typeInfo) != 0) {
            reinterpret_cast<GiantHeldWeaponView*>(held)->mHeldFlag = 0;
        }
    }
    botw::abi::call<void>(0x02135394u, this);
}

void GiantCatchTreeWeapon::loadParams_() {
    botw::abi::call<void>(0x02134becu, this); // base::loadParams_
    getStaticParam(&mCatchPosOffset_s, "CatchPosOffset");
}

bool GiantCatchTreeWeapon::init_(sead::Heap* heap) { return true; }

bool GiantCatchTreeWeapon::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104890f0u, 0x104890f4u, 0x10064014u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487b74u, 0x10487b70u, 0x10064004u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10063ff4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10063fd4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10063fc4u>>(type);
}

void GiantCatchTreeWeapon::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x021341f0u, this, params);
}

BOTW_EXPORT(0x02259c24, &GiantCatchTreeWeapon::enter_);
BOTW_EXPORT(0x0225a0c0, &GiantCatchTreeWeapon::leave_);
BOTW_EXPORT(0x0225a1f4, &GiantCatchTreeWeapon::loadParams_);

BOTW_EXPORT(0x02259c1c, &GiantCatchTreeWeapon::init_);
BOTW_EXPORT(0x0225a5b8, &GiantCatchTreeWeapon::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02259b54,
            &constructActionWithPad<GiantCatchTreeWeapon, 0x100640a8u, 0x0213410cu, 0x54u>);

} // namespace uking::action
