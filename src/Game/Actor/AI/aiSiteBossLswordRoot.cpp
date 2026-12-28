// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSiteBossLswordRoot.h"

#include <bit>
#include <cmath>

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"
#include "Game/Actor/Action/actionCommon.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

using LswordEnemyTypeNode = sead::RuntimeTypeInfo::TypeNode<0x104867bcu, 0x104867b8u, 0x10156908u>;
using LswordBossTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10487aa4u, 0x10487aa0u, 0x10156918u>;
using LswordActorTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x101568c8u>;

constexpr u32 kOSBlockMoveAddr = 0x04004fd0u;

struct LswordParamPackLocal {
    be<u32> mFlags{};
    u8 mData[0xc4]{};
    be<u32> mVtable{};
};
BOTW_CHECK_SIZE(LswordParamPackLocal, 0xcc);
BOTW_CHECK_OFFSET(LswordParamPackLocal, mData, 0x04);
BOTW_CHECK_OFFSET(LswordParamPackLocal, mVtable, 0xc8);

void addLswordParam(void* pack_data, const void* value_ptr, u32 key_addr, u32 size, u32 type) {
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(key_addr));
    botw::abi::call<void>(0x031f9870u, pack_data, value_ptr, key.ptr(), size, type);
}

void initLswordPack(LswordParamPackLocal* pack) {
    pack->mFlags = 0u;
    pack->mVtable = 0x101568d8u;
    botw::abi::call<void>(0x031f9818u, pack->mData);
}

void registerLswordPart(void* parts_mgr, u32 key_addr, u32 actor_name_addr,
                        const LswordParamPackLocal* pack) {
    void* spawned = botw::abi::call<void*>(
        0x037b5cb8u, detail::readGlobalPtr(0x1047c2b8u), detail::globalPtr(actor_name_addr),
        detail::readPtr(detail::readGlobalPtr(0x10463f6cu), 0x10), pack, 1u, 0u);
    if (spawned == nullptr)
        return;
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(key_addr));
    botw::abi::call<void>(0x03126e5cu, parts_mgr, key.ptr(), spawned);
    detail::writeField<u32>(spawned, 0x364, detail::readField<u32>(spawned, 0x364) | 0x2000u);
}

void spawnLswordFlamePart(void* parts_mgr, sead::Heap* heap, u32 key_addr, u32 actor_name_addr,
                          u32 attack_power, u32 min_damage, u32 duration_bits, f32 scale) {
    botw::GuestLocal<sead::SafeString> entry_key(sead::SafeString::fromGuestAddr(key_addr));
    botw::abi::call<void>(0x03126af4u, parts_mgr, entry_key.ptr(), heap);

    botw::GuestLocal<LswordParamPackLocal> pack;
    initLswordPack(pack.ptr());

    botw::GuestLocal<be<u32>> atk_local(attack_power);
    addLswordParam(pack->mData, atk_local.ptr(), 0x101569b4u, 4u, 0u);

    botw::GuestLocal<be<u32>> duration_local(duration_bits);
    addLswordParam(pack->mData, duration_local.ptr(), 0x10156a00u, 4u, 2u);

    botw::abi::call<void>(0x037b55a4u, pack.ptr(), scale);

    botw::GuestLocal<be<u32>> min_dmg_local(min_damage);
    addLswordParam(pack->mData, min_dmg_local.ptr(), 0x101569c0u, 4u, 0u);

    registerLswordPart(parts_mgr, key_addr, actor_name_addr, pack.ptr());
}

