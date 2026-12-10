// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class DragonPlayASForDemo : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    void loadParams_();
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x10, 0x68);
    gptr<const sead::Vector3f> mPosition_s{};
    gptr<const sead::Vector3f> mRotate_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(DragonPlayASForDemo, mPosition_s, 0x78);
        BOTW_CHECK_OFFSET(DragonPlayASForDemo, mRotate_s, 0x7c);
    }
};
BOTW_CHECK_SIZE(DragonPlayASForDemo, 0x80);

} // namespace uking::action
