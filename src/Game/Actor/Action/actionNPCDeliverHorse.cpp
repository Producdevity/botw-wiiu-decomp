// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCDeliverHorse.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"
#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool NPCDeliverHorse::oneShot_() {
    botw::GuestLocal<be<s32>> horse_idx(0);
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x100825dcu));
    void* gd_mgr = detail::readGlobalPtr(0x1046d5b0u);
    void* flag_mgr = detail::readPtr<void>(detail::readPtr<void>(gd_mgr, 0x700), 0x0);
    const u32 flag_byte = static_cast<u32>(detail::readField<u8>(gd_mgr, 0x704));
    const s32 ok =
        botw::abi::call<s32>(0x0320fadcu, flag_mgr, horse_idx.ptr(), key.ptr(), flag_byte, 1u);
    if (ok == 0 || static_cast<s32>(*horse_idx) < 0)
        return false;

    botw::GuestLocal<detail::LocalStorage<0x10>> pos_buf;
    if (botw::abi::call<s32>(0x023104a4u, this, pos_buf.ptr()) == 0)
        return false;

    void* horse_mgr = detail::readGlobalPtr(0x1046d780u);
    void* target_link = detail::readPtr<void>(detail::readGlobalPtr(0x10463f6cu), 0x10);
    botw::abi::call<void>(0x03315a40u, horse_mgr, target_link, static_cast<s32>(*horse_idx),
                          pos_buf.ptr(), detail::ptrOf(mActor), 0u);
    return true;
}

bool NPCDeliverHorse::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489cc0u, 0x10489cc4u, 0x100825b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100825a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10082598u>>(type);
}

BOTW_EXPORT(0x023103ec, &constructAction<NPCDeliverHorse, 0x10082604u>);
BOTW_EXPORT(0x02310450, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02310560, &NPCDeliverHorse::oneShot_);
BOTW_EXPORT(0x02310910, &NPCDeliverHorse::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
