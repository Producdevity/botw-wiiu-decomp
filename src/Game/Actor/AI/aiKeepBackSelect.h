// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class KeepBackSelect : public ksys::act::ai::Ai {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<s32>> mKeepTime_s{};
    gptr<const be<s32>> mBaseAxis_s{};
    gptr<const be<f32>> mBackAngle_s{};
    gptr<const be<bool>> mXZOnly_s{};
    sead::SafeString mNodeName_s{};
    gptr<const sead::Vector3f> mLocalOffset_s{};
    u8 mPad3c[0x20]{};
    be<f32> mKeepTimer{};
    be<s32> mKeepTimeMin{};
    be<s32> mKeepTimeMax{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(KeepBackSelect, mKeepTime_s, 0x20);
        BOTW_CHECK_OFFSET(KeepBackSelect, mBaseAxis_s, 0x24);
        BOTW_CHECK_OFFSET(KeepBackSelect, mBackAngle_s, 0x28);
        BOTW_CHECK_OFFSET(KeepBackSelect, mXZOnly_s, 0x2c);
        BOTW_CHECK_OFFSET(KeepBackSelect, mNodeName_s, 0x30);
        BOTW_CHECK_OFFSET(KeepBackSelect, mLocalOffset_s, 0x38);
        BOTW_CHECK_OFFSET(KeepBackSelect, mKeepTimer, 0x5c);
        BOTW_CHECK_OFFSET(KeepBackSelect, mKeepTimeMin, 0x60);
        BOTW_CHECK_OFFSET(KeepBackSelect, mKeepTimeMax, 0x64);
    }
};
BOTW_CHECK_SIZE(KeepBackSelect, 0x68);

} // namespace uking::ai
