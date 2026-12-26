// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"
#include "Game/Actor/Action/areaActionParams.h"

namespace uking::action {

class SandwichDetectionAreaTagSimple : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mPad10[0xc]{};
    sead::Buffer<AreaActionParam> mAreaParams{};
    u8 mPad24[0x4]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SandwichDetectionAreaTagSimple, mAreaParams, 0x1c);
    }
};
BOTW_CHECK_SIZE(SandwichDetectionAreaTagSimple, 0x28);

} // namespace uking::action
