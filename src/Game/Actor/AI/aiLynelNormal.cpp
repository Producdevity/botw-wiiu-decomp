#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiLynelNormal.h"

namespace uking::ai {

void LynelNormal::calc_() {
    auto* flags = rawPtr(mField2c4);
    if (mField2fc != 0u)
        *flags = static_cast<u32>(*flags) | 0x10u;
    else
        *flags = static_cast<u32>(*flags) & ~0x10u;
    *rawPtr(mField2c0) = mField2f8;
    botw::abi::call<void>(0x026fb10cu, this);
    mField2fc = 0u;
    mField2f8 = 0u;
}

void LynelNormal::leave_() { botw::abi::call<void>(0x026fb110u, this); }

BOTW_EXPORT(0x02747448, &LynelNormal::calc_);
BOTW_EXPORT(0x027474d8, &LynelNormal::leave_);
BOTW_EXPORT(0x02747c88, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02747cc4, &aiPostLeave);

} // namespace uking::ai
