#include "Game/Actor/AI/aiStalGiantEnemyReaction.h"
#include "Game/Actor/AI/aiActorView.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

void enter_ForestGiantReaction(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params);

bool StalGiantEnemyReaction::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02622058u, this, heap);
}

void StalGiantEnemyReaction::enter_(ksys::act::ai::InlineParamPack* params) {
    using Node = sead::RuntimeTypeInfo::TypeNode<0x104867bcu, 0x104867b8u, 0x1015de40u>;
    if (auto* actor = dynamicCast<Node>(rawPtr(mActor), 0x0e8u)) {
        auto* view = reinterpret_cast<StalGiantActorView*>(actor);
        view->mFlagsA0C = static_cast<u32>(view->mFlagsA0C) | 2u;
    }
    enter_ForestGiantReaction(this, params);
}

void StalGiantEnemyReaction::leave_() { botw::abi::call<void>(0x02622068u, this); }

void StalGiantEnemyReaction::loadParams_() { botw::abi::call<void>(0x0262206cu, this); }

BOTW_EXPORT(0x028f69c0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02622004u>);
BOTW_EXPORT(0x028f6a14, &StalGiantEnemyReaction::init_);
BOTW_EXPORT(0x028f6a18, &StalGiantEnemyReaction::enter_);
BOTW_EXPORT(0x028f6acc, &StalGiantEnemyReaction::leave_);
BOTW_EXPORT(0x028f6eb4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028f6ef0, &aiPostLeave);

BOTW_EXPORT(0x028f6ad0, &StalGiantEnemyReaction::loadParams_);

} // namespace uking::ai
