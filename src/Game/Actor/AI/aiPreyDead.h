// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class PreyDead : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<f32>> mSendRadius_s{};
    gptr<const be<bool>> mIsEmitForceEscapeSignal_s{};
    BOTW_PAD(0x28, 0x44);
    sead::Vector3f mSavedPos{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PreyDead, mSendRadius_s, 0x20);
        BOTW_CHECK_OFFSET(PreyDead, mIsEmitForceEscapeSignal_s, 0x24);
        BOTW_CHECK_OFFSET(PreyDead, mSavedPos, 0x6c);
    }
};
BOTW_CHECK_SIZE(PreyDead, 0x78);

} // namespace uking::ai
