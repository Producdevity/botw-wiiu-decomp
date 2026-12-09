// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWillBallParabolaAttack.h"

namespace uking::action {

void WillBallParabolaAttack::loadParams_() {
    getStaticParam(&mMaxSpeed_s, "MaxSpeed");
    getStaticParam(&mMaxHeight_s, "MaxHeight");
    getStaticParam(&mMinMoveXZ_s, "MinMoveXZ");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mGravityScale_s, "GravityScale");
}

bool WillBallParabolaAttack::init_(sead::Heap* heap) { return true; }

bool WillBallParabolaAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b01cu, 0x1048b018u, 0x100bd0a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100bd090u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100bd080u>>(type);
}

BOTW_EXPORT(0x02467bbc, &WillBallParabolaAttack::loadParams_);

BOTW_EXPORT(0x02467690, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x024676e4, &WillBallParabolaAttack::init_);
BOTW_EXPORT(0x02468070, &WillBallParabolaAttack::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
