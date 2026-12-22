// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCTebaApproachPlayer.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

NPCTebaApproachPlayer* NPCTebaApproachPlayer::construct(NPCTebaApproachPlayer* self,
                                                        const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<NPCTebaApproachPlayer*>(0x0308e578u, 0xa0u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    self->mVtable = gptr<const void>::from_raw(0x1008731cu);
    self->mUpdateTargetFrame_s = nullptr;
    self->mPlayerMaxHeight_s = nullptr;
    self->mMaxMoveSpeed_s = nullptr;
    self->mTurnSpeed_s = nullptr;
    self->mTurnRadius_s = nullptr;
    self->mReduceMaxSpeedChasePlayer_s = nullptr;

    detail::writeField<u32>(self, 0x34, 0u);
    botw::abi::call<void>(0x03793f2cu, detail::fieldPtr(self, 0x38));
    detail::writeField<f32>(self, 0x44, 0.0f);
    detail::writeField<f32>(self, 0x48, 0.0f);
    detail::writeField<f32>(self, 0x4c, 0.0f);

    detail::writeField<u32>(self, 0x94, 0x10087014u);
    botw::abi::call<void>(0x0378dca0u, detail::fieldPtr(self, 0x74));
    detail::writeField<u32>(self, 0x80, 0xffffffffu);
    detail::writeField<u32>(self, 0x84, 0xffffffffu);
    detail::writeField<u32>(self, 0x88, 0u);
    detail::writeField<u32>(self, 0x8c, 0u);
    detail::writeField<u8>(self, 0x90, 0u);
    detail::writeField<u32>(self, 0x94, 0x101ad020u);
    detail::writeField<u32>(self, 0x98, 0x01800019u);
    detail::writeField<u8>(self, 0x9c, 0u);
    detail::writeField<u32>(self, 0x94, 0x10087034u);
    return self;
#else
    (void)arg;
    return self;
#endif
}

bool NPCTebaApproachPlayer::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489ea0u, 0x10489e9cu, 0x10087054u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10087004u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10086ff4u>>(type);
}

bool NPCTebaApproachPlayer::init_(sead::Heap* heap) { return true; }

void NPCTebaApproachPlayer::loadParams_() {
    getStaticParam(&mUpdateTargetFrame_s, "UpdateTargetFrame");
    getStaticParam(&mPlayerMaxHeight_s, "PlayerMaxHeight");
    getStaticParam(&mMaxMoveSpeed_s, "MaxMoveSpeed");
    getStaticParam(&mTurnSpeed_s, "TurnSpeed");
    getStaticParam(&mTurnRadius_s, "TurnRadius");
    getStaticParam(&mReduceMaxSpeedChasePlayer_s, "ReduceMaxSpeedChasePlayer");
}

bool NPCTebaApproachPlayer::handleMessage_(const ksys::Message& message) {
    u8 val_1 = detail::readField<u8>(this, 0x90);
    if (val_1 != 0) {
        return false;
    }
    return botw::abi::tail_call<bool>(0x02b343fcu, detail::fieldPtr(this, 0x74), &message);
}

BOTW_EXPORT(0x023306d0, &NPCTebaApproachPlayer::construct);
BOTW_EXPORT(0x02331824, &NPCTebaApproachPlayer::handleMessage_);
BOTW_EXPORT(0x02332294, &NPCTebaApproachPlayer::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02330904, &NPCTebaApproachPlayer::init_);
BOTW_EXPORT(0x02331730, &NPCTebaApproachPlayer::loadParams_);

} // namespace uking::action
