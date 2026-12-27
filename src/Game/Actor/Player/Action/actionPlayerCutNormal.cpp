// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerCutNormal.h"

#include "Game/Actor/Action/actionCommon.h"
#include <array>

namespace uking::action {

namespace {

struct CutOffActionParam {
    be<u32> field00{};
    be<u32> field04{};
    be<f32> field08{};
    be<f32> field0c{};
    be<s32> field10{};
    u8 flag14{};
    u8 pad15[3]{};
    be<u32> field18{};
    be<u32> field1c{};
    be<u32> field20{};
    be<u32> field24{};
    u8 flag28{};
    u8 pad29[3]{};
};
BOTW_CHECK_SIZE(CutOffActionParam, 0x2c);

u32 calcTargetAngle2D(f32 dx, f32 dz, f32 zero) {
    if (dz == zero && dx == zero) {
        return 0u;
    }
    if (!(dz < zero)) {
        if (!(dx < zero)) {
            if (!(dz < dx)) {
                return static_cast<u32>(botw::abi::call<s32>(0x030ab9a0u, dx / dz));
            }
            return 0x40000000u - static_cast<u32>(botw::abi::call<s32>(0x030ab9a0u, dz / dx));
        }
        if (!(dz < -dx)) {
            return static_cast<u32>(-botw::abi::call<s32>(0x030ab9a0u, -(dx / dz)));
        }
        return 0xc0000000u + static_cast<u32>(botw::abi::call<s32>(0x030ab9a0u, -(dz / dx)));
    }
    if (!(dx < zero)) {
        if (!(-dz < dx)) {
            return 0x80000000u - static_cast<u32>(botw::abi::call<s32>(0x030ab9a0u, -(dx / dz)));
        }
        return 0x40000000u + static_cast<u32>(botw::abi::call<s32>(0x030ab9a0u, -(dz / dx)));
    }
    if (!(dz > dx)) {
        return 0x80000000u + static_cast<u32>(botw::abi::call<s32>(0x030ab9a0u, dx / dz));
    }
    return 0xc0000000u - static_cast<u32>(botw::abi::call<s32>(0x030ab9a0u, dz / dx));
}

} // namespace

void PlayerCutNormal::calc_() {
    botw::abi::call<void>(0x02da4a04u, detail::ptrOf(mActor));

    auto* actor = detail::ptrOf(mActor);
    if (detail::readField<s32>(actor, 0x914) == 1 && detail::readField<s32>(actor, 0x19b0) == 2) {
        void* sub = botw::abi::call<void*>(0x0370edecu, detail::readPtr(actor, 0x394));
        const f32 rate = detail::readField<f32>(sub, 0x4);
        botw::abi::call<void>(0x02d68564u, detail::ptrOf(mActor), rate);
        actor = detail::ptrOf(mActor);
    }

    botw::abi::call<void>(0x02d7aa70u, actor);
    detail::vcallAt<void>(this, 0xc, 0x104);

    if (botw::abi::call<u32>(0x02d95d38u, detail::ptrOf(mActor)) != 0u) {
        detail::setFinished(this);
        return;
    }

    if (botw::abi::call<u32>(0x02da2328u, detail::ptrOf(mActor)) != 0u) {
        void* sub = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x314);
        if (detail::readField<u8>(sub, 0xc) != 0u) {
            detail::setFinished(this);
            return;
        }
    }

    botw::GuestLocal<sead::SafeString> anim_name(botw::global_ptr_at<const char, 0x10263a00u>());
    botw::GuestLocal<std::array<be<u32>, 2>> key_pair;
    (*key_pair)[0] = detail::readGlobal<u32>(0x101cada0u);
    (*key_pair)[1] = detail::readGlobal<u32>(0x101cada4u);
    const u32 has_hit =
        botw::abi::call<u32>(0x0370f324u, detail::readPtr(detail::ptrOf(mActor), 0x394), 3u,
                             anim_name.ptr(), 0u, 0u, key_pair.ptr(), 1u);
    const f32 cut_f = detail::readGlobal<f32>(0x101cae04u);

