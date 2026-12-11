// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class EventSetPaletteType : public ksys::act::ai::Action {
  public:
    void calc_();
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<be<s32>> mPaletteType_d{};
    gptr<be<s32>> mChangeFrame_d{};
    gptr<be<s32>> mEndFrame_d{};
    gptr<be<f32>> mSpeed_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EventSetPaletteType, mPaletteType_d, 0x10);
        BOTW_CHECK_OFFSET(EventSetPaletteType, mChangeFrame_d, 0x14);
        BOTW_CHECK_OFFSET(EventSetPaletteType, mEndFrame_d, 0x18);
        BOTW_CHECK_OFFSET(EventSetPaletteType, mSpeed_d, 0x1c);
    }
};
BOTW_CHECK_SIZE(EventSetPaletteType, 0x20);

} // namespace uking::action
