// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"
#include "Game/Actor/Action/areaActionParams.h"

namespace uking::action {

class SandwichDetectionAreaTag : public ksys::act::ai::Action {
  public:
    static SandwichDetectionAreaTag* construct(SandwichDetectionAreaTag* self, const InitArg* arg);
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mPad10[0xc]{};
    sead::Buffer<AreaActionParam> mAreaParams{};
    u8 mPad24[0x104]{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(SandwichDetectionAreaTag, mAreaParams, 0x1c); }
};
BOTW_CHECK_SIZE(SandwichDetectionAreaTag, 0x128);

} // namespace uking::action
