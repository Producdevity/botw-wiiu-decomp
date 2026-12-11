// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorSendControlFireMessage.h"

namespace uking::behavior {

SendControlFireMessage* SendControlFireMessage::construct(SendControlFireMessage* self,
                                                          const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        self = botw::abi::call<SendControlFireMessage*>(
            kOperatorNew, static_cast<u32>(sizeof(SendControlFireMessage)));
    if (self) {
        botw::abi::call<void>(kBehaviorCtor, self, arg);
        self->mVtable = gptr<const void>::from_raw(0x101801f0u);
        self->mParam = gptr<void>::from_raw(0u);
        auto* offset = &self->mOffset;
        if (!offset)
            offset = botw::abi::call<sead::Vector3f*>(kOperatorNew, 12u);
        if (offset) {
            offset->x = 0.0f;
            offset->y = 0.0f;
            offset->z = 0.0f;
        }
    }
    return self;
#else
    (void)arg;
    return self;
#endif
}

BOTW_EXPORT(0x029d2b4c, &SendControlFireMessage::construct);

} // namespace uking::behavior
