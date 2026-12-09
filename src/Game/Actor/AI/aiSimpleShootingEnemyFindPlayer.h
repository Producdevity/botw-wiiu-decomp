// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class SimpleShootingEnemyFindPlayer : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x9c]{};
    gptr<const be<f32>> mShootBaseDist_s{};
    gptr<const be<f32>> mShootDistRatio_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SimpleShootingEnemyFindPlayer, mShootBaseDist_s, 0xbc);
        BOTW_CHECK_OFFSET(SimpleShootingEnemyFindPlayer, mShootDistRatio_s, 0xc0);
    }
};
BOTW_CHECK_SIZE(SimpleShootingEnemyFindPlayer, 0xc4);

} // namespace uking::ai
