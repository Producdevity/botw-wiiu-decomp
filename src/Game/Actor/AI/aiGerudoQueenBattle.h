// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class GerudoQueenBattle : public ksys::act::ai::Ai {
  public:
    static GerudoQueenBattle* construct(GerudoQueenBattle* self, const InitArg* arg);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void loadParams_();

  protected:
    gptr<const be<f32>> mRetireFrame_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(GerudoQueenBattle, mRetireFrame_s, 0x20); }
};
BOTW_CHECK_SIZE(GerudoQueenBattle, 0x24);

} // namespace uking::ai
