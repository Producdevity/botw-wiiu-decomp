#include "Game/Actor/AI/aiChuchuDieSelect.h"

namespace uking::ai {

bool ChuchuDieSelect::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02563de0u, this, heap);
}

void ChuchuDieSelect::leave_() { botw::abi::call<void>(0x02563decu, this); }

void ChuchuDieSelect::loadParams_() { botw::abi::call<void>(0x02563df0u, this); }

BOTW_EXPORT(0x025430e4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02563d8cu>);
BOTW_EXPORT(0x02543138, &ChuchuDieSelect::init_);
BOTW_EXPORT(0x02543144, &ChuchuDieSelect::leave_);
BOTW_EXPORT(0x0254331c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02543358, &aiPostLeave);

BOTW_EXPORT(0x02543080, (&constructAiZero<ChuchuDieSelect, 0x02563d28u, 0x100dab14u, 0x0u>));
BOTW_EXPORT(0x02543148, &ChuchuDieSelect::loadParams_);

} // namespace uking::ai
