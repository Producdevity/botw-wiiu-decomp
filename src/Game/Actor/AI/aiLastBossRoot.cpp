// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiActorView.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiLastBossRoot.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

void initEmptySafeString(void* base, s32 offset) {
    detail::writeGuestPtr(base, offset, 0x10263a00u);
    detail::writeGuestPtr(base, offset + 4, 0x10263910u);
}

void initVec3Word(void* base, s32 offset, u32 word) {
    detail::writeField<u32>(base, offset, word);
    detail::writeField<u32>(base, offset + 4, word);
    detail::writeField<u32>(base, offset + 8, word);
}

using LastBossActorTypeNode =
    sead::RuntimeTypeInfo::TypeNode<0x10488f34u, 0x10488f38u, 0x1011d4d0u>;
using LastBossEnemyTypeNode =
    sead::RuntimeTypeInfo::TypeNode<0x104867bcu, 0x104867b8u, 0x1011d4c0u>;
using LastBossBaseActorTypeNode =
    sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x1011d490u>;

struct LastBossView {
    BOTW_PAD(0x0, 0xea4);
    be<u32> mFlagsEA4{};
};
BOTW_CHECK_OFFSET(LastBossView, mFlagsEA4, 0xea4);

struct LastBossLinkData {
    gptr<void> mBase{};
    be<s32> mIndex{};
    u8 mFlag8{};
};
BOTW_CHECK_OFFSET(LastBossLinkData, mBase, 0x0);
BOTW_CHECK_OFFSET(LastBossLinkData, mIndex, 0x4);
BOTW_CHECK_OFFSET(LastBossLinkData, mFlag8, 0x8);

struct LastBossLinkEntry {
    BOTW_PAD(0x0, 0x10);
    LastBossLinkData mLink{};
};
BOTW_CHECK_OFFSET(LastBossLinkEntry, mLink, 0x10);

struct LastBossListNode {
    gptr<LastBossListNode> mPrev{};
    gptr<LastBossListNode> mNext{};
    gptr<LastBossLinkEntry> mEntry{};
};
BOTW_CHECK_OFFSET(LastBossListNode, mNext, 0x4);
BOTW_CHECK_OFFSET(LastBossListNode, mEntry, 0x8);

struct LastBossEnemyLinkListView {
    BOTW_PAD(0x0, 0xbf0);
    LastBossListNode mHead{};
};
BOTW_CHECK_OFFSET(LastBossEnemyLinkListView, mHead, 0xbf0);

struct LastBossActorRefLocal {
    u8 mFlag0{};
    u8 mPad1[3]{};
    be<u32> mVal4{};
    u8 mFlag8{};
    u8 mPad9[3]{};
};
BOTW_CHECK_SIZE(LastBossActorRefLocal, 0xc);

struct LastBossMgrItemView {
    BOTW_PAD(0x0, 0x5c4);
    be<u32> mFlags5C4{};
};
BOTW_CHECK_OFFSET(LastBossMgrItemView, mFlags5C4, 0x5c4);

struct LastBossMgrView {
    BOTW_PAD(0x0, 0x45c);
    be<u32> mCount{};
    BOTW_PAD(0x460, 0x4);
    gptr<gptr<LastBossMgrItemView>> mItems{};
};
BOTW_CHECK_OFFSET(LastBossMgrView, mCount, 0x45c);
BOTW_CHECK_OFFSET(LastBossMgrView, mItems, 0x464);

struct RawVec3 {
    be<u32> x{};
    be<u32> y{};
    be<u32> z{};
};
BOTW_CHECK_SIZE(RawVec3, 0x0c);

} // namespace

