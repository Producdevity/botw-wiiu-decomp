// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionOpenGetDemoDialogDressFairy.h"
#include "prim/seadSafeString.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool OpenGetDemoDialogDressFairy::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489ff4u, 0x10489ff8u, 0x1008c110u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1008c100u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1008c0f0u>>(type);
}

void OpenGetDemoDialogDressFairy::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    detail::writeField<u8>(this, 0x10, static_cast<u8>(0u));
}

void OpenGetDemoDialogDressFairy::calc_() {
    constexpr u32 kDialogMgr = 0x1047b054u;
    constexpr u32 kShopMgr = 0x10469978u;
    constexpr s32 kIsItemReady = 0x15;
    constexpr s32 kItemInfo = 0x18;
    if (detail::vcallAt<u32>(this, 0x0c, 0x2c) != 0u ||
        detail::vcallAt<u32>(this, 0x0c, 0x24) != 0u)
        return;
    auto* dialog_mgr = detail::readGlobalPtr(kDialogMgr);
    if (dialog_mgr == nullptr) {
        detail::setFailed(this);
        mFlags.set(Flag_Changeable);
        return;
    }
    if (mIsDialogOpen != 0u) {
        if (botw::abi::call<u32>(0x035fda08u, dialog_mgr) == 0u) {
            detail::setFinished(this);
            mFlags.set(Flag_Changeable);
        }
        return;
    }
    auto* shop_mgr = detail::readGlobalPtr(kShopMgr);
    if (shop_mgr == nullptr)
        return;
    auto* item = botw::abi::call<void*>(0x02ebf658u, shop_mgr);
    if (detail::readField<u8>(item, kIsItemReady) == 0u) {
        detail::setFailed(this);
        mFlags.set(Flag_Changeable);
        return;
    }
    botw::abi::call<void>(0x035fe7f4u, detail::readGlobalPtr(kDialogMgr),
                          detail::fieldPtr(item, kItemInfo));
    botw::GuestLocal<gptr<const char>> item_name;
    botw::abi::call<void>(0x02e1aafcu, item_name.ptr(), 0);
    if (const auto* text = detail::ptrOf(*item_name)) {
        botw::GuestLocal<sead::SafeString> name(text);
        botw::abi::call<void>(0x0307875cu, name.ptr());
    }
    mIsDialogOpen = 1;
}

BOTW_EXPORT(0x0234cc98, &OpenGetDemoDialogDressFairy::enter_);
BOTW_EXPORT(0x0234cc3c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0234d0d8, &OpenGetDemoDialogDressFairy::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0234cca4, &OpenGetDemoDialogDressFairy::calc_);

} // namespace uking::action
