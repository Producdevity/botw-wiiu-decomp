// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWarpPlayer.h"

namespace uking::action {

bool WarpPlayer::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ae9cu, 0x1048aea0u, 0x100b8df8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487e98u, 0x10487e9cu, 0x100b8de8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b8dd8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b8dc8u>>(type);
}

bool WarpPlayer::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0215c3e0u, this, heap);
}
void WarpPlayer::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x0215c3e8u, this, params);
}
void WarpPlayer::calc_() { botw::abi::tail_call<void>(0x0215c714u, this); }
void WarpPlayer::leave_() { botw::abi::tail_call<void>(0x0215c9f0u, this); }

void WarpPlayer::loadParams_() {
    botw::abi::call<void>(0x0215c9f4u, this);
    getDynamicParam(&mWarpDestMapName_d, "WarpDestMapName");
    getDynamicParam(&mWarpDestPosName_d, "WarpDestPosName");
}

BOTW_EXPORT(0x0244e130, &WarpPlayer::loadParams_);
BOTW_EXPORT(0x0244e120, &WarpPlayer::init_);
BOTW_EXPORT(0x0244e124, &WarpPlayer::enter_);
BOTW_EXPORT(0x0244e128, &WarpPlayer::calc_);
BOTW_EXPORT(0x0244e12c, &WarpPlayer::leave_);
BOTW_EXPORT(0x0244e0cc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0215c38cu>);
BOTW_EXPORT(0x0244e930, &WarpPlayer::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
