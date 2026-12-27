// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWizzrobeChanceTime.h"

#include <cstring>

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct WizzrobeDamageView {
    BOTW_PAD(0x00, 0x1c);
    gptr<const void> mVtable{};
    BOTW_PAD(0x20, 0x16e);
    be<u16> mFlags18e{};
};
BOTW_CHECK_OFFSET(WizzrobeDamageView, mVtable, 0x1c);
BOTW_CHECK_OFFSET(WizzrobeDamageView, mFlags18e, 0x18e);

} // namespace

bool WizzrobeChanceTime::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b038u, 0x1048b03cu, 0x100bda5cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487928u, 0x10487924u, 0x100bda4cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487920u, 0x1048791cu, 0x100bda3cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100bda2cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100bda1cu>>(type);
}

bool WizzrobeChanceTime::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x022a01c0u, this, heap);
}

void WizzrobeChanceTime::calc_() {
    botw::abi::call<void>(0x022a01fcu, this);
    if (callVirtual<u32>(0x2cu) != 0u || callVirtual<u32>(0x24u) != 0u)
        return;

    auto* dmg1 = botw::abi::call<WizzrobeDamageView*>(0x02b62bc8u, detail::ptrOf(mActor));
    WizzrobeDamageView* dmg2 = nullptr;
    if (dmg1 && ((static_cast<u16>(dmg1->mFlags18e) >> 1) & 1u) != 0u)
        dmg2 = botw::abi::call<WizzrobeDamageView*>(0x02b62bc8u, detail::ptrOf(mActor));

    if (!dmg2 || ((static_cast<u16>(dmg2->mFlags18e) >> 1) & 1u) == 0u) {
        botw::abi::call<void>(0x03125264u, &mTimerActor);
        const f32 threshold = detail::readGlobal<f32>(0x100bda74u);
        if (static_cast<f32>(mCounter) > threshold)
            return;
    } else {
        const u32 result = detail::vcallAt<u32>(dmg2, 0x1c, 0x3c);
        if (result <= 2u) {
#if BOTW_GUEST_LAYOUT
            be<f32> rate_bits{};
            be<f32> counter_bits{};
            std::memcpy(&rate_bits, botw::guest_to_host<const void>(0x100bda70u),
                        sizeof(rate_bits));
            std::memcpy(&counter_bits, detail::ptrOf(mDamageCounter_s), sizeof(counter_bits));
            mRate = rate_bits;
            mCounter = counter_bits;
            mInitialCounter = counter_bits;
#else
            mRate = -1.0f;
            if (mDamageCounter_s) {
                mCounter = *mDamageCounter_s;
                mInitialCounter = *mDamageCounter_s;
            }
#endif
            return;
        }
    }
    setFinished();
}

void WizzrobeChanceTime::leave_() { botw::abi::tail_call<void>(0x022a02a8u, this); }

void WizzrobeChanceTime::loadParams_() {
    botw::abi::call<void>(0x022a02acu, this); // base::loadParams_
    getStaticParam(&mDefaultCounter_s, "DefaultCounter");
    getStaticParam(&mDamageCounter_s, "DamageCounter");
    getStaticParam(&mASName_s, "ASName");
}

BOTW_EXPORT(0x0246addc, &WizzrobeChanceTime::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0246aa08, &ksys::act::ai::ActionBase::destroyBaseDefault<0x022316e4u>);
BOTW_EXPORT(0x0246aa5c, &WizzrobeChanceTime::init_);
BOTW_EXPORT(0x0246ab40, &WizzrobeChanceTime::calc_);
BOTW_EXPORT(0x0246ac48, &WizzrobeChanceTime::leave_);
BOTW_EXPORT(0x0246ac4c, &WizzrobeChanceTime::loadParams_);

} // namespace uking::action
