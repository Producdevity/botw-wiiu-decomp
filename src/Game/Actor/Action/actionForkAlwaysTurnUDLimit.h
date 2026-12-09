// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ForkAlwaysTurnUDLimit : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x70]{};
    gptr<const be<f32>> mLimitUD_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(ForkAlwaysTurnUDLimit, mLimitUD_s, 0x80); }
};
BOTW_CHECK_SIZE(ForkAlwaysTurnUDLimit, 0x84);

} // namespace uking::action
