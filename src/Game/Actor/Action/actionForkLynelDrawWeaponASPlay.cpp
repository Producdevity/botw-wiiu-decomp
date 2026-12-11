// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkLynelDrawWeaponASPlay.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

namespace {

struct LynelWeaponCtrlView {
    BOTW_PAD(0x00, 0x08);
    u8 mSubObj[4]{};
};
BOTW_CHECK_OFFSET(LynelWeaponCtrlView, mSubObj, 0x08);

} // namespace

void ForkLynelDrawWeaponASPlay::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0221214cu, this, params);
    auto* ctrl = detail::vcallAt<LynelWeaponCtrlView*>(detail::ptrOf(mActor), 0xe8, 0x424);
    if (ctrl != nullptr)
        botw::abi::call<void>(0x032ff5a8u, ctrl->mSubObj, mWeaponParam);
}

bool ForkLynelDrawWeaponASPlay::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488c10u, 0x10488c14u, 0x10055a98u>,
        sead::RuntimeTypeInfo::TypeNode<0x10488c08u, 0x10488c0cu, 0x10055a88u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10055a78u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10055a68u>>(type);
}

bool ForkLynelDrawWeaponASPlay::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02212144u, this, heap);
}
void ForkLynelDrawWeaponASPlay::calc_() { botw::abi::tail_call<void>(0x02212214u, this); }
void ForkLynelDrawWeaponASPlay::leave_() { botw::abi::tail_call<void>(0x02212320u, this); }
void ForkLynelDrawWeaponASPlay::loadParams_() { botw::abi::tail_call<void>(0x02212324u, this); }

BOTW_EXPORT(0x02212854, &ForkLynelDrawWeaponASPlay::init_);
BOTW_EXPORT(0x02212858, &ForkLynelDrawWeaponASPlay::enter_);
BOTW_EXPORT(0x022128ac, &ForkLynelDrawWeaponASPlay::calc_);
BOTW_EXPORT(0x022128b0, &ForkLynelDrawWeaponASPlay::leave_);
BOTW_EXPORT(0x022128b4, &ForkLynelDrawWeaponASPlay::loadParams_);
BOTW_EXPORT(0x02212800, &ksys::act::ai::ActionBase::destroyBaseDefault<0x022120f0u>);
BOTW_EXPORT(0x02212998, &ForkLynelDrawWeaponASPlay::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0221279c,
            &constructActionWithPad<ForkLynelDrawWeaponASPlay, 0x10055ab0u, 0x0221202cu, 0x1cu>);

} // namespace uking::action