LastBossRoot* LastBossRoot::construct(LastBossRoot* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<LastBossRoot*>(detail::allocObject(0x8cu));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    detail::writeGuestPtr(self, 0x0c, 0x1011d6e8u);

    for (s32 off = 0x20; off < 0x34; off += 4)
        detail::writeField<u32>(self, off, 0u);

    initEmptySafeString(self, 0x34);
    initEmptySafeString(self, 0x3c);
    initEmptySafeString(self, 0x44);
    initEmptySafeString(self, 0x4c);
    initEmptySafeString(self, 0x54);

    detail::writeField<u32>(self, 0x5c, 0u);
    detail::writeField<u8>(self, 0x60, 0u);
    detail::writeField<u8>(self, 0x61, 0u);
    detail::writeField<u8>(self, 0x62, 0u);

    const u32 f_val = detail::readGlobal<u32>(0x1011d4e0u);
    initVec3Word(self, 0x64, f_val);
    initVec3Word(self, 0x70, f_val);
    initVec3Word(self, 0x7c, f_val);
    detail::writeField<u32>(self, 0x88, 0u);
    return self;
}

void LastBossRoot::calc_() {
    const u8 prev_flag62 = detail::readField<u8>(this, 0x62);
    const u8 flag62 = botw::abi::call<u8>(0x037b88c4u, this, 1u, 0u);
    detail::writeField<u8>(this, 0x62, flag62);

    auto* const boss =
        reinterpret_cast<LastBossView*>(dynamicCast<LastBossActorTypeNode>(rawPtr(mActor), 0xe8u));
    if (boss == nullptr) {
        setFailed();
        return;
    }

    void* const hit_info = botw::abi::call<void*>(0x02b62bc8u, rawPtr(mActor));
    if (hit_info == nullptr) {
        setFailed();
        return;
    }

    const s32 hit_state = virtualCall<s32>(hit_info, 0x1cu, 6u);
    if (hit_state == 3) {
        detail::writeField<u32>(boss, 0xeac, detail::readGlobal<u32>(0x1011d4e0u));
    } else {
        botw::abi::call<void>(0x0379241cu, detail::fieldPtr(boss, 0xeac),
                              detail::readGlobal<f32>(0x1011d5e8u));
    }

    const u32 flags_ea4 = static_cast<u32>(boss->mFlagsEA4);
    bool should_reset_timer = false;
    bool skip_clear_364 = false;

    if (((flags_ea4 >> 1) & 1u) != 0u) {
        if (((flags_ea4 >> 10) & 1u) != 0u || ((flags_ea4 >> 11) & 1u) != 0u) {
            should_reset_timer = true;
        } else {
            const auto* hp = virtualCall<const be<s32>*>(boss, 0xe8u, 86u);
            const f32 zero = detail::readGlobal<f32>(0x1011d5ecu);
            if (hp != nullptr && static_cast<s32>(*hp) == 0) {
                const u32 cur_flags = static_cast<u32>(boss->mFlagsEA4);
                should_reset_timer =
                    (((cur_flags >> 10) & 1u) != 0u || ((cur_flags >> 11) & 1u) != 0u);
            } else {
                if (detail::readField<f32>(this, 0x70) > zero)
                    botw::abi::call<void>(0x037924b4u, detail::fieldPtr(this, 0x70));
                const s32 has_effect = botw::abi::call<s32>(0x02b628fcu);
                const u16 flags_ec8 = detail::readField<u16>(boss, 0xec8);
                const u32 bit0_ec8 = static_cast<u32>(flags_ec8) & 1u;

                auto checkGuardReset = [&]() {
                    const s32 check1 =
                        botw::abi::call<s32>(0x029534d8u, rawPtr(mActor), 8u, 0u, 0u, 0u);
                    if (check1 != 0 && detail::readField<u8>(this, 0x61) != 0u)
                        return;
                    const s32 check2 =
                        botw::abi::call<s32>(0x029534d8u, rawPtr(mActor), 8u, 0u, 0u, 0u);
                    if (check2 == 0 && detail::readField<u8>(this, 0x61) != 0u)
                        should_reset_timer = true;
                };

                auto clearBarrier = [&]() {
                    const u32 cur_flags = static_cast<u32>(boss->mFlagsEA4);
                    if (((cur_flags >> 2) & 1u) != 0u)
                        boss->mFlagsEA4 = cur_flags & ~4u;
                    detail::writeField<u16>(
                        boss, 0xec8,
                        static_cast<u16>(detail::readField<u16>(boss, 0xec8) & 0xfffeu));
                    botw::abi::call<void>(0x02476628u, boss);
                };

                if (has_effect == 0) {
                    if (bit0_ec8 == 0u) {
                        if (detail::readField<u8>(this, 0x61) == 0u &&
                            !(detail::readField<f32>(this, 0x70) > zero)) {
                            const u32 cur_flags = static_cast<u32>(boss->mFlagsEA4);
                            u16 cur_ec8 = flags_ec8;
                            if (((cur_flags >> 2) & 1u) == 0u) {
                                cur_ec8 = detail::readField<u16>(boss, 0xec8);
                                boss->mFlagsEA4 = cur_flags | 4u;
                            }
                            detail::writeField<u16>(boss, 0xec8, static_cast<u16>(cur_ec8 | 1u));
                            botw::abi::call<void>(0x024764b8u, boss);
                            detail::writeField<u32>(
                                boss, 0x364, detail::readField<u32>(boss, 0x364) & 0xefffffffu);
                            skip_clear_364 = true;
                        } else {
                            checkGuardReset();
                        }
                    } else if (botw::abi::call<s32>(0x029534d8u, rawPtr(mActor), 8u, 0u, 0u, 0u) !=
                                   0 &&
                               detail::readField<u8>(this, 0x61) == 0u) {
                        detail::writeField<u8>(this, 0x61, 1u);
                        clearBarrier();
                    } else {
                        checkGuardReset();
                    }
                } else if (bit0_ec8 == 0u) {
                    if (detail::readField<u8>(this, 0x61) != 0u) {
                        detail::writeField<u8>(this, 0x61, 0u);
                        botw::abi::call<void>(0x02476628u, boss);
                    } else {
                        checkGuardReset();
                    }
                } else {
                    clearBarrier();
                }
            }
        }
    } else {
        should_reset_timer = (((flags_ea4 >> 10) & 1u) != 0u || ((flags_ea4 >> 11) & 1u) != 0u);
    }

    if (should_reset_timer) {
        detail::writeField<u8>(this, 0x61, 0u);
        const u32 timer_zero = detail::readGlobal<u32>(0x1011d5f0u);
        const u32 timer_neg1 = detail::readGlobal<u32>(0x1011d4e8u);
        detail::writeField<u32>(this, 0x70, timer_zero);
        detail::writeField<u32>(this, 0x78, timer_neg1);
        detail::writeField<u32>(this, 0x74, timer_zero);
    }

    if (!skip_clear_364) {
        detail::writeField<u32>(boss, 0x364, detail::readField<u32>(boss, 0x364) & 0xefffffffu);
    }

    if (((static_cast<u32>(boss->mFlagsEA4) >> 6) & 1u) != 0u &&
        botw::abi::call<s32>(0x02b62774u) != 0) {
        botw::abi::call<void>(0x024762c0u, boss, 1u);
    }

    vcallGetCurrentChild();

    bool is_battle_child = true;
    botw::GuestLocal<sead::SafeString> child_a(sead::SafeString::fromGuestAddr(0x1011d5f4u));
    if (botw::abi::call<s32>(0x037b82e8u, this, child_a.ptr()) == 0) {
        botw::GuestLocal<sead::SafeString> child_b(sead::SafeString::fromGuestAddr(0x1011d5fcu));
        if (botw::abi::call<s32>(0x037b82e8u, this, child_b.ptr()) == 0)
            is_battle_child = false;
    }

    if (is_battle_child && detail::readField<u8>(this, 0x60) == 0u) {
        bool enter_demo_state = ((detail::readField<u16>(boss, 0xec8) >> 8) & 1u) != 0u;
        if (!enter_demo_state && detail::readField<u32>(boss, 0xea0) != 0u) {
            const auto* hp = virtualCall<const be<s32>*>(boss, 0xe8u, 86u);
            if (hp != nullptr && static_cast<s32>(*hp) == 0)
                enter_demo_state = true;
        }
        if (enter_demo_state) {
            botw::abi::call<void>(0x037b8284u, this, detail::globalPtr(0x1011d610u), nullptr);
            return;
        }
    }

    botw::abi::call<void>(0x0271f7b8u, this, boss, prev_flag62);
    botw::abi::call<void>(0x0271fd58u, this, boss);
    const s32 ret_f1ac = botw::abi::call<s32>(0x0271f1acu, this, boss);
    const s32 ret_f6f4 = botw::abi::call<s32>(0x0271f6f4u, this);

    if (ret_f6f4 != 0 && ((detail::readField<u16>(boss, 0xec8) >> 4) & 1u) == 0u) {
        if (((static_cast<u32>(boss->mFlagsEA4) >> 14) & 1u) == 0u) {
            botw::abi::call<void>(0x037b8284u, this, detail::globalPtr(0x1011d5fcu), nullptr);
        }
        return;
    }

    void* const actor = rawPtr(mActor);
    if (detail::readField<u32>(actor, 0xfc) == 0u) {
        const auto* flags4fc = detail::readPtr<const be<u32>>(actor, 0x4fc);
        if (flags4fc == nullptr || ((static_cast<u32>(*flags4fc) >> 17) & 1u) == 0u) {
            auto* const child = vcallGetCurrentChild();
            if (ret_f1ac != 0) {
                botw::abi::call<void>(0x037b8284u, this, detail::globalPtr(0x1011d5fcu), nullptr);
                return;
            }
            if (aiIsChildFinished(child) || aiIsChildFailed(child)) {
                botw::GuestLocal<sead::SafeString> child_b(
                    sead::SafeString::fromGuestAddr(0x1011d5fcu));
                if (botw::abi::call<s32>(0x037b82e8u, this, child_b.ptr()) != 0)
                    detail::writeField<u8>(this, 0x61, 0u);
                botw::abi::call<void>(0x037b8284u, this, detail::globalPtr(0x1011d5f4u), nullptr);
            }
        }
    }
}

void LastBossRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    aiChangeChildRaw(this, rodataStr<0x1011d4f0u>("通常"), nullptr);

    if (auto* mgr = rawPtr(botw::global_at<gptr<LastBossMgrView>, 0x1047be88u>())) {
        if (static_cast<u32>(mgr->mCount) > 8u) {
            auto* item = rawPtr(rawPtr(mgr->mItems)[8]);
            if (item != nullptr) {
                auto* item2 =
                    static_cast<u32>(mgr->mCount) > 8u ? rawPtr(rawPtr(mgr->mItems)[8]) : nullptr;
                item2->mFlags5C4 = static_cast<u32>(item2->mFlags5C4) & ~8u;
            }
        }
    }

    auto* boss =
        reinterpret_cast<LastBossView*>(dynamicCast<LastBossActorTypeNode>(rawPtr(mActor), 0xe8u));
    if (boss != nullptr) {
        botw::GuestLocal<RawVec3> pos;
        botw::abi::call<void>(0x0379864cu, boss, pos.ptr());
        detail::writeField<u32>(boss, 0xe94, static_cast<u32>(pos->x));
        detail::writeField<u32>(boss, 0xe98, static_cast<u32>(pos->y));
        detail::writeField<u32>(boss, 0xe9c, static_cast<u32>(pos->z));

        botw::abi::call<void>(0x024763a0u, boss, 1u);
        botw::abi::call<void>(0x02477278u, boss);
        botw::abi::call<void>(0x02477394u, boss);

        const s32 extra = botw::abi::call<s32>(0x024865a8u);
        detail::writeField<s32>(boss, 0xed8,
                                static_cast<s32>(*detail::ptrOf(mForceRecoverHitMax_s)) +
                                    extra *
                                        static_cast<s32>(*detail::ptrOf(mAddForceRecoverHitNum_s)));
        detail::writeField<s32>(boss, 0xee0,
                                static_cast<s32>(*detail::ptrOf(mForceRecoverDamageMax_s)) +
                                    extra *
                                        static_cast<s32>(*detail::ptrOf(mAddForceRecoverDamage_s)));

        if (botw::abi::call<bool>(0x02b7a89cu, boss, 0.5f) &&
            detail::readField<s32>(boss, 0xfc) == 0) {
            const auto* flags4fc = detail::readPtr<const be<u32>>(boss, 0x4fc);
            if ((flags4fc == nullptr || ((static_cast<u32>(*flags4fc) >> 17) & 1u) == 0u) &&
                (static_cast<u32>(boss->mFlagsEA4) & 1u) != 0u) {
                boss->mFlagsEA4 = static_cast<u32>(boss->mFlagsEA4) | 0x20u;
            }
        }
    }

    if (void* ctrl = botw::abi::call<void*>(0x037966a8u, rawPtr(mActor))) {
        botw::abi::call<void>(0x03448a68u, ctrl, 0u);
        botw::abi::call<void>(0x0344e9e0u, ctrl, 0u);
        botw::GuestLocal<be<u32>> part0(0u);
        botw::abi::call<void>(0x0344ba94u, ctrl, part0.ptr());
        botw::GuestLocal<be<u32>> part1(4u);
        botw::abi::call<void>(0x0344ba94u, ctrl, part1.ptr());
        botw::GuestLocal<be<u32>> part2(13u);
        botw::abi::call<void>(0x0344ba94u, ctrl, part2.ptr());
        detail::writeField<u32>(ctrl, 0xe8, detail::readField<u32>(ctrl, 0xe8) | 0xc00u);
    }

    detail::writeField<u8>(this, 0x61, 0u);
    detail::writeField<f32>(this, 0x64, 30.0f);
    detail::writeField<f32>(this, 0x68, 30.0f);
    detail::writeField<f32>(this, 0x6c, -1.0f);
    detail::writeField<f32>(this, 0x70, 0.0f);
    detail::writeField<f32>(this, 0x74, 0.0f);
    detail::writeField<f32>(this, 0x78, -1.0f);
    detail::writeField<f32>(this, 0x7c, 30.0f);
    detail::writeField<f32>(this, 0x80, 30.0f);
    detail::writeField<f32>(this, 0x84, -1.0f);
    detail::writeField<u32>(this, 0x88, 0u);

    const u16 root_flags = detail::readField<u16>(rawPtr(actorView(rawPtr(mActor))->mRootAi), 0xd0);
    if ((static_cast<u32>(root_flags) & 0x80u) != 0u) {
        botw::abi::call<void>(0x02c1a484u);
        botw::abi::call<void>(0x02b7580cu, rawPtr(mActor));
        botw::abi::call<void>(0x0294c588u, rawPtr(mActor));

        if (void* xlink = detail::readPtr(rawPtr(mActor), 0x394)) {
            const auto* cur_as =
                botw::abi::call<const sead::SafeString*>(0x0370e458u, xlink, 1u, 0u);
            botw::GuestLocal<sead::SafeString> target_name(rodataStr<0x1011d4f8u>("ResetMaterial"));
            if (cur_as->isEqual(*target_name)) {
                botw::abi::call<void>(0x037b8798u, this,
                                      rodataStr<0x1011d508u>("Wait_Battle_Material"), 0u, 1u, 0u);
            }
        }
    }
}

