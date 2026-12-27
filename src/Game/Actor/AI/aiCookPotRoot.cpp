#include "Game/Actor/AI/aiCookPotRoot.h"
#include "Game/Actor/AI/aiGuest.h"

#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

void initFixedSafeString64FromGuest(void* base, s32 offset, u32 src_rodata_addr) {
    void* str = detail::addOffset(base, offset);
    detail::writeField<u32>(str, 0x0, detail::guestAddrOf(detail::addOffset(str, 0x0c)));
    detail::writeGuestPtr(str, 0x4, 0x10263950u);
    detail::writeField<u32>(str, 0x8, 0x40u);
    botw::abi::call<void>(0x030b0fbcu, str);
    detail::writeGuestPtr(str, 0x4, 0x100dda34u);

#if BOTW_GUEST_LAYOUT
    botw::GuestLocal<sead::SafeString> src_str(sead::SafeString::NoInitTag{});
    src_str->mStringTop = gptr<const char>::from_raw(src_rodata_addr);
    src_str->mVtable = gptr<const void>::from_raw(0x10263910u);

    const u32 dst_raw = detail::readField<u32>(str, 0x0);
    src_str->callAssureTermination();
    const u32 src_raw = src_str->mStringTop.raw();
    if (dst_raw != src_raw) {
        src_str->callAssureTermination();
        const char* scan = src_str->mStringTop;
        const u8 nul = detail::readGlobal<u8>(0x10263a00u);
        s32 length = 0;
        while (static_cast<u8>(*scan) != nul) {
            ++length;
            ++scan;
            if (length > 0x80000) {
                length = 0;
                break;
            }
        }
        const s32 buf_size = detail::readField<s32>(str, 0x8);
        if (length >= buf_size)
            length = buf_size - 1;
        botw::abi::call<void>(0x04004fd0u, detail::globalPtr(dst_raw), detail::globalPtr(src_raw),
                              static_cast<u32>(length), 0u);
        detail::writeField<u8>(detail::globalPtr(dst_raw), length, nul);
    }
#else
    (void)src_rodata_addr;
#endif

    detail::writeGuestPtr(str, 0x4, 0x100dda64u);
}

} // namespace

CookPotRoot* CookPotRoot::construct(CookPotRoot* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<CookPotRoot*>(detail::allocObject(0x3d4u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100ddda8u);

    detail::writeField<u32>(self, 0x20, 0u);
    detail::writeField<u32>(self, 0x24, 0u);
    detail::writeField<u8>(self, 0x28, 1u);
    detail::writeField<u8>(self, 0x29, 1u);
    botw::abi::call<void>(0x0420cbd8u, detail::addOffset(self, 0x2c), 5u, 0x50u, 0x02557488u);

    detail::writeField<u32>(self, 0x1bc, 0u);
    detail::writeField<u32>(self, 0x1c0, 0u);
    detail::writeField<u8>(self, 0x1c4, 0u);
    detail::writeField<u8>(self, 0x1c5, 0u);
    detail::writeField<u8>(self, 0x1c6, 0u);

    const u32 actor_addr = detail::readField<u32>(self, 0x0);
    detail::writeField<u32>(self, 0x1c8, actor_addr + 0x3d4u);
    detail::writeField<u32>(self, 0x1cc, 0x08000083u);
    detail::writeField<u8>(self, 0x1d0, 0u);
    detail::writeGuestPtr(self, 0x1d4, 0x100ddac4u);
    detail::writeField<u8>(self, 0x1d8, 1u);
    detail::writeField<u32>(self, 0x1dc, 0xffffffffu);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x1e0));
    detail::writeField<u32>(self, 0x1ec, 0u);

    detail::writeGuestPtr(self, 0x1f0, 0x100ddadcu);
    initFixedSafeString64FromGuest(self, 0x1f4, 0x100dda10u);
    botw::abi::call<void>(0x0420cbd8u, detail::addOffset(self, 0x240), 5u, 0x4cu, 0x025571f0u);
    detail::writeField<u32>(self, 0x3bc, detail::readGlobal<u32>(0x100ddcf8u));
    detail::writeField<u32>(self, 0x3c0, 0u);
    detail::writeField<u32>(self, 0x3c4, 0u);
    botw::abi::call<void>(0x0420cbd8u, detail::addOffset(self, 0x3c8), 1u, 8u, 0x025571a8u);
    detail::writeField<u8>(self, 0x3d0, 0u);
    return self;
}

