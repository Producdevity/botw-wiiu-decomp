// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class EventSetCloudShadowMove : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<be<f32>> msetSpeed_x_d{};
    gptr<be<f32>> msetSpeed_y_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EventSetCloudShadowMove, msetSpeed_x_d, 0x10);
        BOTW_CHECK_OFFSET(EventSetCloudShadowMove, msetSpeed_y_d, 0x14);
    }
};
BOTW_CHECK_SIZE(EventSetCloudShadowMove, 0x18);

} // namespace uking::action
