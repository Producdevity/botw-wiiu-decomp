// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDemoChangeEntityNoHit.h"

namespace uking::action {

void DemoChangeEntityNoHit::loadParams_() {
    getStaticParam(&mSetMotionType_s, "SetMotionType");
    getStaticParam(&mIsNoHit_s, "IsNoHit");
}

BOTW_EXPORT(0x02154e94, &DemoChangeEntityNoHit::loadParams_);

} // namespace uking::action
