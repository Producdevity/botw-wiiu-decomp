// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Horse/Action/actionHorseReinsDefaultAction.h"

#include <array>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

namespace {

void* getReinsConstraintEntry(const HorseReinsDefaultAction* self, u32 idx) {
    auto* base = detail::readPtr<u8>(self, 0x2c);
    if (idx < detail::readField<u32>(self, 0x28))
        return detail::addOffset(base, static_cast<s32>(idx * 0x80u));
    return base;
}

void setupReinsConstraint(void* entry, void* actor_a, u32 name_a_addr, void* actor_b,
                          u32 name_b_addr, void* mtx, u32 flag) {
    botw::GuestLocal<sead::SafeString> name_a(sead::SafeString::fromGuestAddr(name_a_addr));
    botw::GuestLocal<sead::SafeString> name_b(sead::SafeString::fromGuestAddr(name_b_addr));
    botw::abi::call<u32>(0x03859eb8u, entry, actor_a, name_a.ptr(), actor_b, name_b.ptr(), mtx,
                         flag);
}

void buildLeftReinMtx(void* mtx) {
    botw::abi::call<void>(0x020225b4u, mtx, detail::globalPtr(0x1054d340u));
    detail::writeField<u32>(mtx, 0x0c, detail::readGlobal<u32>(0x1054d34cu));
    detail::writeField<u32>(mtx, 0x1c, detail::readGlobal<u32>(0x1054d350u));
    detail::writeField<u32>(mtx, 0x2c, detail::readGlobal<u32>(0x1054d354u));
}

void buildRightReinMtx(void* mtx, f32 pi_val) {
    botw::GuestLocal<sead::Vector3f> rot;
    rot->x = -detail::readGlobal<f32>(0x1054d340u) - pi_val;
    rot->y = -detail::readGlobal<f32>(0x1054d344u);
    detail::writeField<u32>(rot.ptr(), 0x8, detail::readGlobal<u32>(0x1054d348u));
    botw::abi::call<void>(0x020225b4u, mtx, rot.ptr());
    detail::writeField<u32>(mtx, 0x0c, detail::readGlobal<u32>(0x1054d34cu));
    detail::writeField<u32>(mtx, 0x1c, detail::readGlobal<u32>(0x1054d350u));
    detail::writeField<f32>(mtx, 0x2c, -detail::readGlobal<f32>(0x1054d354u));
}

} // namespace

bool HorseReinsDefaultAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fde0u, 0x10492cf4u, 0x102a89a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102a8970u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102a8960u>>(type);
}

void HorseReinsDefaultAction::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    auto* gval_1 = detail::readGlobalPtr(0x10486894u);
    if (gval_1 != nullptr) {
        if (detail::ptrOf(mActor) == nullptr) {
            botw::abi::call<void>(0x03798804u, detail::ptrOf(mActor), detail::fieldPtr(this, 0x10));
            detail::writeField<u8>(this, 0xa70, static_cast<u8>(0x10u));
            return;
        }
        u32 res_2 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x10486890u));
        if (res_2 == 0) {
            botw::abi::call<void>(0x03798804u, detail::ptrOf(mActor), detail::fieldPtr(this, 0x10));
            detail::writeField<u8>(this, 0xa70, static_cast<u8>(0x10u));
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            botw::abi::call<void>(0x03798804u, detail::ptrOf(mActor), detail::fieldPtr(this, 0x10));
            detail::writeField<u8>(this, 0xa70, static_cast<u8>(0x10u));
            return;
        }
        u32 res_3 = botw::abi::call<u32>(0x033047ccu, detail::ptrOf(mActor));
        if (res_3 == 0) {
            botw::abi::call<void>(0x03798804u, detail::ptrOf(mActor), detail::fieldPtr(this, 0x10));
            detail::writeField<u8>(this, 0xa70, static_cast<u8>(0x10u));
            return;
        }
        botw::abi::call<void>(0x032cd754u, detail::fieldPtr(this, 0x10), detail::ptrOf(mActor),
                              res_3);
        botw::abi::call<void>(0x03798804u, detail::ptrOf(mActor), detail::fieldPtr(this, 0x10));
        detail::writeField<u8>(this, 0xa70, static_cast<u8>(0x10u));
        return;
    } else {
        detail::writeGlobal<u32>(0x10486894u, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x10486890u, static_cast<u32>(0x102a89b0u));
        if (detail::ptrOf(mActor) == nullptr) {
            botw::abi::call<void>(0x03798804u, detail::ptrOf(mActor), detail::fieldPtr(this, 0x10));
            detail::writeField<u8>(this, 0xa70, static_cast<u8>(0x10u));
            return;
        }
        u32 res_4 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x10486890u));
        if (res_4 == 0) {
            botw::abi::call<void>(0x03798804u, detail::ptrOf(mActor), detail::fieldPtr(this, 0x10));
            detail::writeField<u8>(this, 0xa70, static_cast<u8>(0x10u));
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            botw::abi::call<void>(0x03798804u, detail::ptrOf(mActor), detail::fieldPtr(this, 0x10));
            detail::writeField<u8>(this, 0xa70, static_cast<u8>(0x10u));
            return;
        }
        u32 res_5 = botw::abi::call<u32>(0x033047ccu, detail::ptrOf(mActor));
        if (res_5 == 0) {
            botw::abi::call<void>(0x03798804u, detail::ptrOf(mActor), detail::fieldPtr(this, 0x10));
            detail::writeField<u8>(this, 0xa70, static_cast<u8>(0x10u));
            return;
        }
        botw::abi::call<void>(0x032cd754u, detail::fieldPtr(this, 0x10), detail::ptrOf(mActor),
                              res_5);
        botw::abi::call<void>(0x03798804u, detail::ptrOf(mActor), detail::fieldPtr(this, 0x10));
        detail::writeField<u8>(this, 0xa70, static_cast<u8>(0x10u));
        return;
    }
}