    if (has_hit != 0u) {
        botw::abi::call<void>(0x02da3470u, detail::ptrOf(mActor), anim_name.ptr());
        u32 flags = 0u;
        botw::GuestLocal<u8> out_flag;
        *out_flag = 0u;
        if (botw::abi::call<u32>(0x02c722ecu, this) != 0u) {
            *out_flag = static_cast<u8>(*out_flag | 2u);
            flags = 2u;
        }
        if (botw::abi::call<u32>(0x02c72330u, this) != 0u) {
            flags |= 0x200000u;
        }
        actor = detail::ptrOf(mActor);
        const u32 weapon_idx = botw::abi::call<u32>(0x02da588cu, actor);
        const f32 ratio = botw::abi::call<f32>(0x02c72348u, this);
        botw::abi::call<void>(0x0294d048u, actor, weapon_idx, flags, anim_name.ptr(),
                              out_flag.ptr(), 1u, 1u, 0u, 1u, ratio, cut_f);
    } else {
        botw::GuestLocal<std::array<be<u32>, 2>> key_pair2;
        (*key_pair2)[0] = detail::readGlobal<u32>(0x101cada8u);
        (*key_pair2)[1] = detail::readGlobal<u32>(0x101cadacu);
        if (botw::abi::call<u32>(0x0370f324u, detail::readPtr(detail::ptrOf(mActor), 0x394), 3u, 0u,
                                 0u, 0u, key_pair2.ptr(), 1u) != 0u) {
            actor = detail::ptrOf(mActor);
            const u32 weapon_idx = botw::abi::call<u32>(0x02da588cu, actor);
            botw::GuestLocal<CutOffActionParam> off{};
            off->field00 = 1u;
            off->field04 = 0u;
            off->field08 = cut_f;
            off->field0c = cut_f;
            off->field10 = -1;
            off->flag14 = 0u;
            off->field18 = 1u;
            off->field1c = 1u;
            off->field20 = 0u;
            off->field24 = 1u;
            off->flag28 = 0u;
            botw::abi::call<void>(0x0294cbccu, actor, weapon_idx, off.ptr());
        }
    }

    const f32 cut_speed_f = detail::readGlobal<f32>(0x101cae14u);
    actor = detail::ptrOf(mActor);
    if (detail::readField<u8>(actor, 0x12aa) == 0u) {
        if (detail::readField<u8>(actor, 0x900) != 0u) {
            botw::abi::call<void>(0x02d4dfb0u, actor);
        } else if (detail::readField<u8>(actor, 0x12a9) != 0u) {
            botw::abi::call<void>(0x02d4db2cu, actor, detail::fieldPtr(actor, 0x12f0), -1, -1,
                                  cut_speed_f);
        } else {
            botw::GuestLocal<std::array<be<u32>, 2>> key_pair3;
            (*key_pair3)[0] = detail::readGlobal<u32>(0x101cad98u);
            (*key_pair3)[1] = detail::readGlobal<u32>(0x101cad9cu);
            if (botw::abi::call<u32>(0x0370f324u, detail::readPtr(actor, 0x394), 0x15u, 0u, 0u, 0u,
                                     key_pair3.ptr(), 1u) == 0u) {
                actor = detail::ptrOf(mActor);
                if (detail::readField<u8>(actor, 0x12a8) != 0u &&
                    detail::readGlobal<f32>(0x101cae50u) < detail::readField<f32>(actor, 0x12fc)) {
                    const f32 dx = detail::readField<f32>(actor, 0x12c8) -
                                   detail::readField<f32>(actor, 0x1238);
                    const f32 dz = detail::readField<f32>(actor, 0x12d0) -
                                   detail::readField<f32>(actor, 0x1240);
                    const f32 zero = detail::readGlobal<f32>(0x101cae10u);
                    botw::GuestLocal<be<u32>> target_angle;
                    *target_angle = calcTargetAngle2D(dx, dz, zero);
                    botw::abi::call<void>(0x02d68bacu, actor, target_angle.ptr(),
                                          detail::readField<u32>(actor, 0x12ec));
                    botw::abi::call<void>(0x037924b4u,
                                          detail::fieldPtr(detail::ptrOf(mActor), 0x12fc));
                }
            }
        }
    }

