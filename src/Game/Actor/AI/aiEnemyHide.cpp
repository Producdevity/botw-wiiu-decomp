#include "Game/Actor/AI/aiEnemyHide.h"
#include "Game/Actor/actorHelpers.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

struct NavActorView {
    BOTW_PAD(0x0, 0x39c);
    gptr<void> mNavMeshChar;
};
BOTW_CHECK_OFFSET(NavActorView, mNavMeshChar, 0x39c);

} // namespace

bool EnemyHide::isChangeable() const { return forwardChildBool<0x34u>(this); }

void EnemyHide::loadParams_() {
    auto* actor = reinterpret_cast<NavActorView*>(rawPtr(mActor));
    if (rawPtr(actor->mNavMeshChar) == nullptr)
        return;
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mTurnStartAng_s, "TurnStartAng");
    getStaticParam(&mRepathTime_s, "RepathTime");
}

bool EnemyHide::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bd04u, 0x1048bd00u, 0x100ebb00u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100ebaf0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ebae0u>>(type);
}

void EnemyHide::enter_(ksys::act::ai::InlineParamPack* params) {
    constexpr u32 kGetNavMeshRequest = 0x0295aac0u;
    constexpr s32 kGetNavMeshCharacter = 0x16c;
    constexpr s32 kCharacterSystem = 0x0c;
    constexpr u32 kNavMeshMgr = 0x1046fe50u;
    constexpr u32 kAddCharacter = 0x03478da0u;
    constexpr u32 kSetSearchRadius = 0x03467784u;
    constexpr f32 kSearchRadius = 0.2f;
    constexpr u32 kChangeToWait = 0x025b3d94u;
    constexpr u32 kFindHidePoints = 0x025b3c64u;
    constexpr u32 kFindResult_Found = 2;
    constexpr u32 kSortHidePoints = 0x025b3dc8u;
    constexpr u32 kChangeToMove = 0x025b3e30u;
    constexpr u32 kEnemyMgr = 0x1046376cu;
    constexpr u32 kAddHidingEnemy = 0x02a1c9f0u;
    (void)params;
    auto* actor = detail::ptrOf(mActor);
    mNavMeshRequest = botw::abi::call<gptr<void>*>(kGetNavMeshRequest, actor);
    auto* character =
        detail::vcallAt<void*>(actor, uking::actor::ActorView::kVtableOffset, kGetNavMeshCharacter);
    if (character == nullptr) {
        botw::abi::call<void>(kChangeToWait, this);
        return;
    }
    if (detail::readPtr(character, kCharacterSystem) == nullptr)
        botw::abi::call<void>(kAddCharacter, detail::readGlobalPtr(kNavMeshMgr), character);
    if (auto* request = detail::ptrOf(mNavMeshRequest)) {
        if (auto* path_finder = detail::ptrOf(*request))
            botw::abi::call<void>(kSetSearchRadius, path_finder, kSearchRadius);
    }
    mHidePoints.clear();
    if (botw::abi::call<u32>(kFindHidePoints, this) == kFindResult_Found &&
        mHidePoints.mCount != 0) {
        botw::abi::call<void>(kSortHidePoints, this);
    }
    botw::abi::call<void>(kChangeToMove, this);
    botw::abi::call<void>(kAddHidingEnemy, detail::readGlobalPtr(kEnemyMgr), detail::ptrOf(mActor));
}

BOTW_EXPORT(0x025b3a88, &EnemyHide::isChangeable);
BOTW_EXPORT(0x025b3ac4, &EnemyHide::loadParams_);
BOTW_EXPORT(0x025b4e9c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x025b4ed8, &aiPostLeave);
BOTW_EXPORT(0x025b4ee4, &EnemyHide::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x025b3e40, &EnemyHide::enter_);

} // namespace uking::ai