void LastBossRoot::leave_() {
    auto* boss =
        reinterpret_cast<LastBossView*>(dynamicCast<LastBossActorTypeNode>(rawPtr(mActor), 0xe8u));
    if (boss != nullptr) {
        botw::abi::call<void>(0x024762c0u, boss, 0u);
        botw::abi::call<void>(0x024772e0u, boss);
        botw::abi::call<void>(0x02475c98u, boss);
        botw::abi::call<void>(0x02475e60u, boss);
    }

    auto* actor = actorView(rawPtr(mActor));
    if (botw::abi::call<bool>(0x030ea31cu, rawPtr(actor->mRootAi))) {
        auto* enemy = reinterpret_cast<LastBossEnemyLinkListView*>(
            dynamicCast<LastBossEnemyTypeNode>(rawPtr(mActor), 0xe8u));
        if (enemy != nullptr) {
            auto* head = &enemy->mHead;
            for (auto* node = rawPtr(head->mNext); node != head; node = rawPtr(node->mNext)) {
                auto* link = &rawPtr(node->mEntry)->mLink;
                if (!botw::abi::call<bool>(0x0378db34u, link))
                    continue;
                botw::GuestLocal<LastBossActorRefLocal> ref;
                ref->mFlag8 = 0u;
                ref->mVal4 = 0u;
                ref->mFlag0 = 0u;
                if (static_cast<s32>(link->mIndex) != -1) {
                    void* mgr = botw::abi::call<void*>(0x0378d87cu, rawPtr(link->mBase));
                    void* target =
                        botw::abi::call<void*>(0x0378d8dcu, rawPtr(link->mBase),
                                               static_cast<s32>(link->mIndex), link->mFlag8);
                    if (target != nullptr) {
                        target = dynamicCast<LastBossBaseActorTypeNode>(target, 0xe8u);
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
        botw::abi::call<void>(0x0294c588u, rawPtr(mActor));
        botw::abi::call<void>(0x02950880u, rawPtr(mActor));
        botw::abi::call<void>(0x02b757f0u, rawPtr(mActor));
        if (void* sub = botw::abi::call<void*>(0x02b757a8u, rawPtr(mActor)))
            botw::abi::call<void>(0x0318ac7cu, sub);
        if (boss != nullptr) {
            if ((static_cast<u32>(boss->mFlagsEA4) & 1u) != 0u)
                botw::abi::call<void>(0x02475d30u, boss);
            const auto* hp = virtualCall<const be<s32>*>(boss, 0xe8u, 86u);
            if (hp != nullptr && static_cast<s32>(*hp) == 0)
                botw::abi::call<void>(0x02477344u, boss);
        }
    } else if (botw::abi::call<bool>(0x0315aec8u, rawPtr(actorView(rawPtr(mActor))->mRootAi))) {
        if (boss != nullptr) {
            botw::abi::call<void>(0x02475d30u, boss);
            botw::abi::call<void>(0x02477344u, boss);
        }
    }

    if (auto* mgr = rawPtr(botw::global_at<gptr<LastBossMgrView>, 0x1047be88u>())) {
        if (static_cast<u32>(mgr->mCount) > 8u) {
            auto* item = rawPtr(rawPtr(mgr->mItems)[8]);
            if (item != nullptr) {
                auto* item2 =
                    static_cast<u32>(mgr->mCount) > 8u ? rawPtr(rawPtr(mgr->mItems)[8]) : nullptr;
                item2->mFlags5C4 = static_cast<u32>(item2->mFlags5C4) | 8u;
            }
        }
    }
}

bool LastBossRoot::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c8dcu, 0x1048c8e0u, 0x1011d480u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1011d470u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1011d460u>>(type);
}

void LastBossRoot::loadParams_() {
    getStaticParam(&mForceRecoverHitMax_s, "ForceRecoverHitMax");
    getStaticParam(&mForceRecoverDamageMax_s, "ForceRecoverDamageMax");
    getStaticParam(&mAddForceRecoverHitNum_s, "AddForceRecoverHitNum");
    getStaticParam(&mAddForceRecoverDamage_s, "AddForceRecoverDamage");
    getStaticParam(&mAuraHPRate_s, "AuraHPRate");
    getStaticParam(&mAuraDemoName_s, "AuraDemoName");
    getStaticParam(&mAuraEntryName_s, "AuraEntryName");
    getStaticParam(&mAuraWallEntry_s, "AuraWallEntry");
    getStaticParam(&mAuraDemoDownEntry_s, "AuraDemoDownEntry");
}

bool LastBossRoot::hasPreDeleteCb() { return true; }

BOTW_EXPORT(0x0271ebe8, &LastBossRoot::construct);
BOTW_EXPORT(0x02720c04, &LastBossRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02720cc8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0271ee14, &LastBossRoot::enter_);
BOTW_EXPORT(0x0271fdd4, &LastBossRoot::calc_);
BOTW_EXPORT(0x02720388, &LastBossRoot::leave_);
BOTW_EXPORT(0x027206d8, &LastBossRoot::loadParams_);

BOTW_EXPORT(0x02720cc0, &LastBossRoot::hasPreDeleteCb);

} // namespace uking::ai
