// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class DgnObjDLCSpurGearB01 : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x10, 0x18);
    sead::Vector3f mStartPos{};
    BOTW_PAD(0x34, 0x18);
    sead::Vector3f mSavedPos{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(DgnObjDLCSpurGearB01, mStartPos, 0x28);
        BOTW_CHECK_OFFSET(DgnObjDLCSpurGearB01, mSavedPos, 0x4c);
    }
};
BOTW_CHECK_SIZE(DgnObjDLCSpurGearB01, 0x58);

} // namespace uking::action
