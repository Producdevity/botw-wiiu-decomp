// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionStepDoubleLargeAttack.h"

#include <array>
#include <cstring>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

namespace {

using StickActorRtti = sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x100a99c0u>;

struct StickView {
    BOTW_PAD(0x00, 0x10);
    gptr<void> mStickPos_d{};
    BOTW_PAD(0x14, 0x04);
    gptr<void> mStickActor_d{};
    sead::SafeString mStickBodyName_d{};
    u8 mDefaultHandle[0x48]{};
    u8 mHandle6C[0x0c]{};
    sead::SafeString mBodyName78{};
    u8 mAltHandle[0x70]{};
    be<s32> mStickMode{};
    u8 mFlagF4{};
    u8 mFlagF5{};
};
BOTW_CHECK_OFFSET(StickView, mStickPos_d, 0x10);
BOTW_CHECK_OFFSET(StickView, mStickActor_d, 0x18);
BOTW_CHECK_OFFSET(StickView, mStickBodyName_d, 0x1c);
BOTW_CHECK_OFFSET(StickView, mDefaultHandle, 0x24);
BOTW_CHECK_OFFSET(StickView, mHandle6C, 0x6c);
BOTW_CHECK_OFFSET(StickView, mBodyName78, 0x78);
BOTW_CHECK_OFFSET(StickView, mAltHandle, 0x80);
BOTW_CHECK_OFFSET(StickView, mStickMode, 0xf0);
BOTW_CHECK_OFFSET(StickView, mFlagF4, 0xf4);
BOTW_CHECK_OFFSET(StickView, mFlagF5, 0xf5);

void copyGuestBytes(void* dst, const void* src, std::size_t n) {
#if BOTW_GUEST_LAYOUT
    std::memcpy(dst, src, n);
#else
    (void)dst;
    (void)src;
    (void)n;
#endif
}

void initStickSafeString(sead::SafeString& out, u32 guest_str_addr) {
#if BOTW_GUEST_LAYOUT
    out.mStringTop = gptr<const char>::from_raw(guest_str_addr);
    out.mVtable = gptr<const void>::from_raw(sead::SafeString::kWiiUVtable);
#else
    (void)guest_str_addr;
    out.mStringTop = "";
#endif
}

void resolveStickActorLink(void* out_link, const void* proc_handle) {
    const s32 handle_idx = detail::readField<s32>(proc_handle, 0x04);
    if (handle_idx == -1) {
        botw::abi::call<void>(0x031f9dc0u, out_link, nullptr);
        return;
    }

    const u32 handle_id = detail::readField<u32>(proc_handle, 0x00);
    void* const lock = botw::abi::call<void*>(0x0378d87cu, handle_id);
    const u8 handle_flag = detail::readField<u8>(proc_handle, 0x08);
    void* resolved = botw::abi::call<void*>(0x0378d8dcu, handle_id, static_cast<u32>(handle_idx),
                                            static_cast<u32>(handle_flag));
    if (resolved != nullptr) {
        if (detail::vcallAt<u32>(resolved, 0xe8, 0xc, StickActorRtti::get()) == 0u)
            resolved = nullptr;
        botw::abi::call<void>(0x031f9dc0u, out_link, resolved);
    }
    if (lock != nullptr)
        botw::abi::call<void>(0x030bb69cu, lock);
}

bool isEquipOwnerActive(void* equip_owner) {
    return equip_owner != nullptr && detail::readPtr(equip_owner, 0x330) != nullptr &&
           detail::readField<u8>(equip_owner, 0x54) == 1u;
}

} // namespace

void StepDoubleLargeAttack::destroy(StepDoubleLargeAttack* self, u32 flags) {
    if (!self)
        return;

    detail::writeField<u32>(self, 0x40, 0x100a9838u);
    if (void* obj = detail::readPtr<void>(self, 0x38); obj != nullptr)
        detail::vcallAt<void>(obj, 0x1c, 0x64, detail::fieldPtr(self, 0x30));

    botw::abi::call<void>(ksys::act::ai::ActionBase::kParamPackDtor, &self->mParams, 2u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(ksys::act::ai::ActionBase::kOperatorDelete, self);
}

bool StepDoubleLargeAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a978u, 0x1048a97cu, 0x100a9870u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487f38u, 0x10487f3cu, 0x100a9860u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a9828u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a9818u>>(type);
}

