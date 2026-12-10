// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWarpPlayerToAnchor.h"

namespace uking::action {

bool WarpPlayerToAnchor::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048aeb4u, 0x1048aeb8u, 0x100b9230u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487e98u, 0x10487e9cu, 0x100b9220u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b9210u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b9200u>>(type);
}

bool WarpPlayerToAnchor::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0215c3e0u, this, heap);
}
void WarpPlayerToAnchor::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x0215c3e8u, this, params);
}
void WarpPlayerToAnchor::calc_() { botw::abi::tail_call<void>(0x0215c714u, this); }
void WarpPlayerToAnchor::leave_() { botw::abi::tail_call<void>(0x0215c9f0u, this); }

void WarpPlayerToAnchor::loadParams_() {
    botw::abi::call<void>(0x0215c9f4u, this);
    getDynamicParam(&mUniqueName_d, "UniqueName");
    getDynamicParam(&mAnchorName_d, "AnchorName");
}

BOTW_EXPORT(0x024509f0, &WarpPlayerToAnchor::loadParams_);
BOTW_EXPORT(0x024509e0, &WarpPlayerToAnchor::init_);
BOTW_EXPORT(0x024509e4, &WarpPlayerToAnchor::enter_);
BOTW_EXPORT(0x024509e8, &WarpPlayerToAnchor::calc_);
BOTW_EXPORT(0x024509ec, &WarpPlayerToAnchor::leave_);
BOTW_EXPORT(0x0245098c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0215c38cu>);
BOTW_EXPORT(0x024513f8, &WarpPlayerToAnchor::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
