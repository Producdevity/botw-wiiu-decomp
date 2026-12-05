#include "botw/uking/action/ForkAlwaysRotDownGr.h"

struct ActorBody {
    unsigned char unknown_00[0xe8];
    int mFlags_e8;
};

extern "C" void* fn_037966a8(void* actor);

namespace uking {
namespace action {

void ForkAlwaysRotDownGr::leave_() {
    ActorBody* body = static_cast<ActorBody*>(fn_037966a8(mActor));
    if (body)
        body->mFlags_e8 &= ~2;
}

} // namespace action
} // namespace uking
