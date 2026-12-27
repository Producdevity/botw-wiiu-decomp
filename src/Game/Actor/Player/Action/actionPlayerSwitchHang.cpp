// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerSwitchHang.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

namespace {

u32 lookupSwitchHangAtan(f32 ratio) { return botw::abi::call<u32>(0x030ab9a0u, ratio); }

u32 computeSwitchHangYaw(f32 dx, f32 dz, f32 zero_f) {
    if (dz == zero_f && dx == zero_f)
        return 0u;
    if (!(dz < zero_f)) {
        if (!(dx < zero_f)) {
            if (!(dz < dx))
                return lookupSwitchHangAtan(dx / dz);
            return 0x40000000u - lookupSwitchHangAtan(dz / dx);
        }
        if (!(dz < -dx))
            return static_cast<u32>(-static_cast<s32>(lookupSwitchHangAtan(-(dx / dz))));
        return 0xc0000000u + lookupSwitchHangAtan(-(dz / dx));
    }
    if (!(dx < zero_f)) {
        if (!(-dz < dx))
            return 0x80000000u - lookupSwitchHangAtan(-(dx / dz));
        return 0x40000000u + lookupSwitchHangAtan(-(dz / dx));
    }
    if (!(dz > dx))
        return 0x80000000u + lookupSwitchHangAtan(dx / dz);
    return 0xc0000000u - lookupSwitchHangAtan(dz / dx);
}

} // namespace

void PlayerSwitchHang::enter_(ksys::act::ai::InlineParamPack* params) {
    using SwitchActorTypeNode =
        sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x101daf3cu>;

    PlayerAction::enter_(params);

    void* actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x8dc, detail::readField<u32>(actor, 0x8dc) | 0x40u);
    botw::abi::call<void>(0x02d69d08u, detail::ptrOf(mActor));

    const u32 zero_bits = detail::readGlobal<u32>(0x101daf6cu);
    const f32 zero_f = detail::readGlobal<f32>(0x101daf6cu);
    actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x1ae4, zero_bits);
    detail::writeField<u32>(actor, 0x1ae8, zero_bits);

    if (void* model = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor))) {
        botw::abi::call<void>(0x0344ae90u, model, detail::globalPtr(0x10549dd0u));
    }

    botw::abi::call<void>(0x02d97c40u, detail::ptrOf(mActor), 0u, 0u);
    const f32 blend_time = detail::readGlobal<f32>(0x101daf70u);
    botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor), detail::globalPtr(0x101daf74u), 1u,
                          blend_time);

    void* target = botw::abi::call<void*>(0x0378de50u,
                                          detail::fieldPtr(detail::ptrOf(mActor), 0x101c), 0u, 0u);
    const auto* rtti = SwitchActorTypeNode::get();
    if (target == nullptr || !detail::vcallAt<bool>(target, 0xe8, 0xc, rtti)) {
        target = nullptr;
    }

    const f32 dz = detail::readField<f32>(target, 0x220);
    const f32 dx = detail::readField<f32>(target, 0x200);
    const u32 yaw = computeSwitchHangYaw(dx, dz, zero_f);

    botw::GuestLocal<be<u32>> cur_yaw{};
    botw::abi::call<void>(0x02d5a5d8u, detail::ptrOf(mActor), cur_yaw.ptr());
    const s64 diff = static_cast<s64>(static_cast<u64>(static_cast<u32>(*cur_yaw))) -
                     static_cast<s64>(static_cast<u64>(yaw));
    const s64 abs_diff = botw::abi::call<s64>(0x037cd5bcu, diff);

    actor = detail::ptrOf(mActor);
    const u32 dir_offset = (abs_diff <= 0x40000000LL) ? 0u : 0x80000000u;
    detail::writeField<u32>(actor, 0x12ec, dir_offset);

    actor = detail::ptrOf(mActor);
    const u32 mask = detail::readGlobal<u32>(0x1031c9f4u);
    const u32 target_yaw = (yaw + detail::readField<u32>(actor, 0x12ec)) & mask;
    detail::writeField<u32>(actor, 0x1694, target_yaw);

    botw::abi::call<void>(0x02d5a5d8u, detail::ptrOf(mActor), cur_yaw.ptr());
    actor = detail::ptrOf(mActor);
    botw::GuestLocal<be<u32>> delta_yaw(
        (detail::readField<u32>(actor, 0x1694) - static_cast<u32>(*cur_yaw)) & mask);
    botw::abi::call<void>(0x02d69c5cu, actor, delta_yaw.ptr());
    botw::abi::call<void>(0x02d66930u, detail::ptrOf(mActor),
                          detail::fieldPtr(detail::ptrOf(mActor), 0x1694));
}

