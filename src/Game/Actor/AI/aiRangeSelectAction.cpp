// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiRangeSelectAction.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void RangeSelectAction::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mIsSelectEveryFrame_s, "IsSelectEveryFrame");
    getStaticParam(&mIsRangeXZ_s, "IsRangeXZ");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool RangeSelectAction::init_(sead::Heap* heap) { return true; }

void RangeSelectAction::enter_(ksys::act::ai::InlineParamPack* params) {
    vcallSelf<void, 0x114u>(this, params);
}

void RangeSelectAction::leave_() {}

bool RangeSelectAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b248u, 0x1048b244u, 0x1014610cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101460fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101460ecu>>(type);
}

bool RangeSelectAction::isFinished() const { return forwardOrFlagBool<0x01u, 0x2cu>(this); }

bool RangeSelectAction::isFailed() const { return forwardOrFlagBool<0x02u, 0x24u>(this); }

BOTW_EXPORT(0x028508e0, &RangeSelectAction::loadParams_);

BOTW_EXPORT(0x028506b8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0285070c, &RangeSelectAction::init_);
BOTW_EXPORT(0x02850714, &RangeSelectAction::enter_);
BOTW_EXPORT(0x028508dc, &RangeSelectAction::leave_);
BOTW_EXPORT(0x02851014, &RangeSelectAction::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x028510d0, &RangeSelectAction::isFinished);
BOTW_EXPORT(0x02851134, &RangeSelectAction::isFailed);

} // namespace uking::ai
