// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class TeachPlayerInAreaForRefActor : public ksys::act::ai::Action {
  public:
    static TeachPlayerInAreaForRefActor* construct(TeachPlayerInAreaForRefActor* self,
                                                   const InitArg* arg);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<f32>> mNextTimer_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(TeachPlayerInAreaForRefActor, mNextTimer_s, 0x10);
    }
};
BOTW_CHECK_SIZE(TeachPlayerInAreaForRefActor, 0x14);

} // namespace uking::action
