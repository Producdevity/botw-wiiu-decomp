// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiPreyDead.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

struct PreyDeadFlagView {
    BOTW_PAD(0x00, 0x100);
    be<u32> mFlags{};
};
BOTW_CHECK_OFFSET(PreyDeadFlagView, mFlags, 0x100);

} // namespace

bool PreyDead::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d09cu, 0x1048d098u, 0x1013825cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1013824cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1013823cu>>(type);
}

bool PreyDead::init_(sead::Heap* heap) { return true; }

void PreyDead::leave_() {
    if (void* pos = botw::abi::call<void*>(0x037966a8u, rawPtr(mActor)))
        botw::abi::call<void>(0x0344ba78u, pos, &mSavedPos);
    if (auto* flag_obj = virtualCall<PreyDeadFlagView*>(rawPtr(mActor), 0xe8u, 130u))
        flag_obj->mFlags = static_cast<u32>(flag_obj->mFlags) & ~0x200u;
}

void PreyDead::loadParams_() {
    getStaticParam(&mSendRadius_s, "SendRadius");
    getStaticParam(&mIsEmitForceEscapeSignal_s, "IsEmitForceEscapeSignal");
}

BOTW_EXPORT(0x027ee150, &PreyDead::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x027ed638, &PreyDead::init_);
BOTW_EXPORT(0x027edc5c, &PreyDead::leave_);
BOTW_EXPORT(0x027edd0c, &PreyDead::loadParams_);

} // namespace uking::ai
