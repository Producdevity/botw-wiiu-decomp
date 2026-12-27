// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class CreateEpona : public ksys::act::ai::Action {
  public:
    static CreateEpona* construct(CreateEpona* self, const InitArg* arg);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void loadParams_();

  protected:
    gptr<const be<s32>> mAreaSearchCharacterRadius_s{};
    gptr<const be<f32>> mAreaThreshold_s{};
    gptr<const be<f32>> mAreaSearchRadius_s{};
    gptr<const be<f32>> mCreateStartRate_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(CreateEpona, mAreaSearchCharacterRadius_s, 0x10);
        BOTW_CHECK_OFFSET(CreateEpona, mAreaThreshold_s, 0x14);
        BOTW_CHECK_OFFSET(CreateEpona, mAreaSearchRadius_s, 0x18);
        BOTW_CHECK_OFFSET(CreateEpona, mCreateStartRate_s, 0x1c);
    }
};
BOTW_CHECK_SIZE(CreateEpona, 0x20);

} // namespace uking::action
