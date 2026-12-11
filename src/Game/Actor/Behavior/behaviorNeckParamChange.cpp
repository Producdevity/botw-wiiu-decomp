// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorNeckParamChange.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct ActorModelCtrlView {
    BOTW_PAD(0x00, 0x3b4);
    gptr<void> mModelCtrl;
};
BOTW_CHECK_OFFSET(ActorModelCtrlView, mModelCtrl, 0x3b4);
#endif
} // namespace

void NeckParamChange::leave() {
#if BOTW_GUEST_LAYOUT
    const auto* actor =
        reinterpret_cast<const ActorModelCtrlView*>(static_cast<const void*>(mActor));
    void* spine_ctrl = botw::abi::call<void*>(0x03185930u, static_cast<void*>(actor->mModelCtrl));
    botw::abi::call<void>(0x029c7048u, &mSavedParam, spine_ctrl);
#endif
}

BOTW_EXPORT(0x029c70f8, &NeckParamChange::leave);

NeckParamChange* NeckParamChange::construct(NeckParamChange* self, const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        self = botw::abi::call<NeckParamChange*>(kOperatorNew,
                                                 static_cast<u32>(sizeof(NeckParamChange)));
    if (self) {
        botw::abi::call<void>(kBehaviorCtor, self, arg);
        self->mVtable = gptr<const void>::from_raw(0x1017dd28u);
        for (s32 i = 0; i < 10; ++i)
            self->mParams[i] = gptr<const be<f32>>::from_raw(0u);
        for (s32 i = 0; i < 9; ++i)
            self->mSavedValues[i] = 0.0f;
    }
    return self;
#else
    (void)arg;
    return self;
#endif
}

BOTW_EXPORT(0x029c6b2c, &NeckParamChange::construct);

} // namespace uking::behavior
