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

bool CookPotRoot::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b8e4u, 0x1048b8e0u, 0x100dda9cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100dda24u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100dda14u>>(type);
}

BOTW_EXPORT(0x025554e4, &CookPotRoot::construct);
BOTW_EXPORT(0x02555844, &CookPotRoot::destroy);
BOTW_EXPORT(0x0255610c, &CookPotRoot::calc_);
BOTW_EXPORT(0x02557160, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0255719c, &aiPostLeave);
BOTW_EXPORT(0x02557648, &CookPotRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
