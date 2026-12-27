// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Horse/Action/actionHorseSaddleDefaultAction.h"

#include <array>

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct Matrix34Buf {
    be<f32> m[12]{};
};

} // namespace

bool HorseSaddleDefaultAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fde8u, 0x10492cfcu, 0x102a8de8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102a8db8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102a8da8u>>(type);
}

void HorseSaddleDefaultAction::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x03798804u, detail::ptrOf(mActor), detail::fieldPtr(this, 0x10));
    detail::writeField<u8>(this, 0x1230, static_cast<u8>(0x10u));
}

void HorseSaddleDefaultAction::calc_() {
    void* actor = detail::ptrOf(mActor);
    if (detail::readGlobal<u32>(0x10486894u) == 0u) {
        detail::writeGlobal<u32>(0x10486894u, 1u);
        detail::writeGlobal<u32>(0x10486890u, 0x102a8df8u);
    }
    if (actor == nullptr ||
        detail::vcallAt<u32>(actor, 0xe8, 0x0c, detail::globalPtr(0x10486890u)) == 0u) {
        detail::setFailed(this);
        return;
    }

    void* horse = botw::abi::call<void*>(0x033047ccu, actor);
    void* rider_raw = botw::abi::call<void*>(0x0378de50u, detail::fieldPtr(actor, 0x548), 0u, 0u);
    if (detail::readGlobal<u32>(0x10485cd8u) == 0u) {
        detail::writeGlobal<u32>(0x10485cd8u, 1u);
        detail::writeGlobal<u32>(0x10485cdcu, 0x102a8dc8u);
    }
    void* rider = rider_raw;
    if (rider == nullptr ||
        detail::vcallAt<u32>(rider, 0xe8, 0x0c, detail::globalPtr(0x10485cdcu)) == 0u) {
        rider = nullptr;
    }

    auto constraintAt = [this](u32 idx) -> void* {
        const u32 count = detail::readField<u32>(this, 0x28);
        void* base = detail::readPtr(this, 0x2c);
        return (idx < count) ? detail::fieldPtr(base, static_cast<s32>(idx * 0x80u)) : base;
    };

    u8 flags = detail::readField<u8>(this, 0x1230);
    if (horse == nullptr || detail::readPtr(horse, 0x330) == nullptr) {
        if ((flags & 1u) != 0u || (flags & 0x10u) != 0u) {
            botw::abi::call<void>(0x03859e7cu, detail::readPtr(this, 0x2c));
            for (u32 idx = 4u; idx < 36u; ++idx) {
                botw::abi::call<void>(0x03859e7cu, constraintAt(idx));
            }
            flags = static_cast<u8>(detail::readField<u8>(this, 0x1230) & ~1u);
            detail::writeField<u8>(this, 0x1230, flags);
        }
    } else if ((flags & 1u) == 0u || (flags & 0x10u) != 0u) {
        botw::GuestLocal<sead::SafeString> name_a(sead::SafeString::fromGuestAddr(0x102a8e7cu));
        botw::GuestLocal<sead::SafeString> name_b(sead::SafeString::fromGuestAddr(0x102a8e78u));
        botw::abi::call<u32>(0x03859eb8u, detail::readPtr(this, 0x2c), horse, name_a.ptr(), actor,
                             name_b.ptr(), detail::globalPtr(0x10549864u), 1u);

        const u32 count = detail::readField<u32>(this, 0x28);
        void* base = detail::readPtr(this, 0x2c);
        void* end = detail::fieldPtr(base, static_cast<s32>(count < 4u ? count * 0x80u : 0x200u));
        botw::GuestLocal<std::array<gptr<void>, 2>> pair{};
        (*pair)[0] = end;
        (*pair)[1] = base;
        botw::abi::call<void>(0x0385a734u, detail::fieldPtr(this, 0x10), horse, actor, pair.ptr(),
                              1u);

        flags = static_cast<u8>(detail::readField<u8>(this, 0x1230) | 1u);
        detail::writeField<u8>(this, 0x1230, flags);
    }

    if (rider == nullptr || detail::readPtr(rider, 0x330) == nullptr) {
        if ((flags & 2u) != 0u || (flags & 0x10u) != 0u) {
            botw::abi::call<void>(0x03859e7cu, constraintAt(1u));
            botw::abi::call<void>(0x03859e7cu, constraintAt(2u));
            botw::abi::call<void>(0x03859e7cu, constraintAt(3u));
            flags = static_cast<u8>(detail::readField<u8>(this, 0x1230) & 0xf1u);
        }
        detail::writeField<u8>(this, 0x1230, static_cast<u8>(flags & 0xefu));
        return;
    }

    if ((flags & 2u) == 0u || (flags & 0x10u) != 0u) {
        botw::GuestLocal<sead::SafeString> name_a(sead::SafeString::fromGuestAddr(0x102a8e60u));
        botw::GuestLocal<sead::SafeString> name_b(sead::SafeString::fromGuestAddr(0x102a8e9cu));
        botw::abi::call<u32>(0x03859eb8u, constraintAt(1u), rider, name_a.ptr(), actor,
                             name_b.ptr(), detail::globalPtr(0x10549864u), 0u);
        flags = static_cast<u8>(detail::readField<u8>(this, 0x1230) | 2u);
        detail::writeField<u8>(this, 0x1230, flags);
    }

    if (((flags & 4u) == 0u || (flags & 0x10u) != 0u) &&
        (detail::readField<u8>(actor, 0x55c) & 1u) != 0u) {
        botw::GuestLocal<Matrix34Buf> mtx{};
        void* rot_arg = detail::vcallAt<void*>(this, 0x0c, 0x104);
        botw::abi::call<void>(0x020225b4u, mtx.ptr(), rot_arg);
        void* pos_arg = detail::vcallAt<void*>(this, 0x0c, 0x10c);
        botw::GuestLocal<sead::Vector3f> pos_out{};
        botw::abi::call<void>(0x03c6fe08u, mtx.ptr(), pos_arg, pos_out.ptr());

        detail::writeField<u32>(mtx.ptr(), 0x0c, detail::readField<u32>(pos_out.ptr(), 0x0));
        detail::writeField<u32>(mtx.ptr(), 0x1c, detail::readField<u32>(pos_out.ptr(), 0x4));
        detail::writeField<u32>(mtx.ptr(), 0x2c, detail::readField<u32>(pos_out.ptr(), 0x8));

        botw::GuestLocal<sead::SafeString> name_a(sead::SafeString::fromGuestAddr(0x102a8e68u));
        botw::GuestLocal<sead::SafeString> name_b(sead::SafeString::fromGuestAddr(0x102a8e84u));
        botw::abi::call<u32>(0x03859eb8u, constraintAt(2u), rider, name_a.ptr(), actor,
                             name_b.ptr(), mtx.ptr(), 0u);
        flags = static_cast<u8>(detail::readField<u8>(this, 0x1230) | 4u);
        detail::writeField<u8>(this, 0x1230, flags);
    } else if (((flags & 4u) != 0u || (flags & 0x10u) != 0u) &&
               (detail::readField<u8>(actor, 0x55c) & 1u) == 0u) {
        botw::abi::call<void>(0x03859e7cu, constraintAt(2u));
        flags = static_cast<u8>(detail::readField<u8>(this, 0x1230) & ~4u);
        detail::writeField<u8>(this, 0x1230, flags);
    }

    if (((flags & 8u) == 0u || (flags & 0x10u) != 0u) &&
        (detail::readField<u8>(actor, 0x55c) & 2u) != 0u) {
        botw::GuestLocal<Matrix34Buf> mtx{};
        void* rot_arg = detail::vcallAt<void*>(this, 0x0c, 0x104);
        botw::abi::call<void>(0x020225b4u, mtx.ptr(), rot_arg);
        void* pos_arg = detail::vcallAt<void*>(this, 0x0c, 0x10c);
        botw::GuestLocal<sead::Vector3f> pos_out{};
        botw::abi::call<void>(0x03c6fe08u, mtx.ptr(), pos_arg, pos_out.ptr());

        mtx->m[3] = -static_cast<f32>(pos_out->x);
        mtx->m[7] = -static_cast<f32>(pos_out->y);
        mtx->m[11] = -static_cast<f32>(pos_out->z);

        botw::GuestLocal<sead::SafeString> name_a(sead::SafeString::fromGuestAddr(0x102a8e70u));
        botw::GuestLocal<sead::SafeString> name_b(sead::SafeString::fromGuestAddr(0x102a8e90u));
        botw::abi::call<u32>(0x03859eb8u, constraintAt(3u), rider, name_a.ptr(), actor,
                             name_b.ptr(), mtx.ptr(), 0u);
        flags = static_cast<u8>(detail::readField<u8>(this, 0x1230) | 8u);
        detail::writeField<u8>(this, 0x1230, static_cast<u8>(flags & 0xefu));
        return;
    }

    if (((flags & 8u) != 0u || (flags & 0x10u) != 0u) &&
        (detail::readField<u8>(actor, 0x55c) & 2u) == 0u) {
        botw::abi::call<void>(0x03859e7cu, constraintAt(3u));
        flags = static_cast<u8>(detail::readField<u8>(this, 0x1230) & 0xe7u);
        detail::writeField<u8>(this, 0x1230, flags);
        return;
    }

    detail::writeField<u8>(this, 0x1230, static_cast<u8>(flags & 0xefu));
}

BOTW_EXPORT(0x032cfbf0, &HorseSaddleDefaultAction::enter_);
BOTW_EXPORT(0x032cfc2c, &HorseSaddleDefaultAction::calc_);
BOTW_EXPORT(0x032d0314, &HorseSaddleDefaultAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
