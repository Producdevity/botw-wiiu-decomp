#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiLynelNormal.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

LynelNormal* LynelNormal::construct(LynelNormal* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<LynelNormal*>(detail::allocObject(0x300u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x026facccu, self, arg);
    detail::writeField<u32>(self, 0x0c, 0x10122cd8u);
    detail::writeField<u32>(self, 0x2c0, 0u);
    detail::writeField<u32>(self, 0x2c4, 0u);
    detail::writeField<u32>(self, 0x2c8, 0u);

    detail::writeField<u32>(self, 0x2ec, 0x10122be0u);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x2cc));
    detail::writeField<u32>(self, 0x2e0, 0u);
    detail::writeField<u32>(self, 0x2e4, 0u);
    detail::writeField<u32>(self, 0x2dc, 0xffffffffu);
    detail::writeField<u32>(self, 0x2d8, 0xffffffffu);
    detail::writeField<u8>(self, 0x2e8, 0u);
    detail::writeField<u32>(self, 0x2ec, 0x10122c20u);
    detail::writeField<u32>(self, 0x2f4, 0u);

    detail::writeField<u8>(self, 0x2fc, 0u);
    detail::writeField<u32>(self, 0x2f8, 0u);
    return self;
}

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

bool LynelNormal::init_(sead::Heap* heap) {
    constexpr u32 kLandHumEnemyNormalInit = 0x026fb104u;
    if (botw::abi::call<u32>(kLandHumEnemyNormalInit, this, heap) == 0u)
        return false;
    mField2fc = 0;
    mField2f8 = 0;
    return true;
}

BOTW_EXPORT(0x02747204, &LynelNormal::construct);
BOTW_EXPORT(0x02747448, &LynelNormal::calc_);
BOTW_EXPORT(0x027474d8, &LynelNormal::leave_);
BOTW_EXPORT(0x02747c88, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02747cc4, &aiPostLeave);
BOTW_EXPORT(0x027473e8, &LynelNormal::init_);

} // namespace uking::ai
