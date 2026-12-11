// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionPlayASForDemoWithSword.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"
#include "Game/Actor/Action/actorCastView.h"

namespace uking::action {

namespace {

struct DemoSwordEquipView {
    BOTW_PAD(0x00, 0x0c);
    be<bool> mHold{};
    BOTW_PAD(0x0d, 0x03);
    u8 mSub[0x0c]{};
    be<bool> mSubHold{};
};
BOTW_CHECK_OFFSET(DemoSwordEquipView, mHold, 0x0c);
BOTW_CHECK_OFFSET(DemoSwordEquipView, mSub, 0x10);
BOTW_CHECK_OFFSET(DemoSwordEquipView, mSubHold, 0x1c);

} // namespace

void PlayASForDemoWithSword::leave_() {
    botw::abi::call<void>(0x02358b30u, this);
    auto* actor =
        dynamicCastActor<void, 0x10486330u, 0x10486334u, 0x1008ded0u>(detail::ptrOf(mActor));
    if (!actor) {
        return;
    }
    const bool isHold = (*reinterpret_cast<const u8*>(detail::ptrOf(mIsHold_d)) != 0);
    auto* equip = detail::vcallAt<DemoSwordEquipView*>(actor, 0xe8, 0x314);
    if (isHold) {
        equip->mHold = true;
        auto* equip2 = detail::vcallAt<DemoSwordEquipView*>(actor, 0xe8, 0x314);
        if (botw::abi::call<u32>(0x0378da88u, equip2->mSub) != 0) {
            detail::vcallAt<DemoSwordEquipView*>(actor, 0xe8, 0x314)->mSubHold = true;
        }
    } else {
        equip->mHold = false;
        auto* equip2 = detail::vcallAt<DemoSwordEquipView*>(actor, 0xe8, 0x314);
        if (botw::abi::call<u32>(0x0378da88u, equip2->mSub) != 0) {
            detail::vcallAt<DemoSwordEquipView*>(actor, 0xe8, 0x314)->mSubHold = false;
        }
    }
}

bool PlayASForDemoWithSword::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a08cu, 0x1048a090u, 0x1008dea0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487fccu, 0x10487fd0u, 0x1008de90u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1008de80u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1008de70u>>(type);
}

void PlayASForDemoWithSword::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x02357db4u, this, params);
}

void PlayASForDemoWithSword::loadParams_() {
    botw::abi::call<void>(0x02358bdcu, this);
    getDynamicParam(&mIsHold_d, "IsHold");
}

BOTW_EXPORT(0x0235a7f0, &PlayASForDemoWithSword::loadParams_);
BOTW_EXPORT(0x0235a48c, &PlayASForDemoWithSword::enter_);
BOTW_EXPORT(0x0235a698, &PlayASForDemoWithSword::leave_);
BOTW_EXPORT(0x0235ae00, &PlayASForDemoWithSword::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0235aefc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02357a28u>);

BOTW_EXPORT(0x0235a420,
            &constructActionWithPad<PlayASForDemoWithSword, 0x1008defcu, 0x02357934u, 0x68u>);

} // namespace uking::action
