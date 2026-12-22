// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkAITreeVariableMove.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

namespace {

void copyVec3Words(void* base, s32 offset, const void* src) {
    detail::writeField<u32>(base, offset + 0, detail::readField<u32>(src, 0));
    detail::writeField<u32>(base, offset + 4, detail::readField<u32>(src, 4));
    detail::writeField<u32>(base, offset + 8, detail::readField<u32>(src, 8));
}

} // namespace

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

void ForkAITreeVariableMove::calc_() {
    if (!detail::readBool(*detail::ptrOf(mIsActive_a)))
        return;

    detail::writeField<u8>(this, 0x6d, detail::readField<u8>(this, 0x6c));
    detail::writeField<u8>(this, 0x6c, 0u);

    const f32 sentinel = detail::readGlobal<f32>(0x1000e194u);
    const auto* face_pos = detail::ptrOf(mFacePos_a);
    auto* dest_pos = detail::ptrOf(mDestinationPos_a);

    if (static_cast<f32>(face_pos->x) == sentinel && static_cast<f32>(face_pos->y) == sentinel &&
        static_cast<f32>(face_pos->z) == sentinel) {
        copyVec3Words(this, 0x50, dest_pos);
    } else {
        copyVec3Words(this, 0x50, face_pos);
    }

    botw::abi::call<void>(0x0207c1a0u, this);
    const f32 dist = botw::abi::call<f32>(0x03c6fcc8u, detail::fieldPtr(this, 0x44), dest_pos);
    if (dist > detail::readGlobal<f32>(0x1000e1b8u)) {
        detail::writeField<u8>(this, 0x6c, 1u);
        copyVec3Words(this, 0x44, dest_pos);
    }

    if (botw::abi::call<u32>(0x0207cffcu, this) == 0u) {
        *detail::ptrOf(mIsArrivedAtDestination_a) = false;
    } else {
        *detail::ptrOf(mIsArrivedAtDestination_a) = true;
        if (detail::readBool(*detail::ptrOf(mIsSuccessEndOnArrive_s))) {
            detail::setFinished(this);
        }
    }

    botw::abi::call<void>(0x0207c2d8u, this);
    if (detail::readField<s32>(this, 0x68) == 1) {
        botw::abi::call<void>(0x0207c568u, this);
    }
}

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
BOTW_EXPORT(0x0207d1f0, &ForkAITreeVariableMove::calc_);
BOTW_EXPORT(0x0207d724, &ForkAITreeVariableMove::leave_);
BOTW_EXPORT(0x0207d380, &ForkAITreeVariableMove::loadParams_);

} // namespace uking::action
