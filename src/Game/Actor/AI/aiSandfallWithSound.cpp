#include "Game/Actor/AI/aiSandfallWithSound.h"

namespace uking::ai {

SandfallWithSound* SandfallWithSound::construct(SandfallWithSound* self, const InitArg& arg) {
    self = constructAiZero<SandfallWithSound, kAiCtor, 0x1014c440u>(self, arg);
#if BOTW_GUEST_LAYOUT
    if (self)
        self->mSoundPosition = botw::global_at<sead::Vector3f, 0x10549dd0u>();
#endif
    return self;
}

void SandfallWithSound::leave_() { botw::abi::call<void>(0x0287c028u, this); }

bool SandfallWithSound::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d818u, 0x1048d81cu, 0x1014c3ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1014c3dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1014c3ccu>>(type);
}

BOTW_EXPORT(0x0287baac, &SandfallWithSound::construct);
BOTW_EXPORT(0x0287c14c, &SandfallWithSound::leave_);
BOTW_EXPORT(0x0287c1e0, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0287c21c, &aiPostLeave);
BOTW_EXPORT(0x0287c228, &SandfallWithSound::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
