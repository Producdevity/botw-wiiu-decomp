// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionLynelRodeo.h"

namespace uking::action {

bool LynelRodeo::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489a10u, 0x10489a14u, 0x1007b320u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1007b310u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1007b300u>>(type);
}

bool LynelRodeo::init_(sead::Heap* heap) { return true; }

void LynelRodeo::loadParams_() {
    getStaticParam(&mForwardSpeed_s, "ForwardSpeed");
    getStaticParam(&mSideSpeed_s, "SideSpeed");
    getStaticParam(&mRotSpeed_s, "RotSpeed");
    getStaticParam(&mTurnCheckAngleStep_s, "TurnCheckAngleStep");
}

BOTW_EXPORT(0x022ee954, &LynelRodeo::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x022ee518, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022ee56c, &LynelRodeo::init_);
BOTW_EXPORT(0x022ee7ac, &LynelRodeo::loadParams_);

} // namespace uking::action
