// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEquipedWithScale.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool EquipedWithScale::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048827cu, 0x10488280u, 0x1003b45cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10486efcu, 0x10486f00u, 0x1003b44cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1003b43cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1003b42cu>>(type);
}

namespace {

struct ScaleTargetView {
    BOTW_PAD(0x00, 0x6c);
    be<s32> mScaleMode;
};
BOTW_CHECK_OFFSET(ScaleTargetView, mScaleMode, 0x6c);

} // namespace

void EquipedWithScale::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x03267784u, this, params);
    auto* target = botw::abi::call<ScaleTargetView*>(0x03267614u, this);
    if (target)
        target->mScaleMode = 2;
}

BOTW_EXPORT(0x0219533c, &EquipedWithScale::enter_);
BOTW_EXPORT(0x02195468, &EquipedWithScale::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0219527c, &constructActionWithPad<EquipedWithScale, 0x1003b474u, 0x032676b0u, 0x10u>);

} // namespace uking::action
