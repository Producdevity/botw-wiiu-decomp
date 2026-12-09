// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class RemoteBomb : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<f32>> mWindRatio_s{};
    sead::SafeString mXLinkKey_s{};
    gptr<be<bool>> mIsIgniteCarriedBomb_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(RemoteBomb, mWindRatio_s, 0x20);
        BOTW_CHECK_OFFSET(RemoteBomb, mXLinkKey_s, 0x24);
        BOTW_CHECK_OFFSET(RemoteBomb, mIsIgniteCarriedBomb_a, 0x2c);
    }
};
BOTW_CHECK_SIZE(RemoteBomb, 0x30);

} // namespace uking::ai
