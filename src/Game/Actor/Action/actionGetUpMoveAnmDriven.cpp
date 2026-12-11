// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGetUpMoveAnmDriven.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct GetUpActorView {
    BOTW_PAD(0x00, 0x394);
    gptr<void> mModel{};
};
BOTW_CHECK_OFFSET(GetUpActorView, mModel, 0x394);

} // namespace

void GetUpMoveAnmDriven::leave_() {
    botw::abi::call<void>(0x02254510u, this);
    auto* actor = reinterpret_cast<GetUpActorView*>(detail::ptrOf(mActor));
    void* model = detail::ptrOf(actor->mModel);
    if (static_cast<u8>(mBoneActive) != 0) {
        mBoneActive = 0;
        botw::abi::call<void>(0x0370ebdcu, model);
    }
}

bool GetUpMoveAnmDriven::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104890a0u, 0x104890a4u, 0x100630d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489094u, 0x10489090u, 0x100630c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048908cu, 0x10489088u, 0x100630b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100630a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10063090u>>(type);
}

bool GetUpMoveAnmDriven::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x022544ccu, this, heap);
}

void GetUpMoveAnmDriven::loadParams_() {
    botw::abi::call<void>(0x02254514u, this);
    getStaticParam(&mTargetBoneName_s, "TargetBoneName");
}

BOTW_EXPORT(0x02257258, &GetUpMoveAnmDriven::leave_);
BOTW_EXPORT(0x022572a4, &GetUpMoveAnmDriven::loadParams_);
BOTW_EXPORT(0x02257008, &GetUpMoveAnmDriven::init_);
BOTW_EXPORT(0x02256fb4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02254478u>);
BOTW_EXPORT(0x022573f0, &GetUpMoveAnmDriven::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