void spawnLswordBigFireBallPart(void* parts_mgr, sead::Heap* heap, u32 key_addr, u32 attack_power,
                                u32 scale_time_bits, u32 shared_rate_bits, f32 scale,
                                u32 scale_max_bits, u32 min_damage, u32 mode_value, u32 add_attack,
                                const void* pos_offset, const void* rot_offset,
                                u32 move_speed_bits) {
    botw::GuestLocal<sead::SafeString> entry_key(sead::SafeString::fromGuestAddr(key_addr));
    botw::abi::call<void>(0x03126af4u, parts_mgr, entry_key.ptr(), heap);

    botw::GuestLocal<LswordParamPackLocal> pack;
    initLswordPack(pack.ptr());

    botw::GuestLocal<be<u32>> atk_local(attack_power);
    addLswordParam(pack->mData, atk_local.ptr(), 0x101569b4u, 4u, 0u);

    botw::GuestLocal<be<u32>> scale_time_local(scale_time_bits);
    addLswordParam(pack->mData, scale_time_local.ptr(), 0x10156a00u, 4u, 2u);

    botw::GuestLocal<be<u32>> shared_local(shared_rate_bits);
    addLswordParam(pack->mData, shared_local.ptr(), 0x1015699cu, 4u, 2u);

    botw::abi::call<void>(0x037b55a4u, pack.ptr(), scale);

    botw::GuestLocal<be<u32>> scale_max_local(scale_max_bits);
    addLswordParam(pack->mData, scale_max_local.ptr(), 0x10156a8cu, 4u, 2u);

    botw::GuestLocal<be<u32>> min_dmg_local(min_damage);
    addLswordParam(pack->mData, min_dmg_local.ptr(), 0x101569c0u, 4u, 0u);

    botw::GuestLocal<be<u32>> mode_local(mode_value);
    addLswordParam(pack->mData, mode_local.ptr(), 0x101569a4u, 4u, 0u);

    botw::GuestLocal<be<u32>> add_atk_local(add_attack);
    addLswordParam(pack->mData, add_atk_local.ptr(), 0x101569e8u, 4u, 0u);

    addLswordParam(pack->mData, pos_offset, 0x10156a38u, 12u, 4u);
    addLswordParam(pack->mData, rot_offset, 0x10156a44u, 12u, 4u);

    botw::GuestLocal<be<u32>> move_spd_local(move_speed_bits);
    addLswordParam(pack->mData, move_spd_local.ptr(), 0x101569acu, 4u, 2u);

    registerLswordPart(parts_mgr, key_addr, 0x10156a9cu, pack.ptr());
}

void copyLswordLabel(void* dest_string_obj, u32 src_addr) {
    botw::GuestLocal<sead::SafeString> src(sead::SafeString::fromGuestAddr(src_addr));
    void* dst_buf = detail::readPtr(dest_string_obj, 0x0c);
    detail::vcallAt<void>(src.ptr(), 0x04, 0x1c);
    void* src_buf = detail::readPtr(src.ptr(), 0x00);
    if (dst_buf == src_buf)
        return;

    detail::vcallAt<void>(src.ptr(), 0x04, 0x1c);
    const u8 nul = detail::readGlobal<u8>(0x10263a00u);
    s32 len = 0;
    if (detail::readField<u8>(src_buf, 0) != nul) {
        while (true) {
            ++len;
            if (len > 0x80000) {
                len = 0;
                break;
            }
            if (detail::readField<u8>(src_buf, len) == nul)
                break;
        }
    }
    const s32 cap = detail::readField<s32>(dest_string_obj, 0x14);
    if (len >= cap)
        len = cap - 1;
    botw::abi::call<void>(kOSBlockMoveAddr, dst_buf, src_buf, static_cast<u32>(len), 0u);
    detail::writeField<u8>(dst_buf, len, nul);
}

s32 adjustDifficultyTier(const void* boss, s32 tier) {
    if (boss == nullptr)
        return tier;
    const u32 state = detail::readField<u32>(boss, 0xedc);
    if (state - 4u < 4u)
        return 3;
    if (state - 8u < 4u)
        return 4;
    return tier;
}

s32 u32ScaledToS32(u32 value, f32 scale) {
    const f64 bias = detail::readGlobal<f64>(0x10156980u);
    const u64 bits = (static_cast<u64>(0x43300000u) << 32) | static_cast<u64>(value ^ 0x80000000u);
    const f32 as_float = static_cast<f32>(std::bit_cast<f64>(bits) - bias);
    return toS32(as_float * scale);
}

