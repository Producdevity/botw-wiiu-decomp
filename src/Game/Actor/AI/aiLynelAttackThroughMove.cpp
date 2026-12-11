// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiLynelAttackThroughMove.h"

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

using ActorTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x101211a0u>;

struct ActorPosView {
    BOTW_PAD(0x0, 0x204);
    be<f32> posX;
    BOTW_PAD(0x208, 0xc);
    be<f32> posY;
    BOTW_PAD(0x218, 0xc);
    be<f32> posZ;
};
BOTW_CHECK_OFFSET(ActorPosView, posX, 0x204);
BOTW_CHECK_OFFSET(ActorPosView, posY, 0x214);
BOTW_CHECK_OFFSET(ActorPosView, posZ, 0x224);

struct ActorLinkLocal {
    be<u8> acquired{};
    u8 pad0[3]{};
    be<u32> actor{};
    be<u8> flag{};
    u8 pad1[3]{};
};
BOTW_CHECK_SIZE(ActorLinkLocal, 0x0c);

struct ActorLinkData {
    gptr<void> mgr;
    be<s32> handleId;
    be<u8> handleFlag;
    u8 pad9[3];
};
BOTW_CHECK_OFFSET(ActorLinkData, mgr, 0x0);
BOTW_CHECK_OFFSET(ActorLinkData, handleId, 0x4);
BOTW_CHECK_OFFSET(ActorLinkData, handleFlag, 0x8);

} // namespace

void LynelAttackThroughMove::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    auto* actor = reinterpret_cast<ActorPosView*>(rawPtr(mActor));
    void* nav = virtualCall<void*>(actor, 0xe8u, 44);
    if (nav != nullptr) {
        if (auto* link = botw::abi::call<ActorLinkData*>(0x0294e3b8u, actor)) {
            botw::GuestLocal<ActorLinkLocal> ref{};
            ref.ptr()->actor = 0u;
            ref.ptr()->acquired = 0u;
            ref.ptr()->flag = 0u;
            if (static_cast<s32>(link->handleId) != -1) {
                void* lock = botw::abi::call<void*>(0x0378d87cu, rawPtr(link->mgr));
                void* target = botw::abi::call<void*>(0x0378d8dcu, rawPtr(link->mgr),
                                                      static_cast<s32>(link->handleId),
                                                      static_cast<u32>(link->handleFlag));
                if (target != nullptr) {
                    target = dynamicCast<ActorTypeNode>(target, 0xe8u);
                    botw::abi::call<void>(0x031f9dc0u, ref.ptr(), target);
                }
                if (lock != nullptr)
                    botw::abi::call<void>(0x030bb69cu, lock);
            } else {
                botw::abi::call<void>(0x031f9dc0u, ref.ptr(), nullptr);
            }
            if (void* dst = botw::abi::call<void*>(0x030e16f8u, ref.ptr())) {
                botw::abi::call<void>(0x03471444u, nav, dst);
            }
            botw::abi::call<void>(0x031f9d70u, ref.ptr(), 2u);
        }
    }

    const s32 fail_time = static_cast<s32>(*rawPtr(mCliffFailTime_s));
    mCliffTimerMax = fail_time;
    mCliffTimer = fail_time;
    mStartPosX = static_cast<f32>(actor->posX);
    mStartPosY = static_cast<f32>(actor->posY);
    mStartPosZ = static_cast<f32>(actor->posZ);
    botw::abi::call<void>(0x0273a568u, this);
}

bool LynelAttackThroughMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cab8u, 0x1048cab4u, 0x10121190u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10121180u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10121170u>>(type);
}

bool LynelAttackThroughMove::init_(sead::Heap* heap) { return true; }

void LynelAttackThroughMove::loadParams_() {
    getStaticParam(&mSideOffsetDirType_s, "SideOffsetDirType");
    getStaticParam(&mCliffFailTime_s, "CliffFailTime");
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mSideOffset_s, "SideOffset");
    getStaticParam(&mThroughDist_s, "ThroughDist");
    getStaticParam(&mAcceptableRadius_s, "AcceptableRadius");
    getStaticParam(&mFrontAngle_s, "FrontAngle");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x0273bbf4, &LynelAttackThroughMove::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0273a410, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0273a464, &LynelAttackThroughMove::init_);
BOTW_EXPORT(0x0273a6a8, &LynelAttackThroughMove::enter_);
BOTW_EXPORT(0x0273b340, &LynelAttackThroughMove::loadParams_);

} // namespace uking::ai
