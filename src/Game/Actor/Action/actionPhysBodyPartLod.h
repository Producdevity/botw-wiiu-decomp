// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PhysBodyPartLod : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<s32>> mLodType_s{};
    gptr<const be<f32>> mRemoveDistance_s{};
    gptr<const be<f32>> mRemoveDistanceOffset_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PhysBodyPartLod, mLodType_s, 0x10);
        BOTW_CHECK_OFFSET(PhysBodyPartLod, mRemoveDistance_s, 0x14);
        BOTW_CHECK_OFFSET(PhysBodyPartLod, mRemoveDistanceOffset_s, 0x18);
    }
};
BOTW_CHECK_SIZE(PhysBodyPartLod, 0x1c);

} // namespace uking::action
