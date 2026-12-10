#include "Game/Actor/AI/aiBasicStatusRoot.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

void BasicStatusRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    if (botw::abi::call<u32>(0x0339a280u, rawPtr(mActor)) != 0u) {
        botw::abi::call<void>(0x03271444u, this);
        return;
    }
    if (static_cast<s32>(rawPtr(actorState(rawPtr(mActor))->mRootAi)->mStatus) == 3) {
        botw::abi::call<void>(0x03271454u, this);
    } else {
        botw::abi::call<void>(0x03271464u, this);
    }
}

bool BasicStatusRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490158u, 0x1049294cu, 0x1029c6bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1029c6acu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1029c69cu>>(type);
}

BOTW_EXPORT(0x032713d8, (&constructAiZero<BasicStatusRoot, kAiCtor, 0x1029c72cu>));
BOTW_EXPORT(0x03271474, &BasicStatusRoot::enter_);
BOTW_EXPORT(0x032716cc, &aiHandlePendingChildChange);
BOTW_EXPORT(0x03271708, &aiPostLeave);
BOTW_EXPORT(0x03271714, &BasicStatusRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x032717d0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);

} // namespace uking::ai