void HorseReinsDefaultAction::calc_() {
    void* actor = detail::ptrOf(mActor);
    if (detail::readGlobal<u32>(0x10486894u) == 0u) {
        detail::writeGlobal<u32>(0x10486894u, 1u);
        detail::writeGlobal<u32>(0x10486890u, 0x102a89b0u);
    }

    if (actor == nullptr ||
        detail::vcallAt<u32>(actor, 0xe8, 0x0c, detail::globalPtr(0x10486890u)) == 0u ||
        actor == nullptr) {
        setFailed();
        return;
    }

    void* horse = botw::abi::call<void*>(0x033047ccu, actor);
    void* rider = botw::abi::call<void*>(0x0378de50u, detail::fieldPtr(actor, 0x548), 0u, 0u);
    if (detail::readGlobal<u32>(0x10485cd8u) == 0u) {
        detail::writeGlobal<u32>(0x10485cd8u, 1u);
        detail::writeGlobal<u32>(0x10485cdcu, 0x102a8980u);
    }
    if (rider != nullptr &&
        detail::vcallAt<u32>(rider, 0xe8, 0x0c, detail::globalPtr(0x10485cdcu)) == 0u) {
        rider = nullptr;
    }

    u8 flags = detail::readField<u8>(this, 0xa70);
    if (horse != nullptr && detail::readPtr(horse, 0x330) != nullptr) {
        if ((flags & 1u) != 1u || (flags & 0x10u) != 0u) {
            setupReinsConstraint(detail::readPtr(this, 0x2c), horse, 0x102a8a38u, actor,
                                 0x102a8a34u, detail::globalPtr(0x10549864u), 1u);

            const u32 count = detail::readField<u32>(this, 0x28);
            const u32 base_addr = detail::readField<u32>(this, 0x2c);
            const u32 end_addr = base_addr + (count < 4u ? count * 0x80u : 0x200u);
            botw::GuestLocal<std::array<be<u32>, 2>> pair;
            detail::writeField<u32>(pair.ptr(), 0x0, end_addr);
            detail::writeField<u32>(pair.ptr(), 0x4, base_addr);
            botw::abi::call<void>(0x0385a734u, detail::fieldPtr(this, 0x10), horse, actor,
                                  pair.ptr(), 1u);

            flags = static_cast<u8>(detail::readField<u8>(this, 0xa70) | 1u);
            detail::writeField<u8>(this, 0xa70, flags);
        }
    } else if ((flags & 1u) != 0u || (flags & 0x10u) != 0u) {
        botw::abi::call<void>(0x03859e7cu, detail::readPtr(this, 0x2c));
        for (u32 idx = 4u; idx < 20u; ++idx) {
            botw::abi::call<void>(0x03859e7cu, getReinsConstraintEntry(this, idx));
        }
        flags = static_cast<u8>(detail::readField<u8>(this, 0xa70) & 0xfeu);
        detail::writeField<u8>(this, 0xa70, flags);
    }

    const f32 pi_val = detail::readGlobal<f32>(0x102a8a28u);
    botw::GuestLocal<std::array<be<u32>, 12>> mtx;

    if (rider != nullptr && detail::readPtr(rider, 0x330) != nullptr) {
        if (((flags >> 1u) & 1u) != 1u || (flags & 0x10u) != 0u) {
            flags = static_cast<u8>(flags | 2u);
            detail::writeField<u8>(this, 0xa70, flags);
        }

        const u8 actor_flags = detail::readField<u8>(actor, 0x55c);
        if ((((flags >> 2u) & 1u) != 1u || (flags & 0x10u) != 0u) && (actor_flags & 1u) != 0u) {
            setupReinsConstraint(getReinsConstraintEntry(this, 1u), rider, 0x102a8a58u, actor,
                                 0x102a8a40u, detail::globalPtr(0x10549864u), 0u);
            flags = static_cast<u8>(detail::readField<u8>(this, 0xa70) | 4u);
            detail::writeField<u8>(this, 0xa70, flags);
        } else if (((flags & 4u) != 0u || (flags & 0x10u) != 0u) && (actor_flags & 1u) == 0u) {
            if (horse == nullptr) {
                botw::abi::call<void>(0x03859e7cu, getReinsConstraintEntry(this, 1u));
            } else {
                buildLeftReinMtx(mtx.ptr());
                setupReinsConstraint(getReinsConstraintEntry(this, 1u), horse, 0x102a8a2cu, actor,
                                     0x102a8a40u, mtx.ptr(), 0u);
            }
            flags = static_cast<u8>(detail::readField<u8>(this, 0xa70) & 0xfbu);
            detail::writeField<u8>(this, 0xa70, flags);
        }

        const u8 actor_flags_2 = detail::readField<u8>(actor, 0x55c);
        if ((((flags >> 3u) & 1u) != 1u || (flags & 0x10u) != 0u) && (actor_flags_2 & 2u) != 0u) {
            setupReinsConstraint(getReinsConstraintEntry(this, 2u), rider, 0x102a8a64u, actor,
                                 0x102a8a4cu, detail::globalPtr(0x10549864u), 0u);
            flags = static_cast<u8>((detail::readField<u8>(this, 0xa70) | 8u) & 0xefu);
            detail::writeField<u8>(this, 0xa70, flags);
            return;
        }
        if (((flags & 8u) != 0u || (flags & 0x10u) != 0u) && (actor_flags_2 & 2u) == 0u) {
            if (horse == nullptr) {
                botw::abi::call<void>(0x03859e7cu, getReinsConstraintEntry(this, 2u));
            } else {
                buildRightReinMtx(mtx.ptr(), pi_val);
                setupReinsConstraint(getReinsConstraintEntry(this, 2u), horse, 0x102a8a2cu, actor,
                                     0x102a8a4cu, mtx.ptr(), 0u);
            }
            flags = static_cast<u8>(detail::readField<u8>(this, 0xa70) & 0xe7u);
            detail::writeField<u8>(this, 0xa70, flags);
            return;
        }

        detail::writeField<u8>(this, 0xa70, static_cast<u8>(flags & 0xefu));
        return;
    }

    if ((flags & 2u) != 0u || (flags & 0x10u) != 0u) {
        botw::abi::call<void>(0x03859e7cu, getReinsConstraintEntry(this, 3u));
        if (horse == nullptr) {
            botw::abi::call<void>(0x03859e7cu, getReinsConstraintEntry(this, 1u));
            botw::abi::call<void>(0x03859e7cu, getReinsConstraintEntry(this, 2u));
        } else {
            buildLeftReinMtx(mtx.ptr());
            setupReinsConstraint(getReinsConstraintEntry(this, 1u), horse, 0x102a8a2cu, actor,
                                 0x102a8a40u, mtx.ptr(), 0u);
            buildRightReinMtx(mtx.ptr(), pi_val);
            setupReinsConstraint(getReinsConstraintEntry(this, 2u), horse, 0x102a8a2cu, actor,
                                 0x102a8a4cu, mtx.ptr(), 0u);
        }
        flags = static_cast<u8>(detail::readField<u8>(this, 0xa70) & 0xf1u);
    }

    detail::writeField<u8>(this, 0xa70, static_cast<u8>(flags & 0xefu));
}

BOTW_EXPORT(0x032cd7e8, &HorseReinsDefaultAction::enter_);
BOTW_EXPORT(0x032cd8a4, &HorseReinsDefaultAction::calc_);
BOTW_EXPORT(0x032ce548, &HorseReinsDefaultAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
