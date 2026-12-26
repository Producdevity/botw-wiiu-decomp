// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionOpenPouchAddStockNum.h"
#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void OpenPouchAddStockNum::loadParams_() { getDynamicParam(&mType_d, "Type"); }

bool OpenPouchAddStockNum::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a04cu, 0x1048a050u, 0x1008d1a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1008d198u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1008d188u>>(type);
}

void OpenPouchAddStockNum::calc_() {
    constexpr u32 kOpenPouch = 0x0307cfb4u;
    constexpr u32 kIsPouchOpened = 0x0307cf5cu;
    constexpr u32 kIsPouchClosed = 0x0307d1a4u;
    if (detail::vcallAt<u32>(this, 0x0c, 0x2c) != 0u ||
        detail::vcallAt<u32>(this, 0x0c, 0x24) != 0u)
        return;
    if (mIsOpening != 0u) {
        if (botw::abi::call<u32>(kIsPouchOpened) != 0u) {
            mIsOpening = 0;
            mIsOpened = 1;
        }
        return;
    }
    if (mIsOpened != 0u) {
        if (botw::abi::call<u32>(kIsPouchClosed) != 0u) {
            detail::setFinished(this);
            mFlags.set(Flag_Changeable);
        }
        return;
    }
    const s32 type = *mType_d;
    botw::abi::call<void>(kOpenPouch, type == 1 || type == 2 ? type : 0);
    mIsOpening = 1;
}

BOTW_EXPORT(0x0235532c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023554b4, &OpenPouchAddStockNum::loadParams_);
BOTW_EXPORT(0x02355aa4, &OpenPouchAddStockNum::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02355398, &OpenPouchAddStockNum::calc_);

} // namespace uking::action
