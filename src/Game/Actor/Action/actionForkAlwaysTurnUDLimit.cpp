// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkAlwaysTurnUDLimit.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void ForkAlwaysTurnUDLimit::loadParams_() {
    botw::abi::call<void>(0x021e70a0u, this); // base::loadParams_
    getStaticParam(&mLimitUD_s, "LimitUD");
}

bool ForkAlwaysTurnUDLimit::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488840u, 0x1048883cu, 0x1004c150u>,
        sead::RuntimeTypeInfo::TypeNode<0x10488804u, 0x10488808u, 0x1004c140u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487e58u, 0x10487e5cu, 0x1004c130u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1004c120u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1004c110u>>(type);
}

bool ForkAlwaysTurnUDLimit::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x021e7090u, this, heap);
}
void ForkAlwaysTurnUDLimit::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x021e7094u, this, params);
}
void ForkAlwaysTurnUDLimit::calc_() { botw::abi::tail_call<void>(0x021e7098u, this); }
void ForkAlwaysTurnUDLimit::leave_() { botw::abi::tail_call<void>(0x021e709cu, this); }

BOTW_EXPORT(0x021e76a8, &ForkAlwaysTurnUDLimit::init_);
BOTW_EXPORT(0x021e76ac, &ForkAlwaysTurnUDLimit::enter_);
BOTW_EXPORT(0x021e76b0, &ForkAlwaysTurnUDLimit::calc_);
BOTW_EXPORT(0x021e76b4, &ForkAlwaysTurnUDLimit::leave_);
BOTW_EXPORT(0x021e76b8, &ForkAlwaysTurnUDLimit::loadParams_);

BOTW_EXPORT(0x021e7654, &ksys::act::ai::ActionBase::destroyBaseDefault<0x021e703cu>);
BOTW_EXPORT(0x021e79a0, &ForkAlwaysTurnUDLimit::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x021e75e8,
            &constructActionWithPad<ForkAlwaysTurnUDLimit, 0x1004c184u, 0x021e6fd0u, 0x70u>);

} // namespace uking::action
