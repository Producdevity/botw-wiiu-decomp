// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ExpandSensorSlowly : public ksys::act::ai::Action {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<s32>> mAtkAttrType_s{};
    gptr<const be<s32>> mAtkType_s{};
    gptr<const be<f32>> mOffLength_s{};
    gptr<const be<f32>> mOnLength_s{};
    gptr<const be<f32>> mAtExpandStep_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ExpandSensorSlowly, mAtkAttrType_s, 0x10);
        BOTW_CHECK_OFFSET(ExpandSensorSlowly, mAtkType_s, 0x14);
        BOTW_CHECK_OFFSET(ExpandSensorSlowly, mOffLength_s, 0x18);
        BOTW_CHECK_OFFSET(ExpandSensorSlowly, mOnLength_s, 0x1c);
        BOTW_CHECK_OFFSET(ExpandSensorSlowly, mAtExpandStep_s, 0x20);
    }
};
BOTW_CHECK_SIZE(ExpandSensorSlowly, 0x24);

} // namespace uking::action
