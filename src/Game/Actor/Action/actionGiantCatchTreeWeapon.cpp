// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGiantCatchTreeWeapon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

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
BOTW_EXPORT(0x0225a1f4, &GiantCatchTreeWeapon::loadParams_);

BOTW_EXPORT(0x02259c1c, &GiantCatchTreeWeapon::init_);
BOTW_EXPORT(0x0225a5b8, &GiantCatchTreeWeapon::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02259b54,
            &constructActionWithPad<GiantCatchTreeWeapon, 0x100640a8u, 0x0213410cu, 0x54u>);

} // namespace uking::action
