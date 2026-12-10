#include "Game/Actor/AI/aiGuardianBezierRailMove.h"
#include "Game/Actor/AI/aiActorView.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

void enter_RailMoveWithClose(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params);

bool GuardianBezierRailMove::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x0284bc70u, this, heap);
}

void GuardianBezierRailMove::enter_(ksys::act::ai::InlineParamPack* params) {
    enter_RailMoveWithClose(this, params);
    using Node = sead::RuntimeTypeInfo::TypeNode<0x10486c00u, 0x10486bfcu, 0x10106cb4u>;
    if (auto* actor = dynamicCast<Node>(rawPtr(mActor), 0x0e8u)) {
        auto* view = reinterpret_cast<GuardianActorView*>(actor);
        view->mFlagsE8C = static_cast<u32>(view->mFlagsE8C) | 0x1000u;
    }
}

void GuardianBezierRailMove::leave_() {
    botw::abi::call<void>(0x025117b8u, this);
    using Node = sead::RuntimeTypeInfo::TypeNode<0x10486c00u, 0x10486bfcu, 0x10106cb4u>;
    if (auto* actor = dynamicCast<Node>(rawPtr(mActor), 0x0e8u)) {
        auto* view = reinterpret_cast<GuardianActorView*>(actor);
        view->mFlagsE8C = static_cast<u32>(view->mFlagsE8C) & ~0x1000u;
    }
}

void GuardianBezierRailMove::loadParams_() { botw::abi::call<void>(0x0284bf68u, this); }

BOTW_EXPORT(0x02678ec4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0284bc1cu>);
BOTW_EXPORT(0x02678f18, &GuardianBezierRailMove::init_);
BOTW_EXPORT(0x02678f1c, &GuardianBezierRailMove::enter_);
BOTW_EXPORT(0x02678fb4, &GuardianBezierRailMove::leave_);
BOTW_EXPORT(0x026792c0, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026792fc, &aiPostLeave);

BOTW_EXPORT(0x02678e60, (&constructAiZero<GuardianBezierRailMove, 0x0284bb90u, 0x10106cd8u, 0x0u>));
BOTW_EXPORT(0x02679048, &GuardianBezierRailMove::loadParams_);

} // namespace uking::ai
