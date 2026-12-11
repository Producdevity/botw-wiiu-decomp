#include "Game/Actor/AI/aiPlayerNavDestinationMove.h"

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

struct NavCharacterView {
    BOTW_PAD(0x00, 0x0c);
    gptr<void> handle{};
    BOTW_PAD(0x10, 0x20);
    be<u32> state{};
    u8 mutex[4]{};
};
BOTW_CHECK_OFFSET(NavCharacterView, handle, 0x0c);
BOTW_CHECK_OFFSET(NavCharacterView, state, 0x30);
BOTW_CHECK_OFFSET(NavCharacterView, mutex, 0x34);

} // namespace

void PlayerNavDestinationMove::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    const f32 y = *rawPtr(mTargetY_d);
    const f32 x = *rawPtr(mTargetX_d);
    const f32 z = *rawPtr(mTargetZ_d);

    botw::GuestLocal<sead::Vector3f> dest;
    dest->x = x;
    dest->y = y;
    dest->z = z;

    void* actor = rawPtr(mActor);
    if (botw::abi::call<u32>(0x02b66eecu, actor, dest.ptr(), 0, -1) != 0) {
        botw::abi::call<void>(0x02d08ffcu, this);
        return;
    }

    auto* nav = virtualCall<NavCharacterView*>(actor, 0xe8u, 44);
    if (nav == nullptr) {
        botw::abi::call<void>(0x02d08ffcu, this);
        return;
    }

    if (rawPtr(nav->handle) == nullptr) {
        void* navMgr = rawPtr(botw::global_at<gptr<void>, 0x1046fe50u>());
        botw::abi::call<void>(0x03478da0u, navMgr, nav);
    }
    botw::abi::call<void>(0x03467dd8u, nav);
    mNavMeshCharacter = nav;
    botw::abi::call<void>(0x030bb668u, nav->mutex);
    nav->state = 0;
    botw::abi::call<void>(0x030bb69cu, nav->mutex);

    if (void* curNav = rawPtr(mNavMeshCharacter))
        botw::abi::call<void>(0x03467784u, curNav, 0.1f);

    botw::abi::call<void>(0x02b3defcu, &mNavMeshCharacter);
    botw::abi::call<void>(0x02d09128u, this);
    botw::abi::call<void>(0x02d091a8u, this);
}

bool PlayerNavDestinationMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490210u, 0x104911b8u, 0x101dfb3cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101dfb2cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101dfb1cu>>(type);
}

void PlayerNavDestinationMove::loadParams_() {
    getDynamicParam(&mTargetX_d, "DestPosX");
    getDynamicParam(&mTargetY_d, "DestPosY");
    getDynamicParam(&mTargetZ_d, "DestPosZ");
    getDynamicParam(&mStickValue_d, "StickValue");
}

BOTW_EXPORT(0x02d08fa0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02d092d4, &PlayerNavDestinationMove::enter_);
BOTW_EXPORT(0x02d09810, &PlayerNavDestinationMove::loadParams_);
BOTW_EXPORT(0x02d0a01c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02d0a058, &aiPostLeave);
BOTW_EXPORT(0x02d0a064, &PlayerNavDestinationMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
