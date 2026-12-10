// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class AnimalFollow : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void loadParams_();
    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x10, 0x58);
    gptr<const be<f32>> mDistanceKept_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(AnimalFollow, mDistanceKept_s, 0x68); }
};
BOTW_CHECK_SIZE(AnimalFollow, 0x6c);

} // namespace uking::action
