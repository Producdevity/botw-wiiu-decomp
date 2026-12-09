// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class BulletVertivalRotateOwner : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<f32>> mRotSpeed_s{};
    gptr<const be<f32>> mRotSpdAccRatio_s{};
    gptr<const be<f32>> mOffsetY_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(BulletVertivalRotateOwner, mRotSpeed_s, 0x10);
        BOTW_CHECK_OFFSET(BulletVertivalRotateOwner, mRotSpdAccRatio_s, 0x14);
        BOTW_CHECK_OFFSET(BulletVertivalRotateOwner, mOffsetY_s, 0x18);
    }
};
BOTW_CHECK_SIZE(BulletVertivalRotateOwner, 0x1c);

} // namespace uking::action
