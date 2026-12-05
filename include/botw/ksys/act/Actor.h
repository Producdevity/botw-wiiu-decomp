#ifndef BOTW_KSYS_ACT_ACTOR_H
#define BOTW_KSYS_ACT_ACTOR_H

namespace ksys {
namespace act {

struct ActorSubsystem {
    unsigned char unknown_00[0x26];
    unsigned short mFlags_26;
};

// Partial layout: only the fields that unit code reads are named.
class Actor {
  public:
    unsigned char unknown_00[0x3b0];
    ActorSubsystem* mSubsystem_3b0;
    unsigned char unknown_3b4[0x148];
    void* mHandle_4fc;
};

} // namespace act
} // namespace ksys

#endif