bool PlayerSwitchHang::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490080u, 0x10491124u, 0x101daf5cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101daf4cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101daf2cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101daf1cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101daf0cu>>(type);
}

void PlayerSwitchHang::calc_() {
    using SwitchActorTypeNode =
        sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x101daf3cu>;

    void* actor = detail::ptrOf(mActor);
    void* target = botw::abi::call<void*>(0x0378de50u, detail::fieldPtr(actor, 0x101c), 0u, 0u);
    const auto* rtti = SwitchActorTypeNode::get();
    if (target == nullptr || !detail::vcallAt<bool>(target, 0xe8, 0xc, rtti)) {
        detail::setFinished(this);
        return;
    }

    void* target_ref = botw::abi::call<void*>(
        0x0378de50u, detail::fieldPtr(detail::ptrOf(mActor), 0x101c), 0u, 0u);
    if (target_ref == nullptr ||
        !detail::vcallAt<bool>(target_ref, 0xe8, 0xc, SwitchActorTypeNode::get())) {
        target_ref = nullptr;
    }
    botw::abi::call<void>(0x02ce7384u, this, detail::fieldPtr(target_ref, 0x1f8));

    void* sub394 = detail::readPtr(detail::ptrOf(mActor), 0x394);
    if (botw::abi::call<bool>(0x0370e3bcu, sub394, 0u, 0u)) {
        botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor), detail::globalPtr(0x101daf84u),
                              1u, detail::readGlobal<f32>(0x101daf70u));
    } else {
        botw::GuestLocal<sead::SafeString> expected(sead::SafeString::fromGuestAddr(0x101daf84u));
        const auto* cur_as = botw::abi::call<const sead::SafeString*>(
            0x0370e458u, detail::readPtr(detail::ptrOf(mActor), 0x394), 0u, 0u);
        cur_as->callAssureTermination();
        cur_as->callAssureTermination();
        expected->callAssureTermination();

        const char* a = detail::ptrOf(cur_as->mStringTop);
        const char* b = detail::ptrOf(expected->mStringTop);
        bool equal = (a == b);
        if (!equal) {
            const u8 nul = detail::readGlobal<u8>(0x10263a00u);
            for (u32 i = 0; i < 0x80001u; ++i) {
                const u8 ca = static_cast<u8>(a[i]);
                const u8 cb = static_cast<u8>(b[i]);
                if (ca != cb)
                    break;
                if (ca == nul) {
                    equal = true;
                    break;
                }
            }
        }
        if (equal && detail::readField<s32>(detail::ptrOf(mActor), 0x16dc) == 1) {
            detail::writeField<u8>(this, 0x10, static_cast<u8>(1u));
        }
    }

    botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
}

bool PlayerSwitchHang::isChangeable() const { return static_cast<u8>(mChangeableFlag) != 0; }

BOTW_EXPORT(0x02ce6ef0, &PlayerSwitchHang::enter_);
BOTW_EXPORT(0x02ce75ec, &PlayerSwitchHang::calc_);
BOTW_EXPORT(0x02ce7c7c, &PlayerSwitchHang::isChangeable);
BOTW_EXPORT(0x02ce7ae8, &PlayerSwitchHang::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02ce7c28, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02ce6e8c, &constructActionWithPad<PlayerSwitchHang, 0x101dafa4u, 0x02c6430cu, 0x4u>);

} // namespace uking::action
