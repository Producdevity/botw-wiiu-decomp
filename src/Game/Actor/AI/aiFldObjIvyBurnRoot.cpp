#include "Game/Actor/AI/aiFldObjIvyBurnRoot.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

struct IvyBurnStateView {
    BOTW_PAD(0x00, 0x04);
    be<s32> mState{};
};
BOTW_CHECK_OFFSET(IvyBurnStateView, mState, 0x04);

} // namespace

void FldObjIvyBurnRoot::calc_() {
    botw::abi::call<void>(0x02b62bc8u, rawPtr(mActor));
    auto* state = virtualCall<IvyBurnStateView*>(rawPtr(mActor), 0xe8u, 134u);
    if (static_cast<s32>(state->mState) == 1) {
        botw::abi::call<void>(0x0339a080u, rawPtr(mActor));
        return;
    }
    if (static_cast<s32>(state->mState) == 4) {
        botw::abi::call<void>(0x0339a250u, rawPtr(mActor));
        return;
    }
    if (botw::abi::call<bool>(0x0339a0d0u, rawPtr(mActor))) {
        state->mState = 1;
        botw::abi::call<void>(0x037970d4u, rawPtr(mActor), 0u);
        return;
    }
    if (botw::abi::call<bool>(0x0339a268u, rawPtr(mActor))) {
        state->mState = 4;
        botw::abi::call<void>(0x037970d4u, rawPtr(mActor), 0u);
    }
}

bool FldObjIvyBurnRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bf9cu, 0x1048bfa0u, 0x100f7314u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f7304u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f72f4u>>(type);
}

BOTW_EXPORT(0x02615774, (&constructAiZero<FldObjIvyBurnRoot, kAiCtor, 0x100f7338u>));
BOTW_EXPORT(0x02615804, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02615864, &FldObjIvyBurnRoot::calc_);
BOTW_EXPORT(0x02615be4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02615c20, &aiPostLeave);
BOTW_EXPORT(0x02615c2c, &FldObjIvyBurnRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
