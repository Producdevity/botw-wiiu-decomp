// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class OpenMap : public ksys::act::ai::Action {
  public:
    bool oneShot_();
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<be<s32>> mScaleLevel_d{};
    gptr<sead::Vector3f> mWorldPos_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(OpenMap, mScaleLevel_d, 0x10);
        BOTW_CHECK_OFFSET(OpenMap, mWorldPos_d, 0x14);
    }
};
BOTW_CHECK_SIZE(OpenMap, 0x18);

} // namespace uking::action
