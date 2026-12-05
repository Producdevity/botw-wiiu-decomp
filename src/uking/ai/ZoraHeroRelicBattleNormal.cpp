#include "botw/uking/ai/ZoraHeroRelicBattleNormal.h"

extern "C" void fn_029a7b90(uking::ai::ZoraHeroRelicBattleNormal* ai);

namespace uking {
namespace ai {

bool ZoraHeroRelicBattleNormal::init_(sead::Heap*) {
    mIndex_7c = -1;
    fn_029a7b90(this);
    return true;
}

} // namespace ai
} // namespace uking
