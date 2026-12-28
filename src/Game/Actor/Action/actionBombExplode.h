// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class BombExplode : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    be<f32> mTimer{};
    be<f32> mField14{};
    be<f32> mField18{};
    gptr<const be<s32>> mField1c_s{};
    gptr<const be<s32>> mField20_s{};
    gptr<const be<f32>> mField24_s{};
    gptr<const be<bool>> mField28_s{};
    gptr<void> mAttackBody{};
    be<f32> mMaxRadius{};
    be<f32> mRadius{};
    be<f32> mRadiusSpeed{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(BombExplode, mTimer, 0x10);
        BOTW_CHECK_OFFSET(BombExplode, mField14, 0x14);
        BOTW_CHECK_OFFSET(BombExplode, mField18, 0x18);
        BOTW_CHECK_OFFSET(BombExplode, mField1c_s, 0x1c);
        BOTW_CHECK_OFFSET(BombExplode, mField20_s, 0x20);
        BOTW_CHECK_OFFSET(BombExplode, mField24_s, 0x24);
        BOTW_CHECK_OFFSET(BombExplode, mField28_s, 0x28);
        BOTW_CHECK_OFFSET(BombExplode, mAttackBody, 0x2c);
        BOTW_CHECK_OFFSET(BombExplode, mMaxRadius, 0x30);
        BOTW_CHECK_OFFSET(BombExplode, mRadius, 0x34);
        BOTW_CHECK_OFFSET(BombExplode, mRadiusSpeed, 0x38);
    }
};
BOTW_CHECK_SIZE(BombExplode, 0x3c);

} // namespace uking::action
