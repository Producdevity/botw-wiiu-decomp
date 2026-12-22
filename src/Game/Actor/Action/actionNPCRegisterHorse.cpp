// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCRegisterHorse.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool NPCRegisterHorse::oneShot_() {
    void* horse_mgr = detail::readGlobalPtr(0x1046d780u);
    void* link = detail::fieldPtr(horse_mgr, 0x1c);
    if (botw::abi::call<u32>(0x0378da88u, link) == 0u ||
        botw::abi::call<u32>(0x033153acu, horse_mgr, link) != 0u) {
        return false;
    }

    void* gdt = detail::readGlobalPtr(0x1046d5b0u);
    if (!gdt)
        return false;

    botw::GuestLocal<sead::SafeString> flag_name(sead::SafeString::fromGuestAddr(0x10084fecu));
    botw::GuestLocal<gptr<const char>> out_name_ptr(nullptr);
    if (botw::abi::call<u32>(0x0320fc08u, detail::readPtr(detail::readPtr(gdt, 0x700), 0),
                             out_name_ptr.ptr(), flag_name.ptr(), detail::readField<u8>(gdt, 0x704),
                             1u) == 0u) {
        return false;
    }

    botw::GuestLocal<sead::SafeString> horse_name(detail::ptrOf(*out_name_ptr.ptr()));
    return botw::abi::call<u32>(0x033153b4u, horse_mgr, link, horse_name.ptr(), 0u) != 0u;
}

bool NPCRegisterHorse::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489db0u, 0x10489db4u, 0x10084fdcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10084fccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10084fbcu>>(type);
}

BOTW_EXPORT(0x0231d104, &constructAction<NPCRegisterHorse, 0x10085010u>);
BOTW_EXPORT(0x0231d168, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0231d1bc, &NPCRegisterHorse::oneShot_);
BOTW_EXPORT(0x0231d590, &NPCRegisterHorse::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
