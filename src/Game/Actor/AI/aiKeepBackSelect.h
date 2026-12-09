// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class KeepBackSelect : public ksys::act::ai::Ai {
  public:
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

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(KeepBackSelect, mKeepTime_s, 0x20);
        BOTW_CHECK_OFFSET(KeepBackSelect, mBaseAxis_s, 0x24);
        BOTW_CHECK_OFFSET(KeepBackSelect, mBackAngle_s, 0x28);
        BOTW_CHECK_OFFSET(KeepBackSelect, mXZOnly_s, 0x2c);
        BOTW_CHECK_OFFSET(KeepBackSelect, mNodeName_s, 0x30);
        BOTW_CHECK_OFFSET(KeepBackSelect, mLocalOffset_s, 0x38);
    }
};
BOTW_CHECK_SIZE(KeepBackSelect, 0x3c);

} // namespace uking::ai