void CookPotRoot::destroy(CookPotRoot* self, u32 flags) {
    if (!self)
        return;
    detail::setVtable(self, 0xc, 0x100ddda8u);

    if (detail::readPtr(self, 0x1c0) != nullptr) {
        const s32 count = detail::readField<s32>(self, 0x1bc);
        for (s32 i = 0; i < count; ++i) {
            void* elem = detail::addOffset(detail::readPtr(self, 0x1c0), i * 0x4c);
            detail::vcallSlot<void>(elem, 0x4, 0u, 2u);
        }
        void* heap = botw::abi::call<void*>(0x030a9eb8u, detail::readGlobalPtr(0x1046c8b0u),
                                            detail::readPtr(self, 0x1c0));
        detail::vcallSlot<void>(heap, 0xc, 6u, detail::readPtr(self, 0x1c0));
        detail::writeField<u32>(self, 0x1bc, 0u);
        detail::writeField<u32>(self, 0x1c0, 0u);
    }

    botw::abi::call<void>(0x0420cd64u, detail::addOffset(self, 0x240), 5u, 0x4cu, 0x02557108u, 0u,
                          0u);
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x1e0));
    botw::abi::call<void>(0x0420cd64u, detail::addOffset(self, 0x2c), 5u, 0x50u, 0x0255762cu, 0u,
                          0u);
    botw::abi::call<void>(0x037b7d90u, self, 0u);
    if ((flags & 1u) != 0u)
        detail::freeObject(self);
}

bool CookPotRoot::init_(sead::Heap* heap) {
    void* target_heap = heap;
    if (target_heap == nullptr) {
        target_heap = botw::abi::call<void*>(0x030aa1acu, detail::readGlobalPtr(0x1046c8b0u));
    }

    void* buf = detail::vcallAt<void*>(target_heap, 0x0c, 0x34, 0x17cu, 4u);
    const u8 nul = detail::readGlobal<u8>(0x10263a00u);
    if (buf != nullptr) {
        for (s32 i = 0; i < 5; ++i) {
            void* elem = detail::fieldPtr(buf, i * 0x4c);
            detail::writeGuestPtr(elem, 0x00, detail::guestAddrOf(detail::fieldPtr(elem, 0x0c)));
            detail::writeGuestPtr(elem, 0x04, 0x10263950u);
            detail::writeField<u32>(elem, 0x08, 0x40u);
            botw::abi::call<void>(0x030b0fbcu, elem);
            detail::writeGuestPtr(elem, 0x04, 0x100dda34u);
            detail::writeField<u8>(detail::readPtr(elem, 0x00), 0x0, nul);
            detail::writeGuestPtr(elem, 0x04, 0x100dda64u);
        }
        detail::writePtr(this, 0x1c0, buf);
        detail::writeField<u32>(this, 0x1bc, 5u);
    }

    if (detail::readPtr(this, 0x1c0) == nullptr) {
        return false;
    }

    if (detail::readField<u8>(detail::readPtr(this, 0x20), 0x0) != 0u) {
        void* actor = detail::ptrOf(mActor);
        botw::abi::call<void>(0x0315c31cu, detail::readPtr(actor, 0x390), 0x100000u, 1u);
    }

    void* actor = detail::ptrOf(mActor);
    const u32 has_state = botw::abi::call<u32>(0x0339a0e0u, actor);
    detail::writeField<u8>(this, 0x1c5, static_cast<u8>(has_state));
    u32 state_flag = 0u;
    if (has_state != 0u) {
        state_flag = botw::abi::call<u32>(0x0339a0d0u, actor);
    }
    detail::writeField<u8>(this, 0x1c4, static_cast<u8>(state_flag));
    if (state_flag != 0u) {
        botw::abi::call<void>(0x02555988u, this, 1u);
    }

    botw::GuestLocal<detail::LocalStorage<0x10u>> local_entry{};
    detail::writeField<u32>(local_entry.ptr(), 0x00, 0xffffffffu);
    void* local_handle = detail::fieldPtr(local_entry.ptr(), 0x04);
    botw::abi::call<void>(0x0378dca0u, local_handle);
    botw::abi::call<void>(0x0378dce8u, local_handle, detail::ptrOf(mActor), 0u);
    detail::writeField<u32>(local_entry.ptr(), 0x00, 4u);

    detail::writeField<u32>(this, 0x1ec, 1u);
    detail::writeField<u8>(this, 0x1d8, 1u);
    botw::abi::call<void>(0x02e27c84u, detail::fieldPtr(this, 0x1dc), local_entry.ptr(), 1u);
    botw::abi::call<void>(0x04005140u);
    detail::writeField<u32>(this, 0x1ec, 0u);

    botw::abi::call<void>(0x0378da14u, local_handle);
    return true;
}

