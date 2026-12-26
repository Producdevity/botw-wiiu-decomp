// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionOpenItemDownloadDemo.h"
#include "container/seadBuffer.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void OpenItemDownloadDemo::loadParams_() {
    getDynamicParam(&mItemType_d, "ItemType");
    getDynamicParam(&mIsEquip_d, "IsEquip");
    getDynamicParam(&mIsPowerUp_d, "IsPowerUp");
    getDynamicParam(&mIsPlayerClose_d, "IsPlayerClose");
}

bool OpenItemDownloadDemo::init_(sead::Heap* heap) { return true; }

void OpenItemDownloadDemo::leave_() {}

bool OpenItemDownloadDemo::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a004u, 0x1048a008u, 0x1008c398u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1008c388u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1008c378u>>(type);
}

void OpenItemDownloadDemo::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    detail::writeField<u8>(this, 0x20, static_cast<u8>(0u));
}

void OpenItemDownloadDemo::calc_() {
    constexpr u32 kItemNames = 0x104ba91cu;
    constexpr u32 kIsDemoFinished = 0x0307d5bcu;
    constexpr u32 kStartDemo = 0x0307d504u;
    if (detail::vcallAt<u32>(this, 0x0c, 0x2c) != 0u ||
        detail::vcallAt<u32>(this, 0x0c, 0x24) != 0u)
        return;
    if (mIsDemoStarted != 0u) {
        if (botw::abi::call<u32>(kIsDemoFinished) != 0u) {
            detail::setFinished(this);
            mFlags.set(Flag_Changeable);
        }
        return;
    }
    const auto& item_names = *detail::globalPtr<const sead::Buffer<gptr<const char>>>(kItemNames);
    if (*mItemType_d >= 0 && *mItemType_d < item_names.size()) {
        botw::abi::call<void>(0x03080a14u, 0x1f);
        const auto* item_name =
            detail::ptrOf(item_names[static_cast<u32>(static_cast<s32>(*mItemType_d))]);
        if (botw::abi::call<u32>(kStartDemo, item_name,
                                 detail::readField<u8>(detail::ptrOf(mIsEquip_d), 0),
                                 detail::readField<u8>(detail::ptrOf(mIsPowerUp_d), 0),
                                 detail::readField<u8>(detail::ptrOf(mIsPlayerClose_d), 0)) != 0u) {
            mIsDemoStarted = 1;
            return;
        }
    }
    detail::setFailed(this);
    mFlags.set(Flag_Changeable);
}

BOTW_EXPORT(0x0234d85c, &OpenItemDownloadDemo::enter_);
BOTW_EXPORT(0x0234d9c0, &OpenItemDownloadDemo::loadParams_);

BOTW_EXPORT(0x0234d800, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0234d854, &OpenItemDownloadDemo::init_);
BOTW_EXPORT(0x0234d9bc, &OpenItemDownloadDemo::leave_);
BOTW_EXPORT(0x0234e4dc, &OpenItemDownloadDemo::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0234d868, &OpenItemDownloadDemo::calc_);

} // namespace uking::action