struct LswordLinkData {
    gptr<void> mBase{};
    be<s32> mIndex{};
    u8 mFlag8{};
};
BOTW_CHECK_OFFSET(LswordLinkData, mBase, 0x0);
BOTW_CHECK_OFFSET(LswordLinkData, mIndex, 0x4);
BOTW_CHECK_OFFSET(LswordLinkData, mFlag8, 0x8);

struct LswordLinkEntry {
    BOTW_PAD(0x0, 0x10);
    LswordLinkData mLink{};
};
BOTW_CHECK_OFFSET(LswordLinkEntry, mLink, 0x10);

struct LswordListNode {
    gptr<LswordListNode> mPrev{};
    gptr<LswordListNode> mNext{};
    gptr<LswordLinkEntry> mEntry{};
};
BOTW_CHECK_OFFSET(LswordListNode, mNext, 0x4);
BOTW_CHECK_OFFSET(LswordListNode, mEntry, 0x8);

struct LswordEnemyView {
    BOTW_PAD(0x0, 0xbf0);
    LswordListNode mHead{};
};
BOTW_CHECK_OFFSET(LswordEnemyView, mHead, 0xbf0);

struct LswordActorRefLocal {
    u8 mFlag0{};
    u8 mPad1[3]{};
    be<u32> mVal4{};
    u8 mFlag8{};
    u8 mPad9[3]{};
};
BOTW_CHECK_SIZE(LswordActorRefLocal, 0xc);

void releasePartActor(void* parts_mgr, u32 key_addr) {
    botw::GuestLocal<sead::SafeString> key_check(sead::SafeString::fromGuestAddr(key_addr));
    void* link_check = botw::abi::call<void*>(0x031271f0u, parts_mgr, key_check.ptr());
    if (!botw::abi::call<bool>(0x0378da88u, link_check))
        return;

    botw::GuestLocal<LswordActorRefLocal> ref;
    ref->mFlag8 = 0u;
    ref->mVal4 = 0u;
    ref->mFlag0 = 0u;

    botw::GuestLocal<sead::SafeString> key_lookup(sead::SafeString::fromGuestAddr(key_addr));
    auto* link = botw::abi::call<LswordLinkData*>(0x031271f0u, parts_mgr, key_lookup.ptr());
    if (static_cast<s32>(link->mIndex) != -1) {
        void* mgr = botw::abi::call<void*>(0x0378d87cu, rawPtr(link->mBase));
        void* target = botw::abi::call<void*>(0x0378d8dcu, rawPtr(link->mBase),
                                              static_cast<s32>(link->mIndex), link->mFlag8);
        if (target != nullptr) {
            target = dynamicCast<LswordActorTypeNode>(target, 0xe8u);
            botw::abi::call<void>(0x031f9dc0u, ref.ptr(), target);
        }
        if (mgr != nullptr)
            botw::abi::call<void>(0x030bb69cu, mgr);
    } else {
        botw::abi::call<void>(0x031f9dc0u, ref.ptr(), nullptr);
    }
    botw::abi::call<void>(0x030e0984u, ref.ptr(), 0u);
    botw::abi::call<void>(0x031f9d70u, ref.ptr(), 2u);
}

void removePartLink(void* parts_mgr, u32 key_addr) {
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(key_addr));
    botw::abi::call<void>(0x03126cb0u, parts_mgr, key.ptr());
}

} // namespace

