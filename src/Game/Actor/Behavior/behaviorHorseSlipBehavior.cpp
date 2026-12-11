// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorHorseSlipBehavior.h"

namespace uking::behavior {

HorseSlipBehavior* HorseSlipBehavior::construct(HorseSlipBehavior* self, const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        self = botw::abi::call<HorseSlipBehavior*>(kOperatorNew,
                                                   static_cast<u32>(sizeof(HorseSlipBehavior)));
    if (self) {
        botw::abi::call<void>(kBehaviorCtor, self, arg);
        self->mVtable = gptr<const void>::from_raw(0x102ab1f0u);
        for (s32 i = 0; i < 14; ++i)
            self->mParams[i] = 0u;
        self->mTimerA = 0.0f;
        self->mTimerB = 0.0f;
    }
    return self;
#else
    (void)arg;
    return self;
#endif
}

BOTW_EXPORT(0x032dedd0, &HorseSlipBehavior::construct);

} // namespace uking::behavior
