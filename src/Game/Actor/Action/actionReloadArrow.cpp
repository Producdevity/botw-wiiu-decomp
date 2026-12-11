// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionReloadArrow.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct ReloadArrowActorView {
    BOTW_PAD(0x00, 0x39c);
    gptr<void> mAiParam{};
};
BOTW_CHECK_OFFSET(ReloadArrowActorView, mAiParam, 0x39c);

} // namespace

void ReloadArrow::loadParams_() {
    if (!reinterpret_cast<const ReloadArrowActorView*>(detail::ptrOf(mActor))->mAiParam)
        return;
    getStaticParam(&mRotSpeed_s, "RotSpeed");
    getStaticParam(&mStopSpeedRatio_s, "StopSpeedRatio");
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool ReloadArrow::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a214u, 0x1048a210u, 0x10092414u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10092404u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100923f4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100923e4u>>(type);
}

BOTW_EXPORT(0x02371d30, &ReloadArrow::loadParams_);
BOTW_EXPORT(0x023729c4, &ReloadArrow::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02372ac0, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
