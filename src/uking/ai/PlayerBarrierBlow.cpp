#include "botw/uking/ai/PlayerBarrierBlow.h"

using uking::ai::PlayerBarrierBlow;

extern "C" void fn_02cffeb8(PlayerBarrierBlow* ai, const void* name,
                            ksys::act::ai::InlineParamPack* params) {
    ai->changeChild(name, params);
}
