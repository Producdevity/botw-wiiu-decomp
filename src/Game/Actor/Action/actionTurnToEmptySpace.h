// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class TurnToEmptySpace : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0xb8]{};
    gptr<const be<f32>> mCheckDistance_s{};
    gptr<const be<f32>> mCheckAngOffset_s{};
    gptr<const be<f32>> mCheckShapeRadius_s{};
    gptr<const be<f32>> mCastOffset_s{};
    gptr<const be<f32>> mCheckAngOffsetX_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(TurnToEmptySpace, mCheckDistance_s, 0xc8);
        BOTW_CHECK_OFFSET(TurnToEmptySpace, mCheckAngOffset_s, 0xcc);
        BOTW_CHECK_OFFSET(TurnToEmptySpace, mCheckShapeRadius_s, 0xd0);
        BOTW_CHECK_OFFSET(TurnToEmptySpace, mCastOffset_s, 0xd4);
        BOTW_CHECK_OFFSET(TurnToEmptySpace, mCheckAngOffsetX_s, 0xd8);
    }
};
BOTW_CHECK_SIZE(TurnToEmptySpace, 0xdc);

} // namespace uking::action
