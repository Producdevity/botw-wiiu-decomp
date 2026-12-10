// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ExpandSensor : public ksys::act::ai::Action {
  public:
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<s32>> mAtkAttrType_s{};
    gptr<const be<s32>> mAtkType_s{};
    gptr<const be<f32>> mOffLength_s{};
    gptr<const be<f32>> mOnLength_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ExpandSensor, mAtkAttrType_s, 0x10);
        BOTW_CHECK_OFFSET(ExpandSensor, mAtkType_s, 0x14);
        BOTW_CHECK_OFFSET(ExpandSensor, mOffLength_s, 0x18);
        BOTW_CHECK_OFFSET(ExpandSensor, mOnLength_s, 0x1c);
    }
};
BOTW_CHECK_SIZE(ExpandSensor, 0x20);

} // namespace uking::action
