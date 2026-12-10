// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class AnchorSummon : public ksys::act::ai::Action {
  public:
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x8]{};
    sead::SafeString mASName_s{};
    sead::SafeString mSummonActor_d{};
    sead::SafeString mSummonActorEquip1_d{};
    sead::SafeString mSummonActorEquip2_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AnchorSummon, mASName_s, 0x18);
        BOTW_CHECK_OFFSET(AnchorSummon, mSummonActor_d, 0x20);
        BOTW_CHECK_OFFSET(AnchorSummon, mSummonActorEquip1_d, 0x28);
        BOTW_CHECK_OFFSET(AnchorSummon, mSummonActorEquip2_d, 0x30);
    }
};
BOTW_CHECK_SIZE(AnchorSummon, 0x38);

} // namespace uking::action
