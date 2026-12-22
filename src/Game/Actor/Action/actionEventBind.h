// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class EventBind : public ksys::act::ai::Action {
  public:
    static EventBind* construct(EventBind* self, const InitArg* arg);
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<void> mEventBindUnit_a{};
    gptr<be<f32>> mRotOffsetX_d{};
    gptr<be<f32>> mRotOffsetY_d{};
    gptr<be<f32>> mRotOffsetZ_d{};
    gptr<be<f32>> mTransOffsetX_d{};
    gptr<be<f32>> mTransOffsetY_d{};
    gptr<be<f32>> mTransOffsetZ_d{};
    gptr<be<bool>> mIsContinueBind_d{};
    sead::SafeString mActorName_d{};
    sead::SafeString mUniqueName_d{};
    sead::SafeString mNodeName_d{};
    u8 mInlineBindUnit[0x74]{};
    gptr<void> mBindUnit{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EventBind, mEventBindUnit_a, 0x10);
        BOTW_CHECK_OFFSET(EventBind, mRotOffsetX_d, 0x14);
        BOTW_CHECK_OFFSET(EventBind, mRotOffsetY_d, 0x18);
        BOTW_CHECK_OFFSET(EventBind, mRotOffsetZ_d, 0x1c);
        BOTW_CHECK_OFFSET(EventBind, mTransOffsetX_d, 0x20);
        BOTW_CHECK_OFFSET(EventBind, mTransOffsetY_d, 0x24);
        BOTW_CHECK_OFFSET(EventBind, mTransOffsetZ_d, 0x28);
        BOTW_CHECK_OFFSET(EventBind, mIsContinueBind_d, 0x2c);
        BOTW_CHECK_OFFSET(EventBind, mActorName_d, 0x30);
        BOTW_CHECK_OFFSET(EventBind, mUniqueName_d, 0x38);
        BOTW_CHECK_OFFSET(EventBind, mNodeName_d, 0x40);
        BOTW_CHECK_OFFSET(EventBind, mInlineBindUnit, 0x48);
        BOTW_CHECK_OFFSET(EventBind, mBindUnit, 0xbc);
    }
};
BOTW_CHECK_SIZE(EventBind, 0xc0);

} // namespace uking::action