    if (botw::abi::call<u32>(0x02c19940u, detail::ptrOf(mActor)) != 0u) {
        actor = detail::ptrOf(mActor);
        u8* param_mgr = detail::readPtr<u8>(detail::readPtr<u8>(actor, 0x39c), 0x78);
        const u32 count_a = detail::readField<u32>(param_mgr, 0x240);
        u8* arr_a = detail::readPtr<u8>(param_mgr, 0x244);
        if (count_a > 0x15u) {
            arr_a = detail::fieldPtr<u8>(arr_a, 0x54);
        }
        const f32 val_a = detail::readField<f32>(detail::readPtr<u8>(arr_a, 0), 0x61c);
        const u32 count_b = detail::readField<u32>(param_mgr, 0x240);
        u8* arr_b = detail::readPtr<u8>(param_mgr, 0x244);
        if (count_b > 0x15u) {
            arr_b = detail::fieldPtr<u8>(arr_b, 0x54);
        }
        const f32 val_b = detail::readField<f32>(detail::readPtr<u8>(arr_b, 0), 0x64c);
        const f32 prod = val_a * val_b;
        detail::writeField<f32>(actor, 0x17ec, cut_speed_f);
        detail::writeField<f32>(actor, 0x17e4, prod);
        detail::writeField<f32>(actor, 0x17e8, prod);
        actor = detail::ptrOf(mActor);
        detail::writeField<u32>(actor, 0x8e8, detail::readField<u32>(actor, 0x8e8) | 4u);
    }

    if (void* body = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor)); body != nullptr) {
        botw::GuestLocal<sead::Vector3f> pos;
        if (botw::abi::call<u32>(0x0344a538u, body, pos.ptr()) != 0u) {
            actor = detail::ptrOf(mActor);
            detail::writeField<u32>(actor, 0x12d4, detail::readField<u32>(pos.ptr(), 0x0));
            detail::writeField<u32>(actor, 0x12d8, detail::readField<u32>(pos.ptr(), 0x4));
            detail::writeField<u32>(actor, 0x12dc, detail::readField<u32>(pos.ptr(), 0x8));
        }
        actor = detail::ptrOf(mActor);
        botw::abi::call<void>(0x02d89598u, actor, 0u, detail::readField<f32>(actor, 0x12d8));
    }

    botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
    if (botw::abi::call<u32>(0x02d72a38u, detail::ptrOf(mActor), 0u, 0u) != 0u) {
        detail::setFinished(this);
    }
}

void PlayerCutNormal::loadParams_() {
    getStaticParam(&mAttackRatioNSwordS1_s, "AttackRatioNSwordS1");
    getStaticParam(&mAttackRatioNSwordS2_s, "AttackRatioNSwordS2");
    getStaticParam(&mAttackRatioNSwordS3_s, "AttackRatioNSwordS3");
    getStaticParam(&mAttackRatioLSwordS1_s, "AttackRatioLSwordS1");
    getStaticParam(&mAttackRatioLSwordS2_s, "AttackRatioLSwordS2");
    getStaticParam(&mAttackRatioLSwordS3_s, "AttackRatioLSwordS3");
    getStaticParam(&mAttackRatioSpearS1_s, "AttackRatioSpearS1");
    getStaticParam(&mAttackRatioSpearS2_s, "AttackRatioSpearS2");
    getStaticParam(&mAttackRatioSpearS3_s, "AttackRatioSpearS3");
    getStaticParam(&mAttackRatioSpearS4_s, "AttackRatioSpearS4");
    getStaticParam(&mAttackRatioSpearS5_s, "AttackRatioSpearS5");
    getStaticParam(&mSwordSearchFrame_s, "SwordSearchFrame");
    getStaticParam(&mSwordSearchAngle_s, "SwordSearchAngle");
}

bool PlayerCutNormal::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fea0u, 0x10490f1cu, 0x101cadf0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101cade0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101cadd0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101cadc0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101cadb0u>>(type);
}

bool PlayerCutNormal::isChangeable() const {
    u8 val_1 = detail::readField<u8>(this, 0x10);
    return (val_1) != 0;
}

BOTW_EXPORT(0x02c72de4, &PlayerCutNormal::calc_);
BOTW_EXPORT(0x02c73b5c, &PlayerCutNormal::isChangeable);
BOTW_EXPORT(0x02c73530, &PlayerCutNormal::loadParams_);

BOTW_EXPORT(0x02c739c8, &PlayerCutNormal::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c73b08, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
