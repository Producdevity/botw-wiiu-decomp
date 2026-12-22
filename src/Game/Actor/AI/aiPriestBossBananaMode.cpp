// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiPriestBossBananaMode.h"

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

PriestBossBananaMode* PriestBossBananaMode::construct(PriestBossBananaMode* self,
                                                      const InitArg* arg) {
    if (!self) {
        self = static_cast<PriestBossBananaMode*>(detail::allocObject(0x78u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x027fe7bcu, self, arg);
    const u32 actor_addr = detail::readField<u32>(self, 0x0);
    detail::writeGuestPtr(self, 0xc, 0x1013bcbcu);

    detail::writeField<u32>(self, 0x24, actor_addr + 0x3d4u);
    detail::writeField<u32>(self, 0x28, 0x080000d8u);
    detail::writeField<u8>(self, 0x2c, 0u);
    detail::writeGuestPtr(self, 0x30, 0x1013bbd8u);
    detail::writeGuestPtr(self, 0x30, 0x1013bbf0u);
    detail::writeField<u8>(self, 0x34, 1u);
    detail::writeField<u32>(self, 0x38, 0u);
    detail::writeField<u32>(self, 0x3c, 0u);

    detail::writeField<s32>(self, 0x40, -1);
    detail::writeField<s32>(self, 0x44, -1);
    detail::writeField<u32>(self, 0x48, 0u);
    detail::writeField<u32>(self, 0x4c, 0u);

    self->mHealAmount_s = nullptr;
    self->mTimeUpFrames_s = nullptr;
    self->mReturnFromBananaMode_a = nullptr;

    const f32 c_c18 = botw::global_at<be<f32>, 0x1013bc18u>();
    const f32 c_c1c = botw::global_at<be<f32>, 0x1013bc1cu>();
    self->mTimer5c = c_c18;
    self->mTimer60 = c_c18;
    self->mTimer64 = c_c1c;
    self->mFlags74 = 0u;
    return self;
}

bool PriestBossBananaMode::handleAck_(const ksys::MessageAck& ack) {
    const u32 msg_id = static_cast<u32>(*virtualCall<const be<u32>*>(&ack, 0u, 4u));
    if (msg_id == 0x080000d8u) {
        mFlags74 = static_cast<u16>(mFlags74) | 4u;
        return true;
    }
    return false;
}

void PriestBossBananaMode::loadParams_() {
    botw::abi::call<void>(0x027fea3cu, this); // base::loadParams_
    getStaticParam(&mHealAmount_s, "HealAmount");
    getStaticParam(&mTimeUpFrames_s, "TimeUpFrames");
    getAITreeVariable(&mReturnFromBananaMode_a, "ReturnFromBananaMode");
}

bool PriestBossBananaMode::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x027fea28u, this, heap);
}

bool PriestBossBananaMode::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d2c8u, 0x1048d2ccu, 0x1013bc08u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048d0d8u, 0x1048d0dcu, 0x1013bbb8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1013bba8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1013bb98u>>(type);
}

BOTW_EXPORT(0x0280cf80, &PriestBossBananaMode::construct);
BOTW_EXPORT(0x0280d1a8, &PriestBossBananaMode::init_);
BOTW_EXPORT(0x0280e084, &PriestBossBananaMode::loadParams_);
BOTW_EXPORT(0x0280e120, &PriestBossBananaMode::handleAck_);
BOTW_EXPORT(0x0280e638, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0280e688, &PriestBossBananaMode::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
