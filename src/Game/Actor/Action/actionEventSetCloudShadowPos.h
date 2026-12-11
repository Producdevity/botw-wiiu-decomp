// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class EventSetCloudShadowPos : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<be<f32>> msetPos_x_d{};
    gptr<be<f32>> msetPos_y_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EventSetCloudShadowPos, msetPos_x_d, 0x10);
        BOTW_CHECK_OFFSET(EventSetCloudShadowPos, msetPos_y_d, 0x14);
    }
};
BOTW_CHECK_SIZE(EventSetCloudShadowPos, 0x18);

} // namespace uking::action
