#include "botw/ksys/act/Actor.h"
#include "botw/uking/ai/HeroSoulGiftRoot.h"

namespace uking {
namespace ai {

void HeroSoulGiftRoot::leave_() {
    ksys::act::ActorSubsystem* subsystem = mActor->mSubsystem_3b0;
    if (subsystem) {
        unsigned short* flags = &subsystem->mFlags_26;
        unsigned value = *flags;
        *flags = value & ~1u;
    }
}

} // namespace ai
} // namespace uking
