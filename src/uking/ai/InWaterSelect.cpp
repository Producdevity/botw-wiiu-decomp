#include "botw/uking/ai/InWaterSelect.h"

extern "C" void fn_026d83bc(uking::ai::InWaterSelect* ai, ksys::act::ai::InlineParamPack* params);

namespace uking {
namespace ai {

void InWaterSelect::enter_(ksys::act::ai::InlineParamPack* params) { fn_026d83bc(this, params); }

} // namespace ai
} // namespace uking
