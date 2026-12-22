// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventMiniGameTimerWrite.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

EventMiniGameTimerWrite* EventMiniGameTimerWrite::construct(EventMiniGameTimerWrite* self,
                                                            const InitArg* arg) {
    if (!self) {
        self = botw::abi::call<EventMiniGameTimerWrite*>(
            0x0308e578u, static_cast<u32>(sizeof(EventMiniGameTimerWrite)));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x0c, 0x1003f078u);
    for (s32 off = 0x10; off <= 0x20; off += 8) {
        detail::writeField<u32>(self, off, 0x10263a00u);
        detail::writeField<u32>(self, off + 4, 0x10263910u);
    }
#if !BOTW_GUEST_LAYOUT
    self->mGameDataIntNameMintues_d.mStringTop = "";
    self->mGameDataIntNameSeconds_d.mStringTop = "";
    self->mGameDataIntNameMiliseconds_d.mStringTop = "";
#endif
    return self;
}

void EventMiniGameTimerWrite::loadParams_() {
    getDynamicParam(&mGameDataIntNameMintues_d, "GameDataIntNameMintues");
    getDynamicParam(&mGameDataIntNameSeconds_d, "GameDataIntNameSeconds");
    getDynamicParam(&mGameDataIntNameMiliseconds_d, "GameDataIntNameMiliseconds");
}

bool EventMiniGameTimerWrite::init_(sead::Heap* heap) { return true; }

bool EventMiniGameTimerWrite::oneShot_() {
    auto* timerMgr = detail::readGlobalPtr<void>(0x1046d6c8u);
    auto* gdMgr = timerMgr ? detail::readGlobalPtr<void>(0x1046d5b0u) : nullptr;
    if (!timerMgr || !gdMgr) {
        detail::setFailed(this);
        mFlags.set(Flag_Changeable);
        return false;
    }

    const s32 ms1 = botw::abi::call<s32>(0x032bd7f4u, timerMgr);
    const s16 minutes = static_cast<s16>((ms1 / 1000) / 60);
    const s32 ms2 = botw::abi::call<s32>(0x032bd7f4u, timerMgr);
    const s16 seconds = static_cast<s16>((ms2 / 1000) % 60);
    const s32 ms3 = botw::abi::call<s32>(0x032bd7f4u, timerMgr);
    const s16 centisec = static_cast<s16>((ms3 % 1000) / 10);

    botw::abi::call<void>(0x0320400cu, gdMgr, static_cast<s32>(minutes),
                          &mGameDataIntNameMintues_d);
    botw::abi::call<void>(0x0320400cu, gdMgr, static_cast<s32>(seconds),
                          &mGameDataIntNameSeconds_d);
    botw::abi::call<void>(0x0320400cu, gdMgr, static_cast<s32>(centisec),
                          &mGameDataIntNameMiliseconds_d);
    return true;
}

bool EventMiniGameTimerWrite::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104883e4u, 0x104883e8u, 0x1003f008u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1003eff8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1003efe8u>>(type);
}

BOTW_EXPORT(0x021a9f64, &EventMiniGameTimerWrite::construct);
BOTW_EXPORT(0x021aa218, &EventMiniGameTimerWrite::loadParams_);

BOTW_EXPORT(0x021aa060, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021aa0b4, &EventMiniGameTimerWrite::oneShot_);
BOTW_EXPORT(0x021aa210, &EventMiniGameTimerWrite::init_);
BOTW_EXPORT(0x021aaa5c, &EventMiniGameTimerWrite::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
