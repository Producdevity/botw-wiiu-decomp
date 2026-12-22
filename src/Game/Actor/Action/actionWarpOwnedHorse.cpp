// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWarpOwnedHorse.h"

#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

namespace {

struct OwnedHorseHandleBuf {
    be<u8> flag0{};
    u8 pad1[3]{};
    be<u32> ptr4{};
    be<u8> flag8{};
    u8 pad9[3]{};
};
BOTW_CHECK_SIZE(OwnedHorseHandleBuf, 0x0c);

template <typename T> inline T* rawPtr(T* ptr) noexcept { return ptr; }
#if BOTW_GUEST_LAYOUT
template <typename T> inline T* rawPtr(const gptr<T>& ptr) noexcept { return static_cast<T*>(ptr); }
#endif

} // namespace

WarpOwnedHorse* WarpOwnedHorse::construct(WarpOwnedHorse* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<WarpOwnedHorse*>(detail::allocObject(0x4cu));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x0c, 0x100b8aecu);
    for (s32 off = 0x10; off <= 0x3c; off += 4) {
        const u32 word = detail::readGlobal<u32>(0x10549860u + static_cast<u32>(off - 0x0c));
        detail::writeField<u32>(self, off, word);
    }
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x40));
    return self;
}

bool WarpOwnedHorse::oneShot_() {
    void* actor = rawPtr(mActor);
    void* horse_comp = detail::readPtr(actor, 0x4fc);
    if (!horse_comp)
        return false;
    void* sub_28 = detail::readPtr(horse_comp, 0x28);
    if (!sub_28)
        return false;

    botw::GuestLocal<sead::SafeString> key_str(sead::SafeString::fromGuestAddr(0x100b8ad0u));
    void* target_info = botw::abi::call<void*>(0x0313dafcu, sub_28, key_str.ptr());
    void* horse_mgr = detail::readGlobalPtr(0x1046d780u);
    if (!target_info || !horse_mgr)
        return false;

    void* proc_link = detail::addOffset(horse_mgr, 0x10);
    botw::GuestLocal<OwnedHorseHandleBuf> handle{};
    if (botw::abi::call<u32>(0x0378da88u, proc_link) == 0u) {
        botw::abi::call<void>(0x031f9d70u, handle.ptr(), 2u);
        return false;
    }

    const s32 proc_id = detail::readField<s32>(proc_link, 4);
    if (proc_id == -1) {
        botw::abi::call<void>(0x031f9dc0u, handle.ptr(), nullptr);
        botw::abi::call<void>(0x031f9d70u, handle.ptr(), 2u);
        return false;
    }

    void* link_obj = detail::readPtr(proc_link, 0);
    void* lock = botw::abi::call<void*>(0x0378d87cu, link_obj);
    const u8 link_flag = detail::readField<u8>(proc_link, 8);
    void* horse =
        botw::abi::call<void*>(0x0378d8dcu, link_obj, proc_id, static_cast<u32>(link_flag));
    u32 handle_ok = 0u;
    if (horse != nullptr) {
        if (detail::readGlobal<u32>(0x10485cd8u) == 0u) {
            detail::writeGlobal<u32>(0x10485cd8u, 1u);
            detail::writeGlobal<u32>(0x10485cdcu, 0x100b8ac0u);
        }
        if (detail::vcallAt<u32>(horse, 0xe8, 0x0c, botw::global_ptr_at<u8, 0x10485cdcu>()) == 0u) {
            horse = nullptr;
        }
        handle_ok = botw::abi::call<u32>(0x031f9dc0u, handle.ptr(), horse);
    }
    if (lock != nullptr)
        botw::abi::call<void>(0x030bb69cu, lock);

    if (handle_ok == 0u) {
        botw::abi::call<void>(0x031f9d70u, handle.ptr(), 2u);
        return false;
    }

    botw::GuestLocal<detail::LocalStorage<0x0c>> rot_vec{};
    botw::abi::call<void>(0x031380f0u, rot_vec.ptr(), target_info);

    botw::GuestLocal<detail::LocalStorage<0x0c>> pos_vec{};
    detail::writeField<u32>(pos_vec.ptr(), 0x0, detail::readField<u32>(target_info, 0x38));
    detail::writeField<u32>(pos_vec.ptr(), 0x4, detail::readField<u32>(target_info, 0x3c));
    detail::writeField<u32>(pos_vec.ptr(), 0x8, detail::readField<u32>(target_info, 0x40));

    botw::abi::call<void>(0x0243f28cu, detail::addOffset(this, 0x10),
                          botw::global_ptr_at<u8, 0x10549e00u>(), rot_vec.ptr(), pos_vec.ptr());
    botw::GuestLocal<be<u32>> msg_id(0x03800015u);
    const void* receiver = botw::abi::call<const void*>(0x030e0414u, handle.ptr());
    botw::abi::call<void>(0x03799f3cu, actor, receiver, msg_id.ptr(), detail::addOffset(this, 0x10),
                          1u);
    botw::abi::call<void>(0x031f9d70u, handle.ptr(), 2u);
    return true;
}

bool WarpOwnedHorse::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ae8cu, 0x1048ae90u, 0x100b8ab0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b8aa0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b8a90u>>(type);
}

BOTW_EXPORT(0x0244cdcc, &WarpOwnedHorse::construct);
BOTW_EXPORT(0x0244cee0, &WarpOwnedHorse::oneShot_);
BOTW_EXPORT(0x0244d1e4, &WarpOwnedHorse::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
