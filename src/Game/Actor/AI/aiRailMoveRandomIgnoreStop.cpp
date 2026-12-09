// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiRailMoveRandomIgnoreStop.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

bool RailMoveRandomIgnoreStop::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d608u, 0x1048d60cu, 0x101446b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048c368u, 0x1048c36cu, 0x101446a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10486e8cu, 0x10486e90u, 0x10144698u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10144688u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10144678u>>(type);
}

bool RailMoveRandomIgnoreStop::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0284bc70u, this, heap);
}

void RailMoveRandomIgnoreStop::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x0284bc74u, this, params);
}

void RailMoveRandomIgnoreStop::leave_() { botw::abi::tail_call<void>(0x0284bf64u, this); }

void RailMoveRandomIgnoreStop::loadParams_() {
    botw::abi::call<void>(0x0284bf68u, this); // base::loadParams_
    getStaticParam(&mStopRate_s, "StopRate");
}

BOTW_EXPORT(0x02848a9c, &RailMoveRandomIgnoreStop::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0284889c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0284bc1cu>);
BOTW_EXPORT(0x028488f0, &RailMoveRandomIgnoreStop::init_);
BOTW_EXPORT(0x028488f4, &RailMoveRandomIgnoreStop::enter_);
BOTW_EXPORT(0x028488fc, &RailMoveRandomIgnoreStop::leave_);
BOTW_EXPORT(0x02848900, &RailMoveRandomIgnoreStop::loadParams_);

} // namespace uking::ai
