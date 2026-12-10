// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerAnchorMove.h"

namespace uking::action {

bool PlayerAnchorMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fe48u, 0x10490ebcu, 0x101c8348u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048fe44u, 0x10490eb8u, 0x101c8338u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101c8328u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101c82a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101c8290u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101c8280u>>(type);
}

void PlayerAnchorMove::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x02c7f47cu, this, params);
}
void PlayerAnchorMove::calc_() { botw::abi::tail_call<void>(0x02c7fdd0u, this); }
void PlayerAnchorMove::leave_() { botw::abi::tail_call<void>(0x02c81850u, this); }

void PlayerAnchorMove::loadParams_() {
    botw::abi::call<void>(0x02c81090u, this);
    getDynamicParam(&mUniqueName_d, "UniqueName");
    getDynamicParam(&mAnchorName_d, "AnchorName");
}

BOTW_EXPORT(0x02c5fcb4, &PlayerAnchorMove::loadParams_);
BOTW_EXPORT(0x02c5fca8, &PlayerAnchorMove::enter_);
BOTW_EXPORT(0x02c5fcac, &PlayerAnchorMove::calc_);
BOTW_EXPORT(0x02c5fcb0, &PlayerAnchorMove::leave_);
BOTW_EXPORT(0x02c5fc4c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02c607c8, &PlayerAnchorMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
