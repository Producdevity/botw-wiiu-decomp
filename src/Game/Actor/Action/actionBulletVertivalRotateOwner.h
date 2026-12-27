// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class BulletVertivalRotateOwner : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    struct SmoothValue {
        be<f32> mValue{};
        be<f32> mPrev{};
        be<f32> mDelta{};
    };
    BOTW_CHECK_SIZE(SmoothValue, 0x0c);

    gptr<const be<f32>> mRotSpeed_s{};
    gptr<const be<f32>> mRotSpdAccRatio_s{};
    gptr<const be<f32>> mOffsetY_s{};
    SmoothValue mRotSpeedSmooth{};
    SmoothValue mDistSmooth{};
    be<f32> mRadius{};
    be<f32> mAngle{};
    s8 mDirSign{};
    u8 mPad3d[3]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(BulletVertivalRotateOwner, mRotSpeed_s, 0x10);
        BOTW_CHECK_OFFSET(BulletVertivalRotateOwner, mRotSpdAccRatio_s, 0x14);
        BOTW_CHECK_OFFSET(BulletVertivalRotateOwner, mOffsetY_s, 0x18);
        BOTW_CHECK_OFFSET(BulletVertivalRotateOwner, mRotSpeedSmooth, 0x1c);
        BOTW_CHECK_OFFSET(BulletVertivalRotateOwner, mDistSmooth, 0x28);
        BOTW_CHECK_OFFSET(BulletVertivalRotateOwner, mRadius, 0x34);
        BOTW_CHECK_OFFSET(BulletVertivalRotateOwner, mAngle, 0x38);
        BOTW_CHECK_OFFSET(BulletVertivalRotateOwner, mDirSign, 0x3c);
    }
};
BOTW_CHECK_SIZE(BulletVertivalRotateOwner, 0x40);

} // namespace uking::action
