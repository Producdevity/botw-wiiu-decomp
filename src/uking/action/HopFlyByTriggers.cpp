#include "botw/uking/action/HopFlyByTriggers.h"

extern "C" void* fn_037966a8(void* actor);
extern "C" void fn_02b616bc(void* region, void* body);

namespace uking {
namespace action {

void HopFlyByTriggers::leave_() { fn_02b616bc(mRegion_20, fn_037966a8(mActor)); }

} // namespace action
} // namespace uking
