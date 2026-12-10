// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SmallDamageBackward : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x7c]{};
    gptr<const be<bool>> mIsReStartASByDamage_s{};
    sead::SafeString mASName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SmallDamageBackward, mIsReStartASByDamage_s, 0x8c);
        BOTW_CHECK_OFFSET(SmallDamageBackward, mASName_s, 0x90);
    }
};
BOTW_CHECK_SIZE(SmallDamageBackward, 0x98);

} // namespace uking::action
