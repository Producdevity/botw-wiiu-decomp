// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiPriestBossNormalReaction.h"

#include <array>

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"
#include "Game/Actor/Action/actionCommon.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

void changeChildQuickRecover(PriestBossNormalReaction* self, u32 flag_val) {
    botw::GuestLocal<std::array<u8, sizeof(ksys::act::ai::InlineParamPack)>> pack_buf{};
    void* pack = pack_buf.ptr()->data();
    botw::abi::call<void>(0x0420cbd8u, pack, 0x20u, 0x34u, 0x02833ec8u);
    detail::writeField<u32>(pack, 0x680, 0u);
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x101413a0u));
    botw::abi::call<void>(0x030ec860u, pack, flag_val, key.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, detail::globalPtr(0x101413c0u), pack);
    botw::abi::call<void>(0x0420cd64u, pack, 0x20u, 0x34u, 0x02833f64u, 0u, 0u);
}

void* castMetaAIUnit(void* unit) {
    if (detail::readGlobal<u32>(0x10486fbcu) == 0u) {
        detail::writeGlobal<u32>(0x10486fbcu, 1u);
        detail::writeGlobal<u32>(0x1048712cu, 0x101412d8u);
    }
    if (unit != nullptr &&
        detail::vcallAt<u32>(unit, 0x0, 0x0c, detail::globalPtr(0x1048712cu)) == 0u) {
        return nullptr;
    }
    return unit;
}

} // namespace

void PriestBossNormalReaction::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x025a1ce8u, this, params);
    if (auto* dmg = virtualCall<void*>(rawPtr(mActor), 0xe8u, 126u))
        virtualCall<void>(dmg, 0x1cu, 10u, 0u, mField48);
    mField6d = 0u;
    *rawPtr(mPriestBossUrbosasFuryEShock_a) = false;
}

void PriestBossNormalReaction::calc_() {
    botw::abi::call<void>(0x025a0444u, this);

    if (detail::readField<u8>(this, 0x6c) == 0u) {
        void* comp = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x3fc);
        if (detail::readGlobal<u32>(0x10486254u) == 0u) {
            detail::writeGlobal<u32>(0x10486254u, 1u);
            detail::writeGlobal<u32>(0x10486510u, 0x10141318u);
        }
        if (comp != nullptr &&
            detail::vcallAt<u32>(comp, 0x1c, 0x0c, detail::globalPtr(0x10486510u)) != 0u &&
            detail::vcallAt<s32>(comp, 0x1c, 0x24) > 0 &&
            detail::vcallAt<u32>(comp, 0x1c, 0x4c, 0x16u) != 0u) {
            detail::writeField<u8>(this, 0x6c, 1u);
        }
    }

    botw::abi::call<void>(0x0283343cu, this);

    void* unit = castMetaAIUnit(detail::readPtr<void>(detail::ptrOf(mPriestBossMetaAIUnit_a), 0x0));
    if (unit != nullptr) {
        void* unit_checked =
            castMetaAIUnit(detail::readPtr<void>(detail::ptrOf(mPriestBossMetaAIUnit_a), 0x0));
        if ((detail::readField<u32>(unit_checked, 0x64) & 0x10000u) != 0u) {
            mField6d = 1u;
        }
    }

    if (detail::readField<u8>(detail::ptrOf(mIsUseQuickRecover_s), 0x0) == 0u || mField6d == 0u) {
        return;
    }

    bool is_target_child = true;
    botw::GuestLocal<sead::SafeString> child_a(sead::SafeString::fromGuestAddr(0x10141380u));
    if (botw::abi::call<u32>(0x037b82e8u, this, child_a.ptr()) == 0u) {
        botw::GuestLocal<sead::SafeString> child_b(sead::SafeString::fromGuestAddr(0x101413b0u));
        if (botw::abi::call<u32>(0x037b82e8u, this, child_b.ptr()) == 0u) {
            is_target_child = false;
        }
    }
    if (!is_target_child) {
        return;
    }

    if (detail::readGlobal<u32>(0x104867bcu) == 0u) {
        detail::writeGlobal<u32>(0x104867bcu, 1u);
        detail::writeGlobal<u32>(0x104867b8u, 0x10141348u);
    }
    void* actor = detail::ptrOf(mActor);
    if (actor != nullptr &&
        detail::vcallAt<u32>(actor, 0xe8, 0x0c, detail::globalPtr(0x104867b8u)) == 0u) {
        actor = nullptr;
    }
    const u32 sub_obj = detail::readField<u32>(actor, 0x550);
    if (botw::abi::call<u32>(0x02b0bd8cu, sub_obj) == 0u) {
        const auto* cur_as = botw::abi::call<const sead::SafeString*>(
            0x0370e458u, detail::readPtr<void>(detail::ptrOf(mActor), 0x394), 0u, 0u);
        botw::GuestLocal<sead::SafeString> target_as(sead::SafeString::fromGuestAddr(0x10141390u));
        if (cur_as->isEqual(*target_as)) {
            mField6d = 0u;
            changeChildQuickRecover(this, 0u);
        }
    } else if (botw::abi::call<u32>(0x02b0c8e4u, sub_obj) != 0u) {
        mField6d = 0u;
        changeChildQuickRecover(this, 1u);
    }
}

void PriestBossNormalReaction::loadParams_() {
    botw::abi::call<void>(0x025a1c34u, this); // uking::ai::EnemyDefaultReaction::loadParams_
    getStaticParam(&mIsUseQuickRecover_s, "IsUseQuickRecover");
    getAITreeVariable(&mPriestBossUrbosasFuryEShock_a, "PriestBossUrbosasFuryEShock");
    getAITreeVariable(&mPriestBossMetaAIUnit_a, "PriestBossMetaAIUnit");
}

bool PriestBossNormalReaction::init_(sead::Heap* heap) { return true; }

bool PriestBossNormalReaction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d4bcu, 0x1048d4c0u, 0x101412e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b1d4u, 0x1048b1d8u, 0x10141290u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10141280u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10141270u>>(type);
}

BOTW_EXPORT(0x02833578, &PriestBossNormalReaction::enter_);
BOTW_EXPORT(0x028335e8, &PriestBossNormalReaction::calc_);
BOTW_EXPORT(0x02833aec, &PriestBossNormalReaction::loadParams_);

BOTW_EXPORT(0x02833570, &PriestBossNormalReaction::init_);
BOTW_EXPORT(0x02834020, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02834070, &PriestBossNormalReaction::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
