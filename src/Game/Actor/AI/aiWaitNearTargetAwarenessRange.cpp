// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiWaitNearTargetAwarenessRange.h"
#include "Game/Actor/actorHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

struct NavMeshRequest {
    gptr<void> mPathFinder;
    be<u32> mState;
};

} // namespace

bool WaitNearTargetAwarenessRange::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e1bcu, 0x1048e1b8u, 0x1016f6e4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1016f6d4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1016f6c4u>>(type);
}

bool WaitNearTargetAwarenessRange::init_(sead::Heap* heap) { return true; }

void WaitNearTargetAwarenessRange::leave_() {}

void WaitNearTargetAwarenessRange::loadParams_() {
    getStaticParam(&mAddAwarenessRangeType_s, "AddAwarenessRangeType");
    getStaticParam(&mStartCloseDist_s, "StartCloseDist");
    getStaticParam(&mOutDist_s, "OutDist");
    getStaticParam(&mEndCloseDist_s, "EndCloseDist");
    getStaticParam(&mUseNavMeshRequest_s, "UseNavMeshRequest");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void WaitNearTargetAwarenessRange::enter_(ksys::act::ai::InlineParamPack* params) {
    constexpr uking::actor::RuntimeType kEnemyType{0x104867bcu, 0x104867b8u, 0x1016f794u};
    constexpr u32 kGetTargetDistance = 0x02967298u;
    constexpr u32 kIsFar = 0x02967594u;
    constexpr u32 kChangeToWait = 0x029675f4u;
    constexpr u32 kChangeToMove = 0x0296769cu;
    constexpr u32 kRequestPath = 0x034676b4u;
    constexpr s32 kNavMeshRequest = 0xd20;
    (void)params;
    mCheckTimer = 30.0f;
    mCheckTimerStep = -1.0f;
    mCheckTime = 30.0f;
    const f32 distance = botw::abi::call<f32>(kGetTargetDistance, this);
    if (botw::abi::call<u32>(kIsFar, this, distance) != 0u) {
        if (!detail::readBool(*mUseNavMeshRequest_s)) {
            botw::abi::call<void>(kChangeToMove, this);
            return;
        }
        const auto* enemy = uking::actor::dynamicCast<void, kEnemyType>(detail::ptrOf(mActor));
        auto* request =
            enemy != nullptr ? detail::readPtr<NavMeshRequest>(enemy, kNavMeshRequest) : nullptr;
        if (request != nullptr && detail::ptrOf(request->mPathFinder) != nullptr) {
            botw::abi::call<void>(kRequestPath, detail::ptrOf(request->mPathFinder),
                                  detail::ptrOf(mTargetPos_d));
            request->mState = 0;
        }
    }
    botw::abi::call<void>(kChangeToWait, this);
}

BOTW_EXPORT(0x0296885c, &WaitNearTargetAwarenessRange::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0296723c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02967290, &WaitNearTargetAwarenessRange::init_);
BOTW_EXPORT(0x02967d9c, &WaitNearTargetAwarenessRange::leave_);
BOTW_EXPORT(0x02967da0, &WaitNearTargetAwarenessRange::loadParams_);
BOTW_EXPORT(0x02967744, &WaitNearTargetAwarenessRange::enter_);

} // namespace uking::ai
