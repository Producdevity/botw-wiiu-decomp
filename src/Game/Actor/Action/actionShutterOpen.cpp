// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionShutterOpen.h"

namespace uking::action {

bool ShutterOpen::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a61cu, 0x1048a620u, 0x1009e71cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x1009e70cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1009e6fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1009e6ecu>>(type);
}

bool ShutterOpen::init_(sead::Heap* heap) { return true; }

void ShutterOpen::leave_() {}

void ShutterOpen::loadParams_() {
    getStaticParam(&mOnLink_s, "OnLink");
    getStaticParam(&mIsPreOpen_s, "IsPreOpen");
    getStaticParam(&mASName_s, "ASName");
    getMapUnitParam(&mMoveAxis_m, "MoveAxis");
    getMapUnitParam(&mMoveDis_m, "MoveDis");
    getMapUnitParam(&mMoveSpeed_m, "MoveSpeed");
}

BOTW_EXPORT(0x023b5ab4, &ShutterOpen::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x023b5bb0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023b538c, &ShutterOpen::init_);
BOTW_EXPORT(0x023b58dc, &ShutterOpen::leave_);
BOTW_EXPORT(0x023b58e0, &ShutterOpen::loadParams_);

} // namespace uking::action
