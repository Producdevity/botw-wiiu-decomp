// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionReqCreateManufactedEquipItem.h"

#include "Game/Actor/Action/actionGuestHelpers.h"
#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

namespace {

template <typename T> inline T* rawPtr(T* ptr) noexcept { return ptr; }
#if BOTW_GUEST_LAYOUT
template <typename T> inline T* rawPtr(const botw::gptr<T>& ptr) noexcept {
    return static_cast<T*>(ptr);
}
#endif

} // namespace

bool ReqCreateManufactedEquipItem::oneShot_() {
    void* mgr = detail::readGlobalPtr(0x10463708u);
    if (!mgr)
        return false;

    botw::GuestLocal<gptr<const char>> item_name_ptr(nullptr);
    botw::abi::call<void>(0x02e1aa8cu, item_name_ptr.ptr(), 0);
    const u32 equip_slot = botw::abi::call<u32>(0x02e1aa5cu, 0);
    botw::GuestLocal<sead::SafeString> item_name(rawPtr(*item_name_ptr));
    botw::abi::call<void>(0x02a16288u, mgr, item_name.ptr(), equip_slot,
                          detail::globalPtr(0x10549fecu));
    return true;
}

bool ReqCreateManufactedEquipItem::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a2d0u, 0x1048a2d4u, 0x100949acu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1009499cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1009498cu>>(type);
}

BOTW_EXPORT(0x02383f80, &constructAction<ReqCreateManufactedEquipItem, 0x100949c4u>);
BOTW_EXPORT(0x02383fe4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02384038, &ReqCreateManufactedEquipItem::oneShot_);
BOTW_EXPORT(0x023841b8, &ReqCreateManufactedEquipItem::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
