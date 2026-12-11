#include "Game/Actor/AI/aiActorView.h"
#include "Game/Actor/AI/aiGolemWeakPointRoot.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

void GolemWeakPointRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0296df70u, this, params);
    auto* actor = rawPtr(mActor);
    auto* view = actorView(actor);
    mStartPosX = static_cast<f32>(view->mPosX);
    mStartPosY = static_cast<f32>(view->mPosY);
    mStartPosZ = static_cast<f32>(view->mPosZ);
    botw::abi::call<void>(0x02c1b484u, actor, mField144);
    auto* parent = botw::abi::call<ksys::act::Actor*>(0x0378de50u, mParentLink, 0u, rawPtr(mActor));
    using ActorType = sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x101040bcu>;
    if (auto* target = dynamicCast<ActorType>(parent, 0xe8u)) {
        virtualCall<void>(target, 0xe8u, 138u);
        botw::abi::call<void>(0x037b13acu, rawPtr(mActor));
    }
}

bool GolemWeakPointRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c2c4u, 0x1048c2c8u, 0x101040ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048c2bcu, 0x1048c2c0u, 0x101040acu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1010409cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1010408cu>>(type);
}

void GolemWeakPointRoot::loadParams_() { botw::abi::call<void>(0x0296edc0u, this); }

BOTW_EXPORT(0x02666568, &GolemWeakPointRoot::enter_);
BOTW_EXPORT(0x02667104, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02667140, &aiPostLeave);
BOTW_EXPORT(0x02667150, &GolemWeakPointRoot::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x026669e4, &GolemWeakPointRoot::loadParams_);

} // namespace uking::ai
