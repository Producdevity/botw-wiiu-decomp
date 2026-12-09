// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class KorokFlowerRoot : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<bool>> mIsNoAppearEffect_m{};
    gptr<const be<bool>> mIsLastKorokFlower_m{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(KorokFlowerRoot, mIsNoAppearEffect_m, 0x20);
        BOTW_CHECK_OFFSET(KorokFlowerRoot, mIsLastKorokFlower_m, 0x24);
    }
};
BOTW_CHECK_SIZE(KorokFlowerRoot, 0x28);

} // namespace uking::ai
