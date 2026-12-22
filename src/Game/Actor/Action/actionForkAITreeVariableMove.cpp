// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkAITreeVariableMove.h"

#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

ForkAITreeVariableMove* ForkAITreeVariableMove::construct(ForkAITreeVariableMove* self,
                                                          const InitArg* arg) {
    if (!self) {
        self = static_cast<ForkAITreeVariableMove*>(detail::allocObject(0x70u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0x0c, 0x1000e288u);

    for (s32 off = 0x10; off <= 0x40; off += 4)
        detail::writeField<u32>(self, off, 0u);

    const u32 f_val = detail::readGlobal<u32>(0x1000e194u);
    for (s32 off = 0x44; off <= 0x64; off += 4)
        detail::writeField<u32>(self, off, f_val);

    detail::writeField<u8>(self, 0x6c, 0u);
    detail::writeField<u32>(self, 0x68, 0u);
    detail::writeField<u8>(self, 0x6d, 0u);
    return self;
}

bool ForkAITreeVariableMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10486f9cu, 0x10486f98u, 0x1000e184u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1000e174u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1000e164u>>(type);
}

bool ForkAITreeVariableMove::init_(sead::Heap* heap) { return true; }

void ForkAITreeVariableMove::leave_() {}

void ForkAITreeVariableMove::loadParams_() {
    getStaticParam(&mArrivedRadius_s, "ArrivedRadius");
    getStaticParam(&mTargetSpeed_s, "TargetSpeed");
    getStaticParam(&mRotSlerpRate_s, "RotSlerpRate");
    getStaticParam(&mKeepDistFromGround_s, "KeepDistFromGround");
    getStaticParam(&mIsChangeable_s, "IsChangeable");
    getStaticParam(&mIsSuccessEndOnArrive_s, "IsSuccessEndOnArrive");
    getStaticParam(&mIsKeepDistFromGround_s, "IsKeepDistFromGround");
    getAITreeVariable(&mTargetSpeed_a, "TargetSpeed");
    getAITreeVariable(&mKeepDistFromGround_a, "KeepDistFromGround");
    getAITreeVariable(&mIsArrivedAtDestination_a, "IsArrivedAtDestination");
    getAITreeVariable(&mIsActive_a, "IsActive");
    getAITreeVariable(&mDestinationPos_a, "DestinationPos");
    getAITreeVariable(&mFacePos_a, "FacePos");
}

BOTW_EXPORT(0x0207bfa0, &ForkAITreeVariableMove::construct);
BOTW_EXPORT(0x0207d668, &ForkAITreeVariableMove::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0207c14c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0207d0e8, &ForkAITreeVariableMove::init_);
BOTW_EXPORT(0x0207d724, &ForkAITreeVariableMove::leave_);
BOTW_EXPORT(0x0207d380, &ForkAITreeVariableMove::loadParams_);

} // namespace uking::action
