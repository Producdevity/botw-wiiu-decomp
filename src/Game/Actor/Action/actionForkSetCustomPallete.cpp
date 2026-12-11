// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkSetCustomPallete.h"

#include "Game/Actor/Action/actionSkeleton.h"
#include "Game/Actor/Action/worldMgrView.h"

namespace uking::action {

void ForkSetCustomPallete::calc_() {
    auto* mgr = getWorldMgr();
    if (mgr == nullptr)
        return;
    if (void* palette = mgr->getSubMgr(6); palette != nullptr)
        botw::abi::call<void>(0x0364bde8u, palette, static_cast<s32>(*mPalleteType_s));
}

bool ForkSetCustomPallete::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488d94u, 0x10488d98u, 0x10058c64u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10058c54u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10058c44u>>(type);
}

bool ForkSetCustomPallete::init_(sead::Heap* heap) { return true; }

void ForkSetCustomPallete::enter_(ksys::act::ai::InlineParamPack* params) {}

void ForkSetCustomPallete::leave_() {}

void ForkSetCustomPallete::loadParams_() { getStaticParam(&mPalleteType_s, "PalleteType"); }

BOTW_EXPORT(0x0221d554, &ForkSetCustomPallete::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0221d390, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0221d3e4, &ForkSetCustomPallete::init_);
BOTW_EXPORT(0x0221d3ec, &ForkSetCustomPallete::enter_);
BOTW_EXPORT(0x0221d3f0, &ForkSetCustomPallete::calc_);
BOTW_EXPORT(0x0221d430, &ForkSetCustomPallete::leave_);
BOTW_EXPORT(0x0221d434, &ForkSetCustomPallete::loadParams_);

BOTW_EXPORT(0x0221d324, &constructAction<ForkSetCustomPallete, 0x10058c88u>);

} // namespace uking::action