void SiteBossLswordRoot::destroy(SiteBossLswordRoot* self, u32 flags) {
    if (self == nullptr)
        return;

#if BOTW_GUEST_LAYOUT
    self->mVtable = gptr<const void>::from_raw(0x10156c28u);
#endif

    auto* enemy = reinterpret_cast<LswordEnemyView*>(
        dynamicCast<LswordEnemyTypeNode>(rawPtr(self->mActor), 0xe8u));
    if (enemy != nullptr) {
        void* parts_mgr = &enemy->mHead;
        releasePartActor(parts_mgr, 0x10156928u);
        releasePartActor(parts_mgr, 0x10156964u);
        releasePartActor(parts_mgr, 0x10156934u);
        releasePartActor(parts_mgr, 0x1015694cu);
        removePartLink(parts_mgr, 0x10156928u);
        removePartLink(parts_mgr, 0x10156964u);
        removePartLink(parts_mgr, 0x10156934u);
        removePartLink(parts_mgr, 0x1015694cu);
    }

    botw::abi::call<void>(0x028c5388u, self, 0u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(ksys::act::ai::ActionBase::kOperatorDelete, self);
}

bool SiteBossLswordRoot::init_(sead::Heap* heap) {
    if (!botw::abi::call<bool>(0x028c5430u, this, heap))
        return false;
    if (botw::abi::call<u32>(0x0294ba8cu) != 0u)
        return true;

    void* enemy = dynamicCast<LswordEnemyTypeNode>(rawPtr(mActor), 0xe8u);
    if (enemy == nullptr)
        return true;

    void* boss = dynamicCast<LswordBossTypeNode>(rawPtr(mActor), 0xe8u);
    if (boss != nullptr) {
        if (botw::abi::call<u32>(0x03394870u, detail::ptrOf(mActor), 0xd459613au) != 0u) {
            detail::writeField<u32>(boss, 0xedc, 9u);
            detail::writeField<u8>(boss, 0xf89, 0u);
        } else {
            const u8 is_remain = detail::readField<u8>(detail::readPtr(this, 0x44), 0);
            const u32 state = (is_remain != 0u) ? 1u : 5u;
            detail::writeField<u32>(boss, 0xedc, state);
            detail::writeField<u8>(boss, 0xf89, (state - 4u < 4u) ? 1u : 0u);
        }
    }

    const u32 wear_flame_base = detail::readField<u32>(detail::ptrOf(mWearFlameAttackPower_s), 0);
    const s32 tier = adjustDifficultyTier(boss, botw::abi::call<s32>(0x02485dd8u));
    const u32 add_unit = detail::readField<u32>(detail::readPtr(this, 0x24), 0);
    const u32 add_attack = add_unit * static_cast<u32>(tier);
    const u32 wear_flame_attack = wear_flame_base + add_attack;

    void* parts_mgr = detail::fieldPtr(enemy, 0xbf0);
    const u32 wear_flame_min = detail::readField<u32>(detail::ptrOf(mWearFlameMinDamage_s), 0);
    const u32 flame_float_bits = detail::readGlobal<u32>(0x10156974u);
    const u32 base_scale_bits = detail::readGlobal<u32>(0x10156978u);
    const f32 base_scale = std::bit_cast<f32>(base_scale_bits);

    spawnLswordFlamePart(parts_mgr, heap, 0x101569f4u, 0x10156a0cu, wear_flame_attack,
                         wear_flame_min, flame_float_bits, base_scale);
    spawnLswordFlamePart(parts_mgr, heap, 0x10156a7cu, 0x101569ccu, wear_flame_attack,
                         detail::readField<u32>(detail::ptrOf(mWearFlameMinDamage_s), 0),
                         detail::readGlobal<u32>(0x10156974u), base_scale);

    const u32 big_fb_base = detail::readField<u32>(detail::ptrOf(mBigFireBallAttackPower_s), 0);
    const u32 big_fb_min = detail::readField<u32>(detail::ptrOf(mBigFireBallMinDamage_s), 0);
    const u32 big_fb_attack = big_fb_base + add_attack;
    const u32 shared_float_bits = detail::readGlobal<u32>(0x1015697cu);

    spawnLswordBigFireBallPart(
        parts_mgr, heap, 0x10156a20u, big_fb_attack,
        detail::readField<u32>(detail::ptrOf(mBigFireBallScaleTime0_s), 0), shared_float_bits,
        base_scale, detail::readField<u32>(detail::ptrOf(mBigFireBallScaleMax_s), 0), big_fb_min,
        0u, add_attack, rawPtr(mBigFireBallPosOffset_s), rawPtr(mBigFireBallRotOffset_s),
        detail::readField<u32>(detail::ptrOf(mBigFireBallMoveSpeed0_s), 0));

    spawnLswordBigFireBallPart(
        parts_mgr, heap, 0x10156a50u, big_fb_attack,
        detail::readField<u32>(detail::ptrOf(mBigFireBallScaleTime1_s), 0), shared_float_bits,
        base_scale, detail::readField<u32>(detail::ptrOf(mBigFireBallScaleMax_s), 0), big_fb_min,
        1u, add_attack, rawPtr(mBigFireBallPosOffset_s), rawPtr(mBigFireBallRotOffset_s),
        detail::readField<u32>(detail::ptrOf(mBigFireBallMoveSpeed1_s), 0));

    if (boss == nullptr)
        return true;

    const u32 gauge_attack =
        detail::readField<u32>(detail::ptrOf(mBigFireBallAttackPower_s), 0) +
        detail::readField<u32>(detail::readPtr(this, 0x24), 0) * static_cast<u32>(tier);
    const s32 scaled_gauge = u32ScaledToS32(gauge_attack, detail::readGlobal<f32>(0x10156988u));
    botw::abi::call<void>(0x02b57a7cu, detail::fieldPtr(boss, 0x1918), 1u, gauge_attack,
                          static_cast<u32>(scaled_gauge));

    void* sub_cfg = detail::fieldPtr(boss, 0xf04);
    if (sub_cfg == nullptr)
        return true;

    const u32 val_98c_bits = detail::readGlobal<u32>(0x1015698cu);
    const u32 val_990_bits = detail::readGlobal<u32>(0x10156990u);
    detail::writeField<u32>(sub_cfg, 0x08, val_98c_bits);
    detail::writeField<u32>(sub_cfg, 0x0c, val_990_bits);
    detail::writeField<u8>(sub_cfg, 0x04, 1u);

    void* sub_block = detail::fieldPtr(sub_cfg, 0x04);
    copyLswordLabel(sub_block, 0x10156a68u);

    const s32 tier2 = adjustDifficultyTier(boss, botw::abi::call<s32>(0x02485dd8u));
    const u32 add_unit2 = detail::readField<u32>(detail::readPtr(this, 0x24), 0);
    const u32 add_atk2 = add_unit2 * static_cast<u32>(tier2);
    const u32 fb_atk = detail::readField<u32>(detail::ptrOf(mFireBallAttackPower_s), 0);
    const u32 fb_min = detail::readField<u32>(detail::ptrOf(mFireBallMinDamage_s), 0);
    const u32 val_994_bits = detail::readGlobal<u32>(0x10156994u);
    const u32 val_998_bits = detail::readGlobal<u32>(0x10156998u);

    detail::writeField<u32>(sub_block, 0x5c, base_scale_bits);
    detail::writeField<u32>(sub_block, 0x60, val_994_bits);
    detail::writeField<u32>(sub_block, 0x58, fb_atk + add_atk2);
    detail::writeField<u32>(sub_block, 0x64, val_998_bits);
    detail::writeField<u32>(sub_block, 0x68, val_998_bits);
    detail::writeField<u32>(sub_block, 0x74, base_scale_bits);
    detail::writeField<u32>(sub_block, 0x70, val_990_bits);
    detail::writeField<u32>(sub_block, 0x6c, fb_min + add_atk2);
    detail::writeField<u32>(sub_block, 0x78, val_990_bits);
    detail::writeField<u32>(sub_block, 0x7c, 0u);

    return true;
}

void SiteBossLswordRoot::loadParams_() {
    botw::abi::call<void>(0x028c65a8u, this); // uking::ai::SiteBossRoot::loadParams_
    getStaticParam(&mFireBallAttackPower_s, "FireBallAttackPower");
    getStaticParam(&mFireBallMinDamage_s, "FireBallMinDamage");
    getStaticParam(&mBigFireBallAttackPower_s, "BigFireBallAttackPower");
    getStaticParam(&mBigFireBallMinDamage_s, "BigFireBallMinDamage");
    getStaticParam(&mWearFlameAttackPower_s, "WearFlameAttackPower");
    getStaticParam(&mWearFlameMinDamage_s, "WearFlameMinDamage");
    getStaticParam(&mBigFireBallScaleTime0_s, "BigFireBallScaleTime0");
    getStaticParam(&mBigFireBallScaleMax_s, "BigFireBallScaleMax");
    getStaticParam(&mBigFireBallScaleTime1_s, "BigFireBallScaleTime1");
    getStaticParam(&mBigFireBallMoveSpeed0_s, "BigFireBallMoveSpeed0");
    getStaticParam(&mBigFireBallMoveSpeed1_s, "BigFireBallMoveSpeed1");
    getStaticParam(&mBigFireBallPosOffset_s, "BigFireBallPosOffset");
    getStaticParam(&mBigFireBallRotOffset_s, "BigFireBallRotOffset");
}

void SiteBossLswordRoot::leave_() {
    botw::abi::call<void>(0x028c63c0u, this);
    if (!botw::abi::call<bool>(0x030ea31cu, this))
        return;

    auto* enemy =
        reinterpret_cast<LswordEnemyView*>(dynamicCast<LswordEnemyTypeNode>(rawPtr(mActor), 0xe8u));
    if (enemy == nullptr)
        return;

    auto* head = &enemy->mHead;
    for (auto* node = rawPtr(head->mNext); node != head; node = rawPtr(node->mNext)) {
        auto* link = &rawPtr(node->mEntry)->mLink;
        if (!botw::abi::call<bool>(0x0378db34u, link))
            continue;
        botw::GuestLocal<LswordActorRefLocal> ref;
        ref->mFlag8 = 0u;
        ref->mVal4 = 0u;
        ref->mFlag0 = 0u;
        if (static_cast<s32>(link->mIndex) != -1) {
            void* mgr = botw::abi::call<void*>(0x0378d87cu, rawPtr(link->mBase));
            void* target = botw::abi::call<void*>(0x0378d8dcu, rawPtr(link->mBase),
                                                  static_cast<s32>(link->mIndex), link->mFlag8);
            if (target != nullptr) {
                target = dynamicCast<LswordActorTypeNode>(target, 0xe8u);
                botw::abi::call<void>(0x031f9dc0u, ref.ptr(), target);
            }
            if (mgr != nullptr)
                botw::abi::call<void>(0x030bb69cu, mgr);
        } else {
            botw::abi::call<void>(0x031f9dc0u, ref.ptr(), nullptr);
        }
        if (botw::abi::call<bool>(0x030e0790u, ref.ptr(), 0u))
            botw::abi::call<void>(0x030e0bd0u, ref.ptr(), 0u);
        botw::abi::call<void>(0x031f9d70u, ref.ptr(), 2u);
    }
}

bool SiteBossLswordRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048db18u, 0x1048db1cu, 0x101568b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048dae0u, 0x1048dae4u, 0x101568a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10156898u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10156888u>>(type);
}

BOTW_EXPORT(0x028baf48, &SiteBossLswordRoot::destroy);
BOTW_EXPORT(0x028bb4bc, &SiteBossLswordRoot::init_);
BOTW_EXPORT(0x028bc1f8, &SiteBossLswordRoot::leave_);
BOTW_EXPORT(0x028bc3bc, &SiteBossLswordRoot::loadParams_);

BOTW_EXPORT(0x028bc924, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028bc974, &SiteBossLswordRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
