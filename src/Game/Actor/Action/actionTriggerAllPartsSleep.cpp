// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionTriggerAllPartsSleep.h"

#include "Game/Actor/Action/actionGuestHelpers.h"
#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

namespace {

template <typename T> inline T* rawPtr(T* ptr) noexcept { return ptr; }
#if BOTW_GUEST_LAYOUT
template <typename T> inline T* rawPtr(const gptr<T>& ptr) noexcept { return static_cast<T*>(ptr); }
#endif

struct ProcLinkBuf {
    be<u8> mFlag0{};
    u8 mPad1[3]{};
    be<u32> mPtr4{};
    be<u8> mFlag8{};
    u8 mPad9[3]{};
};
BOTW_CHECK_SIZE(ProcLinkBuf, 0x0c);

} // namespace

bool TriggerAllPartsSleep::oneShot_() {
    void* actor = rawPtr(mActor);
    if (detail::readGlobal<u32>(0x104867bcu) == 0u) {
        detail::writeGlobal<u32>(0x104867bcu, 1u);
        detail::writeGlobal<u32>(0x104867b8u, 0x100b3a5cu);
    }

    if (!actor ||
        detail::vcallAt<u32>(actor, 0xe8, 0x0c, detail::globalPtr<u8>(0x104867b8u)) == 0u) {
        return true;
    }

    const u32 list_head = detail::guestAddrOf(detail::fieldPtr(actor, 0xbf0));
    u32 node = detail::readField<u32>(actor, 0xbf4);
    while (node != list_head) {
        botw::GuestLocal<ProcLinkBuf> link_buf{};
        void* part = detail::readPtr(detail::globalPtr<u8>(node), 0x08);
        const s32 part_idx = detail::readField<s32>(part, 0x14);
        if (part_idx == -1) {
            botw::abi::call<void>(0x031f9dc0u, link_buf.ptr(), nullptr);
        } else {
            void* mgr = detail::readPtr(part, 0x10);
            const u8 flag_18 = detail::readField<u8>(part, 0x18);
            void* proc_handle = botw::abi::call<void*>(0x0378d87cu, mgr);
            void* sub_actor =
                botw::abi::call<void*>(0x0378d8dcu, mgr, part_idx, static_cast<u32>(flag_18));
            if (sub_actor) {
                if (detail::readGlobal<u32>(0x10485cd8u) == 0u) {
                    detail::writeGlobal<u32>(0x10485cd8u, 1u);
                    detail::writeGlobal<u32>(0x10485cdcu, 0x100b3a2cu);
                }
                if (detail::vcallAt<u32>(sub_actor, 0xe8, 0x0c,
                                         detail::globalPtr<u8>(0x10485cdcu)) == 0u) {
                    sub_actor = nullptr;
                }
                botw::abi::call<void>(0x031f9dc0u, link_buf.ptr(), sub_actor);
            }
            if (proc_handle)
                botw::abi::call<void>(0x030bb69cu, proc_handle);
        }
        botw::abi::call<void>(0x030e0bd0u, link_buf.ptr(), 0u);
        botw::abi::call<void>(0x031f9d70u, link_buf.ptr(), 2u);
        node = detail::readField<u32>(detail::globalPtr<u8>(node), 0x04);
    }

    return true;
}

bool TriggerAllPartsSleep::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ad2cu, 0x1048ad30u, 0x100b3a1cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b3a0cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b39fcu>>(type);
}

BOTW_EXPORT(0x0242f748, &constructAction<TriggerAllPartsSleep, 0x100b3a80u>);
BOTW_EXPORT(0x0242f7ac, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0242f800, &TriggerAllPartsSleep::oneShot_);
BOTW_EXPORT(0x0242fc64, &TriggerAllPartsSleep::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
