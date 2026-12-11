// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiActorView.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"
#include "Game/Actor/AI/aiYunBoCannon.h"

namespace uking::ai {

void YunBoCannon::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x025124b4u, this, params);
    botw::GuestLocal<sead::SafeString> key(rodataStr<0x10177510u>(""));
    botw::abi::call<void>(0x0398863cu, mFieldD8, rawPtr(actorView(rawPtr(mActor))->mField330),
                          key.ptr());
    mField176 = 0u;
    mField174 = 0u;
    botw::abi::call<void>(0x029a32e8u, this);
    botw::abi::call<void>(0x029a33e4u, this);
}

void YunBoCannon::loadParams_() {
    botw::abi::call<void>(0x02512b40u, this); // uking::ai::BigCannon::loadParams_
    getStaticParam(&mReturnAnchorName_s, "ReturnAnchorName");
    getMapUnitParam(&mCannonSpot_m, "CannonSpot");
    getMapUnitParam(&mActorName_m, "ActorName");
}

bool YunBoCannon::init_(sead::Heap* heap) { return botw::abi::call<bool>(0x02512408u, this, heap); }

void YunBoCannon::leave_() { botw::abi::call<void>(0x02512b38u, this); }

bool YunBoCannon::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e3a8u, 0x1048e3acu, 0x101774f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b61cu, 0x1048b618u, 0x10177490u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10177480u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10177470u>>(type);
}

BOTW_EXPORT(0x029a3414, &YunBoCannon::enter_);
BOTW_EXPORT(0x029a3d8c, &YunBoCannon::loadParams_);

BOTW_EXPORT(0x029a32e4, &YunBoCannon::init_);
BOTW_EXPORT(0x029a3d88, &YunBoCannon::leave_);
BOTW_EXPORT(0x029a43d8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x029a4420, &YunBoCannon::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
