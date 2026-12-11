#include "Game/Actor/AI/aiActorView.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiNPCArtistRoot.h"

namespace uking::ai {

void NPCArtistRoot::leave_() {
    auto* actor = rawPtr(mActor);
    if (static_cast<u16>(rawPtr(actorView(actor)->mRootAi)->mField16) != 0u) {
        auto* parent = botw::abi::call<ksys::act::Actor*>(0x0378af4cu, actor);
        using ActorType = sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x1012d064u>;
        if (auto* target = dynamicCast<ActorType>(parent, 0xe8u)) {
            botw::abi::call<void>(0x0378b19cu, rawPtr(mActor), 0u);
            botw::abi::call<void>(0x03797a04u, target, 1u, 0u, 0u);
        }
    }
    botw::abi::call<void>(0x027bd778u, this);
}

bool NPCArtistRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cdfcu, 0x1048ce00u, 0x1012d094u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b4f8u, 0x1048b4fcu, 0x1012d054u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1012d044u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1012d034u>>(type);
}

BOTW_EXPORT(0x0278c3c0, &NPCArtistRoot::leave_);
BOTW_EXPORT(0x0278c5e8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0278c624, &aiPostLeave);
BOTW_EXPORT(0x0278c638, &NPCArtistRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
