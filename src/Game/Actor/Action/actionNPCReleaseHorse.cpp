// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCReleaseHorse.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool NPCReleaseHorse::oneShot_() {
    botw::GuestLocal<be<s32>> horse_idx(0);
    botw::GuestLocal<sead::SafeString> flag_name(sead::SafeString::fromGuestAddr(0x10085140u));
    void* gdt = detail::readGlobalPtr(0x1046d5b0u);
    if (botw::abi::call<u32>(0x0320fadcu, detail::readPtr(detail::readPtr(gdt, 0x700), 0),
                             horse_idx.ptr(), flag_name.ptr(), detail::readField<u8>(gdt, 0x704),
                             1u) == 0u) {
        return false;
    }

    botw::abi::call<void>(0x0330f48cu, detail::readGlobalPtr(0x1046d780u),
                          static_cast<s32>(*horse_idx.ptr()), 1u, 0u, 0xffffffffu);
    return true;
}

bool NPCReleaseHorse::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489db8u, 0x10489dbcu, 0x10085130u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10085120u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10085110u>>(type);
}

BOTW_EXPORT(0x0231d64c, &constructAction<NPCReleaseHorse, 0x10085154u>);
BOTW_EXPORT(0x0231d6b0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0231d704, &NPCReleaseHorse::oneShot_);
BOTW_EXPORT(0x0231d848, &NPCReleaseHorse::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
