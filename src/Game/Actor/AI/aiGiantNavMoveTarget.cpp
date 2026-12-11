#include "Game/Actor/AI/aiGiantNavMoveTarget.h"

namespace uking::ai {

namespace {

struct GiantActorVtableView {
    BOTW_PAD(0x0, 0xe8);
    be<u32> mVtable;
};
BOTW_CHECK_OFFSET(GiantActorVtableView, mVtable, 0xe8);

struct GiantNavObjView {
    BOTW_PAD(0x0, 0x198);
    u8 mLock198[0xb0];
    u8 mState248;
};
BOTW_CHECK_OFFSET(GiantNavObjView, mLock198, 0x198);
BOTW_CHECK_OFFSET(GiantNavObjView, mState248, 0x248);

struct GiantNavAgentView {
    BOTW_PAD(0x0, 0x25c);
    be<f32> mBaseSpeed;
    be<f32> mSpeedScale;
};
BOTW_CHECK_OFFSET(GiantNavAgentView, mBaseSpeed, 0x25c);
BOTW_CHECK_OFFSET(GiantNavAgentView, mSpeedScale, 0x260);

struct GiantNavCtrlView {
    gptr<GiantNavAgentView> mAgent;
};

} // namespace

void GiantNavMoveTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    void* nav = botw::abi::call<void*>(0x0295aac0u, static_cast<ksys::act::Actor*>(mActor));
    mNavCtrl = nav;
    if (nav == nullptr) {
        botw::abi::call<void>(0x02654828u, this);
        botw::abi::call<void>(0x030ea2e0u, this);
        return;
    }

#if BOTW_GUEST_LAYOUT
    auto* actor = reinterpret_cast<GiantActorVtableView*>(static_cast<ksys::act::Actor*>(mActor));
    const u32 fn = *botw::guest_to_host<be<u32>>(static_cast<u32>(actor->mVtable) + 0x16cu);
    if (auto* obj = botw::abi::call<GiantNavObjView*>(fn, actor); obj != nullptr) {
        botw::abi::call<void>(0x030bb668u, obj->mLock198);
        const u8 state = obj->mState248;
        const bool shouldReset = (state == 5u || state == 4u);
        botw::abi::call<void>(0x030bb69cu, obj->mLock198);
        if (shouldReset)
            botw::abi::call<void>(0x03467dd8u, obj);
    }
#endif

    auto* ctrl = static_cast<GiantNavCtrlView*>(static_cast<void*>(mNavCtrl));
    if (GiantNavAgentView* agent = ctrl->mAgent; agent != nullptr) {
        const f32 speed =
            static_cast<f32>(agent->mBaseSpeed) * static_cast<f32>(agent->mSpeedScale);
        botw::abi::call<void>(0x03467784u, agent, speed);
    }
    vcallSelf<void, 0x114u>(this);
}

bool GiantNavMoveTarget::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c204u, 0x1048c200u, 0x10100f8cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10100f7cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10100f6cu>>(type);
}

void GiantNavMoveTarget::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mReachTargetArea_s, "ReachTargetArea");
    getStaticParam(&mRepathTime_s, "RepathTime");
    getStaticParam(&mTooFarDist_s, "TooFarDist");
    getStaticParam(&mTargetVMax_s, "TargetVMax");
    getStaticParam(&mTargetVMin_s, "TargetVMin");
    getStaticParam(&mFrontAngle_s, "FrontAngle");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x026546dc, (&constructAiZero<GiantNavMoveTarget, kAiCtor, 0x101010b4u>));
BOTW_EXPORT(0x026547ac, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02654838, &GiantNavMoveTarget::enter_);
BOTW_EXPORT(0x02655eb0, &GiantNavMoveTarget::loadParams_);
BOTW_EXPORT(0x0265671c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02656758, &aiPostLeave);
BOTW_EXPORT(0x02656764, &GiantNavMoveTarget::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