void CookPotRoot::calc_() {
    if (fieldAt<u8>(this, 0x29u) != 0u) {
        return;
    }
    if (fieldAt<u8>(this, 0x28u) != 0u) {
        fieldAt<u8>(this, 0x29u) =
            botw::abi::call<u8>(0x02de0238u, rawPtr(mActor), reinterpret_cast<u8*>(this) + 0x1f4u,
                                reinterpret_cast<u8*>(this) + 0x1f4u);
        return;
    }

    botw::abi::call<void>(0x025560a8u, this);
    vcallGetCurrentChild();
    const bool has_pending = botw::abi::call<u32>(0x02555c64u, this) != 0u;
    if (has_pending) {
        botw::GuestLocal<sead::SafeString> child_a(sead::SafeString::fromGuestAddr(0x100ddd60u));
        if (botw::abi::call<u32>(0x037b82e8u, this, child_a.ptr()) != 0u) {
            botw::abi::call<void>(0x02555cb4u, this);
            botw::abi::call<void>(0x02555e78u, this);
            return;
        }
    } else {
        botw::GuestLocal<sead::SafeString> child_b(sead::SafeString::fromGuestAddr(0x100ddd68u));
        if (botw::abi::call<u32>(0x037b82e8u, this, child_b.ptr()) != 0u) {
            botw::abi::call<void>(0x02555f2cu, this);
        }
    }
    botw::abi::call<void>(0x02555e78u, this);
}