void enterStick(ksys::act::ai::Action* self, ksys::act::ai::InlineParamPack* params) {
    (void)params;
    auto* const view = reinterpret_cast<StickView*>(self);
    const f32 fparam = botw::global_at<be<f32>, 0x100a9a44u>();
    view->mFlagF4 = 0u;
    void* const actor_handle = detail::ptrOf(view->mStickActor_d);
    if (actor_handle == nullptr || botw::abi::call<u32>(0x0378da88u, actor_handle) == 0u) {
        view->mStickMode = 0;
        botw::GuestLocal<std::array<be<u32>, 3>> pos_bits{};
        copyGuestBytes(pos_bits.ptr(), detail::ptrOf(view->mStickPos_d), 12);
        void* const actor = detail::ptrOf(self->mActor);
        if (void* const sub_f4 = detail::readPtr(actor, 0xf4); sub_f4 != nullptr) {
            botw::GuestLocal<std::array<u8, 0x30>> mtx{};
            copyGuestBytes(mtx.ptr(), detail::fieldPtr(actor, 0x1f8), 0x30);
            std::memcpy(mtx.ptr()->data() + 0x0c, &(*pos_bits)[0], 4);
            std::memcpy(mtx.ptr()->data() + 0x1c, &(*pos_bits)[1], 4);
            std::memcpy(mtx.ptr()->data() + 0x2c, &(*pos_bits)[2], 4);
            botw::abi::call<void>(0x03486cd4u, sub_f4, mtx.ptr(), 1u);
            botw::abi::call<void>(0x03489708u, sub_f4, botw::global_ptr_at<const u8, 0x10549dd0u>(),
                                  fparam);
            botw::abi::call<void>(0x03489868u, sub_f4, botw::global_ptr_at<const u8, 0x10549dd0u>(),
                                  fparam);
        }
        view->mFlagF5 = 1u;
        return;
    }

    bool go_mode2 = (botw::abi::call<u32>(0x0378dbbcu, actor_handle, 0u) != 0u);
    if (!go_mode2) {
        if (detail::readField<u8>(detail::ptrOf(view->mStickBodyName_d.mStringTop), 0) != 0u)
            go_mode2 = true;
    }

    if (!go_mode2) {
        view->mStickMode = 1;
        void* const target = botw::abi::call<void*>(0x0378de50u, actor_handle, 0u, 0u);
        const auto* const stick_rtti = StickActorRtti::get();
        if (target != nullptr && detail::vcallAt<u32>(target, 0xe8, 0xc, stick_rtti) != 0u) {
            botw::abi::call<void>(0x0378dce8u, view->mDefaultHandle, target, 0u);
            detail::vcallAt<void>(view->mDefaultHandle, 0x14, 0x54, view->mDefaultHandle);
            botw::GuestLocal<std::array<u8, 0x30>> mtx{};
            std::memcpy(mtx.ptr(), botw::global_ptr_at<const std::array<u8, 0x30>, 0x10549864u>(),
                        0x30);
            botw::abi::call<void>(0x023fb708u, self, mtx.ptr());
            botw::abi::call<void>(0x03c6fe5cu, mtx.ptr(), detail::fieldPtr(self, 0x3c));
        }
        botw::abi::call<void>(0x03798804u, detail::ptrOf(self->mActor), view->mDefaultHandle);
    } else {
        view->mStickMode = 2;
        botw::GuestLocal<std::array<u8, 12>> link_a{};
        resolveStickActorLink(link_a.ptr(), detail::ptrOf(view->mStickActor_d));
        const auto* const link_name =
            botw::abi::call<const sead::SafeString*>(0x030e04c8u, link_a.ptr());
        botw::GuestLocal<sead::SafeString> pattern;
        initStickSafeString(*pattern, 0x100a9a48u);
        const bool has_pattern = link_name->findIndex(*pattern) != -1;
        view->mFlagF4 = has_pattern ? 1u : 0u;

        botw::abi::call<void>(0x0378dc60u, view->mHandle6C, detail::ptrOf(view->mStickActor_d));
        view->mBodyName78.assign(view->mStickBodyName_d);

        botw::GuestLocal<std::array<u8, 0x30>> mtx{};
        std::memcpy(mtx.ptr(), botw::global_ptr_at<const std::array<u8, 0x30>, 0x10549864u>(),
                    0x30);
        botw::abi::call<void>(0x023fb708u, self, mtx.ptr());
        botw::abi::call<void>(0x03c6fe5cu, mtx.ptr(), detail::fieldPtr(self, 0x3c));

        if (view->mFlagF4 == 0u) {
            botw::abi::call<void>(0x03798804u, detail::ptrOf(self->mActor), view->mDefaultHandle);
            botw::abi::call<void>(0x031f9d70u, link_a.ptr(), 2u);
        } else {
            const void* const sub_ptr = botw::abi::call<const void*>(0x030e3a9cu, link_a.ptr());
            botw::GuestLocal<std::array<u8, 0x30>> mtx2{};
            copyGuestBytes(mtx2.ptr(), sub_ptr, 0x30);
            botw::abi::call<void>(0x03c6fe90u, mtx2.ptr(), mtx.ptr(), mtx2.ptr());
            botw::abi::call<void>(0x023fbe30u, self, mtx2.ptr());

            botw::GuestLocal<std::array<u8, 12>> link_b{};
            resolveStickActorLink(link_b.ptr(), detail::ptrOf(view->mStickActor_d));
            if (detail::readField<u32>(link_b.ptr(), 0x04) != 0u &&
                botw::abi::call<u32>(0x033bbf0cu, link_b.ptr()) != 0u) {
                if (void* const sub = botw::abi::call<void*>(0x033bbe14u, link_b.ptr());
                    sub != nullptr) {
                    detail::writeField<u32>(self, 0xec, detail::readField<u32>(sub, 0x6c));
                    void* const sub_actor = botw::abi::call<void*>(0x033bb5f0u, link_b.ptr());
                    botw::abi::call<void>(0x0378dce8u, view->mAltHandle, sub_actor, 0u);
                    detail::vcallAt<void>(view->mAltHandle, 0x14, 0x54, view->mAltHandle);
                    detail::writeField<u16>(self, 0x9c, 0xffffu);
                    detail::writeField<u16>(self, 0x9e, 0xffffu);
                    detail::writeField<u32>(self, 0x98, detail::readField<u32>(sub, 0x18));
                    botw::abi::call<void>(0x03c6fe90u, detail::fieldPtr(sub, 0x3c), mtx.ptr(),
                                          mtx.ptr());
                    botw::abi::call<void>(0x03c6fe5cu, mtx.ptr(), detail::fieldPtr(self, 0xbc));
                    botw::abi::call<void>(0x03798804u, detail::ptrOf(self->mActor),
                                          view->mAltHandle);
                    view->mStickMode = 3;
                }
            }
            botw::abi::call<void>(0x031f9d70u, link_b.ptr(), 2u);
            botw::abi::call<void>(0x031f9d70u, link_a.ptr(), 2u);
        }
    }

    if (void* const sub_f4 = detail::readPtr(detail::ptrOf(self->mActor), 0xf4);
        sub_f4 != nullptr) {
        botw::abi::call<void>(0x03489708u, sub_f4, botw::global_ptr_at<const u8, 0x10549dd0u>(),
                              fparam);
        botw::abi::call<void>(0x03489868u, sub_f4, botw::global_ptr_at<const u8, 0x10549dd0u>(),
                              fparam);
    }
    view->mFlagF5 = 1u;
}

