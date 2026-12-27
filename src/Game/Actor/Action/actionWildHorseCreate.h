// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"
#include "container/seadBuffer.h"

namespace uking::action {

class WildHorseCreate : public ksys::act::ai::Action {
  public:
    struct ActorLinkView {
        gptr<void> mgr{};
        be<s32> id{-1};
        u8 flag{};
        u8 pad[3]{};
    };
    BOTW_CHECK_SIZE(ActorLinkView, 0x0c);

    struct CreateRequestView {
        gptr<void> ptr{};
        u8 flag{};
        u8 pad[3]{};
    };
    BOTW_CHECK_SIZE(CreateRequestView, 0x08);

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void loadParams_();

  protected:
    void notifyHorses();

    gptr<const be<s32>> mMinCreateNum_s{};
    gptr<const be<s32>> mMaxCreateNum_s{};
    gptr<const be<s32>> mWildHorseCreateNum_m{};
    sead::Buffer<ActorLinkView> mActorLinks{};
    sead::Buffer<CreateRequestView> mCreateRequests{};
    be<f32> mCreateRadiusSq{};
    be<u32> mState{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(WildHorseCreate, mMinCreateNum_s, 0x10);
        BOTW_CHECK_OFFSET(WildHorseCreate, mMaxCreateNum_s, 0x14);
        BOTW_CHECK_OFFSET(WildHorseCreate, mWildHorseCreateNum_m, 0x18);
        BOTW_CHECK_OFFSET(WildHorseCreate, mActorLinks, 0x1c);
        BOTW_CHECK_OFFSET(WildHorseCreate, mCreateRequests, 0x24);
        BOTW_CHECK_OFFSET(WildHorseCreate, mCreateRadiusSq, 0x2c);
        BOTW_CHECK_OFFSET(WildHorseCreate, mState, 0x30);
    }
};
BOTW_CHECK_SIZE(WildHorseCreate, 0x34);

} // namespace uking::action
