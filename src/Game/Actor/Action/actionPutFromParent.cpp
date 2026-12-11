// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionPutFromParent.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct PutActorView {
    BOTW_PAD(0x00, 0xf4);
    gptr<void> mRigidF4{};
    BOTW_PAD(0xf8, 0x108);
    be<f32> mCol0X{};
    BOTW_PAD(0x204, 0x0c);
    be<f32> mCol0Y{};
    BOTW_PAD(0x214, 0x0c);
    be<f32> mCol0Z{};
};
BOTW_CHECK_OFFSET(PutActorView, mRigidF4, 0xf4);
BOTW_CHECK_OFFSET(PutActorView, mCol0X, 0x200);
BOTW_CHECK_OFFSET(PutActorView, mCol0Y, 0x210);
BOTW_CHECK_OFFSET(PutActorView, mCol0Z, 0x220);

struct PutPhysView {
    BOTW_PAD(0x00, 0x34);
    be<f32> mVelX{};
    be<f32> mVelY{};
    be<f32> mVelZ{};
};
BOTW_CHECK_OFFSET(PutPhysView, mVelX, 0x34);
BOTW_CHECK_OFFSET(PutPhysView, mVelZ, 0x3c);

struct PutCompView {
    BOTW_PAD(0x00, 0x9c);
    sead::Vector3f mVec9c{};
};
BOTW_CHECK_OFFSET(PutCompView, mVec9c, 0x9c);

} // namespace

bool PutFromParent::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a190u, 0x1048a194u, 0x10090a90u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10090a70u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10090a60u>>(type);
}

void PutFromParent::loadParams_() {
    getStaticParam(&mTimer_s, "Timer");
    getStaticParam(&mHoldOffXLinkKey_s, "HoldOffXLinkKey");
}

void PutFromParent::leave_() {
    auto* actor = reinterpret_cast<PutActorView*>(detail::ptrOf(mActor));
    botw::abi::call<void>(0x0378b1f0u, actor, 0u);
    botw::abi::call<void>(0x0379884cu, actor, mParentLink);
    botw::abi::call<void>(0x02b74ac8u, actor);
    auto* phys = botw::abi::call<PutPhysView*>(0x037966a8u, actor);
    const f32 zero = detail::readGlobal<f32>(0x10090aa0u);
    if (phys != nullptr) {
        botw::abi::call<void>(0x0344e9e0u, phys, 1u);
        botw::abi::call<void>(0x0344e908u, phys, static_cast<f32>(mSavedParam9c));
        botw::GuestLocal<be<s32>> flag(1);
        botw::abi::call<void>(0x0344a898u, phys, flag.ptr());
        if (static_cast<f32>(phys->mVelX) == zero && static_cast<f32>(phys->mVelZ) == zero) {
            botw::GuestLocal<sead::Vector3f> dir;
            dir->x = static_cast<f32>(actor->mCol0X);
            dir->y = static_cast<f32>(actor->mCol0Y);
            dir->z = static_cast<f32>(actor->mCol0Z);
            botw::abi::call<void>(0x02b63230u, phys, dir.ptr());
        }
    } else if (auto* rigid = detail::ptrOf(actor->mRigidF4)) {
        botw::abi::call<void>(0x0348d10cu, rigid, 1u);
        botw::abi::call<void>(0x0348d05cu, rigid, static_cast<f32>(mSavedParam9c));
        botw::abi::call<void>(0x0348ce64u, rigid, static_cast<f32>(mSavedParamA4));
        botw::abi::call<void>(0x0348cf04u, rigid, static_cast<f32>(mSavedParamA0));
    }
    if (auto* comp = detail::vcallAt<PutCompView*>(actor, 0xe8, 0x324)) {
        comp->mVec9c.y = zero;
        comp->mVec9c.x = zero;
        comp->mVec9c.z = zero;
    }
}

BOTW_EXPORT(0x02369dac, &PutFromParent::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02369aa0, &PutFromParent::leave_);
BOTW_EXPORT(0x02369c1c, &PutFromParent::loadParams_);

} // namespace uking::action
