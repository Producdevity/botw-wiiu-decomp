// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionHideHover.h"

namespace uking::action {

bool HideHover::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104893c8u, 0x104893ccu, 0x1006ac70u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1006ac60u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1006ac50u>>(type);
}

bool HideHover::init_(sead::Heap* heap) { return true; }

void HideHover::loadParams_() {
    getStaticParam(&mTimer_s, "Timer");
    getStaticParam(&mEffectName_s, "EffectName");
    getStaticParam(&mIsChangeable_s, "IsChangeable");
    getStaticParam(&mIsKeepLifeGage_s, "IsKeepLifeGage");
}

BOTW_EXPORT(0x0227b1ec, &HideHover::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0227add0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0227ae24, &HideHover::init_);
BOTW_EXPORT(0x0227b044, &HideHover::loadParams_);

} // namespace uking::action