void calcStick(ksys::act::ai::Action* self) {
    auto* const view = reinterpret_cast<StickView*>(self);
    const s32 mode = view->mStickMode;
    if (mode == 1) {
        if (botw::abi::call<u32>(0x023fc95cu, self) != 0u) {
            view->mStickMode = 2;
            return;
        }
        void* const equip_owner =
            botw::abi::call<void*>(0x03125ad0u, view->mDefaultHandle, detail::ptrOf(self->mActor));
        if (!isEquipOwnerActive(equip_owner))
            botw::abi::call<void>(0x0378a374u, detail::ptrOf(self->mActor), 0u);
        return;
    }

    if (mode != 2 && mode != 3)
        return;

    botw::GuestLocal<std::array<u8, 12>> link_a{};
    resolveStickActorLink(link_a.ptr(), view->mHandle6C);
    if (detail::readField<u32>(link_a.ptr(), 0x04) == 0u ||
        botw::abi::call<u32>(0x030e0facu, link_a.ptr()) == 0u) {
        botw::abi::call<void>(0x0378a374u, detail::ptrOf(self->mActor), 0u);
        botw::abi::call<void>(0x031f9d70u, link_a.ptr(), 2u);
        return;
    }
    botw::abi::call<void>(0x031f9d70u, link_a.ptr(), 2u);

    if (view->mStickMode != 3)
        return;

    if (view->mFlagF4 != 0u) {
        botw::GuestLocal<std::array<u8, 12>> link_b{};
        resolveStickActorLink(link_b.ptr(), detail::ptrOf(view->mStickActor_d));
        if (detail::readField<u32>(link_b.ptr(), 0x04) != 0u &&
            botw::abi::call<u32>(0x033bbf0cu, link_b.ptr()) != 0u) {
            if (void* const sub = botw::abi::call<void*>(0x033bbe14u, link_b.ptr());
                sub != nullptr) {
                const u32 val18 = detail::readField<u32>(sub, 0x18);
                if (detail::readField<u32>(self, 0x98) != val18) {
                    detail::writeField<u32>(self, 0x98, val18);
                    detail::writeField<u16>(self, 0x9c, 0xffffu);
                    detail::writeField<u16>(self, 0x9e, 0xffffu);
                }
            }
        }
        botw::abi::call<void>(0x031f9d70u, link_b.ptr(), 2u);
    }

    void* const equip_owner =
        botw::abi::call<void*>(0x03125ad0u, view->mAltHandle, detail::ptrOf(self->mActor));
    if (!isEquipOwnerActive(equip_owner))
        botw::abi::call<void>(0x0378a374u, detail::ptrOf(self->mActor), 0u);
}

BOTW_EXPORT(0x023fafd0, &StepDoubleLargeAttack::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x023fb0cc, &StepDoubleLargeAttack::destroy);
BOTW_EXPORT(0x023fc1d4, &enterStick);
BOTW_EXPORT(0x023fcb60, &calcStick);

BOTW_EXPORT(0x023faec8,
            &constructActionWithPad<StepDoubleLargeAttack, 0x100a9880u, 0x023f9d34u, 0x7cu>);

} // namespace uking::action