bool CookPotRoot::handleMessage_(const ksys::Message& message) {
    bool is_cook_msg = false;
    const be<u32>* msg_type = detail::vcallAt<const be<u32>*>(&message, 0x00, 0x24);
    if (static_cast<u32>(*msg_type) == 0x0180001bu) {
        botw::GuestLocal<sead::SafeString> state_name(sead::SafeString::fromGuestAddr(0x100ddd98u));
        if (botw::abi::call<u32>(0x037b82e8u, this, state_name.ptr()) != 0u) {
            is_cook_msg = true;
        }
    }

    if (is_cook_msg) {
        if (botw::abi::call<u32>(0x03392448u) != 0u) {
            return true;
        }
        void* carry_mgr = detail::readGlobalPtr(0x104636b0u);
        if (carry_mgr != nullptr && detail::readField<u8>(this, 0x28) == 0u &&
            botw::abi::call<u32>(0x02a10218u, carry_mgr) != 0u &&
            botw::abi::call<u32>(0x02a10068u, carry_mgr) == 0u) {
            const u32 mgr_arg = botw::abi::call<u32>(0x02a10274u, carry_mgr, detail::ptrOf(mActor),
                                                     detail::fieldPtr(this, 0x1bc));
            detail::writeField<u8>(this, 0x28, 1u);
            void* cook_mgr = detail::readGlobalPtr(0x10464048u);
            botw::abi::call<void>(0x02db9fecu, cook_mgr, detail::fieldPtr(this, 0x2c),
                                  detail::fieldPtr(this, 0x1bc), mgr_arg,
                                  detail::fieldPtr(this, 0x1f4));

            botw::GuestLocal<detail::LocalStorage<2u>> boost_arg{};
            detail::writeField<u8>(boost_arg.ptr(), 0x0, 0u);
            detail::writeField<u8>(boost_arg.ptr(), 0x1, 1u);
            void* world_mgr = detail::readGlobalPtr(0x1047be88u);
            void* boost_target = nullptr;
            if (detail::readField<u32>(world_mgr, 0x45c) > 6u) {
                boost_target = detail::readPtr(detail::readPtr(world_mgr, 0x464), 0x18);
            }
            if (botw::abi::call<u32>(0x03641a78u, boost_target) != 0u) {
                detail::writeField<u8>(boost_arg.ptr(), 0x0, 1u);
            }

            if (botw::abi::call<u32>(0x02db94ecu, cook_mgr, detail::fieldPtr(this, 0x2c),
                                     detail::fieldPtr(this, 0x1f4), boost_arg.ptr()) != 0u) {
                void* observer_mgr = detail::readGlobalPtr(0x1046ce34u);
                if (observer_mgr != nullptr &&
                    (detail::readField<u32>(observer_mgr, 0x18) & 1u) != 0u &&
                    (detail::readField<u32>(observer_mgr, 0x14) & 2u) != 0u) {
                    botw::abi::call<void>(0x0316bc38u, observer_mgr, detail::fieldPtr(this, 0x3bc),
                                          1u, 1u, 1u);
                }
                void* actor = detail::ptrOf(mActor);
                void* cook_item = detail::fieldPtr(this, 0x1f4);
                if (botw::abi::call<u32>(0x02de0238u, actor, cook_item, cook_item) != 0u) {
                    botw::abi::call<void>(0x02eb6e94u, detail::readGlobalPtr(0x10469978u));
                    botw::abi::call<void>(0x02dbb340u, cook_mgr, cook_item);
                    detail::writeField<u8>(this, 0x29, 1u);
                    return true;
                }
            }

            detail::writeField<u8>(this, 0x29, 0u);
            detail::writeField<u8>(this, 0x28, 0u);
            detail::writeField<u32>(carry_mgr, 0x7e4,
                                    detail::readField<u32>(carry_mgr, 0x7e4) & ~1u);
        }
    }

    bool is_end_msg = false;
    const be<u32>* end_type = detail::vcallAt<const be<u32>*>(&message, 0x00, 0x24);
    if (static_cast<u32>(*end_type) == 0x0180001cu) {
        botw::GuestLocal<sead::SafeString> state_name(sead::SafeString::fromGuestAddr(0x100ddd98u));
        if (botw::abi::call<u32>(0x037b82e8u, this, state_name.ptr()) != 0u) {
            is_end_msg = true;
        }
    }
    if (is_end_msg) {
        return botw::abi::call<u32>(0x02de0730u, detail::ptrOf(mActor)) != 0u;
    }
    return false;
}

bool CookPotRoot::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b8e4u, 0x1048b8e0u, 0x100dda9cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100dda24u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100dda14u>>(type);
}

BOTW_EXPORT(0x025554e4, &CookPotRoot::construct);
BOTW_EXPORT(0x02555844, &CookPotRoot::destroy);
BOTW_EXPORT(0x0255610c, &CookPotRoot::calc_);
BOTW_EXPORT(0x02556410, &CookPotRoot::handleMessage_);
BOTW_EXPORT(0x02557160, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0255719c, &aiPostLeave);
BOTW_EXPORT(0x02557648, &CookPotRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
