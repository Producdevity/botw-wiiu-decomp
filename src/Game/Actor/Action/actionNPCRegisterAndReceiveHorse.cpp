// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCRegisterAndReceiveHorse.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool NPCRegisterAndReceiveHorse::oneShot_() {
    void* horse_mgr = detail::readGlobalPtr(0x1046d780u);
    void* link = detail::fieldPtr(horse_mgr, 0x1c);
    if (botw::abi::call<s32>(0x0378da88u, link) == 0)
        return false;
    if (botw::abi::call<s32>(0x033153acu, horse_mgr, link) != 0)
        return false;

    void* gd_mgr = detail::readGlobalPtr(0x1046d5b0u);
    if (!gd_mgr)
        return false;

    botw::GuestLocal<gptr<const char>> horse_name(nullptr);
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x10084e98u));
    void* str_flag_mgr = detail::readPtr<void>(detail::readPtr<void>(gd_mgr, 0x700), 0x0);
    const u32 flag_byte = static_cast<u32>(detail::readField<u8>(gd_mgr, 0x704));
    if (botw::abi::call<s32>(0x0320fc08u, str_flag_mgr, horse_name.ptr(), key.ptr(), flag_byte,
                             1u) == 0) {
        return false;
    }

    botw::GuestLocal<sead::SafeString> name_str;
    name_str->mStringTop = *horse_name;
    return botw::abi::call<s32>(0x033153b4u, horse_mgr, link, name_str.ptr(), 1u) != 0;
}

bool NPCRegisterAndReceiveHorse::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489da8u, 0x10489dacu, 0x10084e88u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10084e78u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10084e68u>>(type);
}

BOTW_EXPORT(0x0231cbbc, &constructAction<NPCRegisterAndReceiveHorse, 0x10084ebcu>);
BOTW_EXPORT(0x0231cc20, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0231cc74, &NPCRegisterAndReceiveHorse::oneShot_);
BOTW_EXPORT(0x0231d048, &NPCRegisterAndReceiveHorse::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
