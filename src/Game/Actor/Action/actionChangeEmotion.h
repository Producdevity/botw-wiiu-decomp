// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ChangeEmotion : public ksys::act::ai::Action {
  public:
    bool oneShot_();
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<be<bool>> mIsOnlyFace_d{};
    sead::SafeString mEmotionType_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ChangeEmotion, mIsOnlyFace_d, 0x10);
        BOTW_CHECK_OFFSET(ChangeEmotion, mEmotionType_d, 0x14);
    }
};
BOTW_CHECK_SIZE(ChangeEmotion, 0x1c);

} // namespace uking::action
