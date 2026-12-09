// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkGanonBeastAppearHolyWall.h"

namespace uking::action {

bool ForkGanonBeastAppearHolyWall::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488afcu, 0x10488af8u, 0x100530c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100530b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100530a0u>>(type);
}

bool ForkGanonBeastAppearHolyWall::init_(sead::Heap* heap) { return true; }

void ForkGanonBeastAppearHolyWall::enter_(ksys::act::ai::InlineParamPack* params) {}

void ForkGanonBeastAppearHolyWall::leave_() {}

void ForkGanonBeastAppearHolyWall::loadParams_() {
    getStaticParam(&mShowDist_s, "ShowDist");
    getStaticParam(&mAppearDist_s, "AppearDist");
    getStaticParam(&mEffectYOffset_s, "EffectYOffset");
    getStaticParam(&mUiDist_s, "UiDist");
    getStaticParam(&mKeyName_s, "KeyName");
    getStaticParam(&mBasePos_s, "BasePos");
}

BOTW_EXPORT(0x02207fd4, &ForkGanonBeastAppearHolyWall::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x022077c4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02207818, &ForkGanonBeastAppearHolyWall::init_);
BOTW_EXPORT(0x02207820, &ForkGanonBeastAppearHolyWall::enter_);
BOTW_EXPORT(0x02207bbc, &ForkGanonBeastAppearHolyWall::leave_);
BOTW_EXPORT(0x02207bc0, &ForkGanonBeastAppearHolyWall::loadParams_);

} // namespace uking::action
