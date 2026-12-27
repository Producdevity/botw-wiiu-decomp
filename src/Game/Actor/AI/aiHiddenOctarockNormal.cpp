// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiHiddenOctarockNormal.h"

#include <array>
#include <bit>

#include "Game/Actor/AI/aiSkeleton.h"
#include "Game/Actor/Action/actionCommon.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

u32 queryCurrentChildOctarock(ksys::act::ai::Ai* self, u32 str_addr) {
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(str_addr));
    return botw::abi::call<u32>(0x037b82e8u, self, key.ptr());
}

bool isCurrentChildOctarock(ksys::act::ai::Ai* self, u32 str_addr) {
    return queryCurrentChildOctarock(self, str_addr) != 0u;
}

void sendTargetMsgOctarock(ksys::act::ai::Ai* self, void* actor) {
    botw::GuestLocal<std::array<u8, 0x44>> msg{};
    detail::writeField<u32>(msg.ptr(), 0x00, 0u);
    for (s32 i = 0; i < 12; ++i) {
        const s32 off = i * 4;
        detail::writeField<u32>(msg.ptr(), 0x04 + off,
                                detail::readGlobal<u32>(0x10549864u + static_cast<u32>(off)));
    }
    detail::writeField<u32>(msg.ptr(), 0x34, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(msg.ptr(), 0x38, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<u32>(msg.ptr(), 0x3c, detail::readGlobal<u32>(0x10549dd8u));
    detail::writeField<u8>(msg.ptr(), 0x40, 0u);
    void* target_handle = botw::abi::call<void*>(0x0294e3b8u, actor);
    botw::abi::call<void>(0x025c492cu, msg.ptr(), target_handle);
    botw::abi::call<void>(0x025c374cu, self, msg.ptr());
}

} // namespace

void HiddenOctarockNormal::loadParams_() {
    botw::abi::call<void>(0x025c6c6cu, this); // uking::ai::EnemyNormal::loadParams_
    getStaticParam(&mOptionHitReactionDelay_s, "OptionHitReactionDelay");
    getStaticParam(&mIsSitDown_s, "IsSitDown");
    getStaticParam(&mIsHitGround_s, "IsHitGround");
    getStaticParam(&mIsReactionByWigHit_s, "IsReactionByWigHit");
    getStaticParam(&mIsHide_s, "IsHide");
    getStaticParam(&mIsIvalidateSight_s, "IsIvalidateSight");
    getStaticParam(&mIsSealHearing_s, "IsSealHearing");
    getMapUnitParam(&mIsNearCreate_m, "IsNearCreate");
}

bool HiddenOctarockNormal::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x025c2384u, this, heap);
}

void HiddenOctarockNormal::calc_() {
    const f32 zero = detail::readGlobal<f32>(0x1010e780u);
    const f32 step_dt = detail::readGlobal<f32>(0x1010e7bcu);

    void* child = nullptr;
    const bool use_reaction_branch =
        detail::readField<u8>(detail::ptrOf(mIsReactionByWigHit_s), 0) != 0u &&
        (detail::readField<u8>(this, 0x2c4) != 0u || botw::abi::call<u32>(0x026acc1cu, this) != 0u);

    if (use_reaction_branch) {
        bool child_ready = false;
        if (botw::abi::call<u32>(0x026acc1cu, this) != 0u) {
            void* target = botw::abi::call<void*>(0x0378af4cu, detail::ptrOf(mActor));
            if (detail::readGlobal<u32>(0x10485cd8u) == 0u) {
                detail::writeGlobal<u32>(0x10485cd8u, 1u);
                detail::writeGlobal<u32>(0x10485cdcu, 0x1010e720u);
            }
            if (target == nullptr ||
                detail::vcallAt<u32>(target, 0xe8, 0x0c, detail::globalPtr(0x10485cdcu)) == 0u) {
                target = nullptr;
            }

            void* actor = detail::ptrOf(mActor);
            if (detail::readGlobal<u32>(0x104867bcu) == 0u) {
                detail::writeGlobal<u32>(0x104867bcu, 1u);
                detail::writeGlobal<u32>(0x104867b8u, 0x1010e760u);
            }
            if (actor != nullptr &&
                detail::vcallAt<u32>(actor, 0xe8, 0x0c, detail::globalPtr(0x104867b8u)) != 0u &&
                target != nullptr && actor != nullptr) {
                void* sub_a = botw::abi::call<void*>(0x02c1974cu, target, 0u);
                void* sub_b = botw::abi::call<void*>(0x02c1974cu, target, 0u);
                botw::abi::call<void>(0x02aff52cu, detail::fieldPtr(actor, 0x998),
                                      detail::fieldPtr(sub_a, 0xb0), detail::fieldPtr(sub_b, 0x3c));
                detail::writeField<u8>(actor, 0x9f0, 1u);
            }

            detail::writeField<u8>(this, 0x2c4, 1u);
            botw::abi::call<void>(0x0379241cu, detail::fieldPtr(this, 0x2c8), step_dt);
            child = detail::vcallAt<void*>(this, 0x0c, 0xd4);
            child_ready = detail::vcallAt<u32>(child, 0x0c, 0x34) != 0u;
        } else if (detail::readField<u8>(this, 0x2c4) == 0u) {
            const u32 max_time = detail::readField<u32>(this, 0x2d0);
            const u32 min_time = detail::readField<u32>(this, 0x2cc);
            u32 chosen = min_time;
            if (min_time != max_time) {
                const u32 rand_val =
                    botw::abi::call<u32>(0x030c499cu, detail::readGlobalPtr(0x1046c948u));
                const u32 span = max_time - min_time;
                chosen =
                    static_cast<u32>((static_cast<u64>(rand_val) * static_cast<u64>(span)) >> 32) +
                    min_time;
            }
            const f64 bias = detail::readGlobal<f64>(0x1010e788u);
            const u64 bits = (0x43300000ull << 32) | (chosen ^ 0x80000000u);
            detail::writeField<f32>(this, 0x2c8, static_cast<f32>(std::bit_cast<f64>(bits) - bias));
            child = detail::vcallAt<void*>(this, 0x0c, 0xd4);
            child_ready = detail::vcallAt<u32>(child, 0x0c, 0x34) != 0u;
        } else {
            botw::abi::call<void>(0x0379241cu, detail::fieldPtr(this, 0x2c8), step_dt);
            child = detail::vcallAt<void*>(this, 0x0c, 0xd4);
            child_ready = detail::vcallAt<u32>(child, 0x0c, 0x34) != 0u;
        }

        if (child_ready && !(detail::readField<f32>(this, 0x2c8) > zero)) {
            if (queryCurrentChildOctarock(this, 0x1010e7c0u) != 1u) {
                detail::writeField<u8>(this, 0x2c4, 0u);
                botw::abi::call<void>(0x026acce0u, this);
                return;
            }
        }
        child = detail::vcallAt<void*>(this, 0x0c, 0xd4);
    } else {
        if (botw::abi::call<u32>(0x0378af4cu, detail::ptrOf(mActor)) == 0u) {
            child = detail::vcallAt<void*>(this, 0x0c, 0xd4);
            if (detail::vcallAt<u32>(child, 0x0c, 0x34) != 0u &&
                !isCurrentChildOctarock(this, 0x1010e7dcu)) {
                botw::abi::call<void>(0x0379241cu, detail::fieldPtr(this, 0x2c8), step_dt);
                if (!(detail::readField<f32>(this, 0x2c8) > zero)) {
                    child = detail::vcallAt<void*>(this, 0x0c, 0xd4);
                    if (detail::vcallAt<u32>(child, 0x0c, 0x34) != 0u &&
                        queryCurrentChildOctarock(this, 0x1010e7c0u) != 1u) {
                        detail::writeField<u8>(this, 0x2c4, 0u);
                        botw::abi::call<void>(0x026acce0u, this);
                        return;
                    }
                }
            }
        }
        child = detail::vcallAt<void*>(this, 0x0c, 0xd4);
    }

    const bool is_active_child =
        isCurrentChildOctarock(this, 0x1010e7ecu) || isCurrentChildOctarock(this, 0x1010e7c0u);

    if (is_active_child) {
        botw::GuestLocal<be<u16>> out_flag(0u);
        void* msg_data = botw::abi::call<void*>(0x025c4fbcu, this, 0u, 0u, 0u, out_flag.ptr());
        if (msg_data != nullptr) {
            botw::abi::call<void>(0x0294e1d0u, detail::ptrOf(mActor),
                                  detail::fieldPtr(msg_data, 0x04),
                                  detail::fieldPtr(msg_data, 0x4c), 0u);
        }
        if (detail::vcallAt<u32>(child, 0x0c, 0x2c) != 0u ||
            detail::vcallAt<u32>(child, 0x0c, 0x24) != 0u) {
            if (detail::readField<u8>(this, 0x2c4) != 0u) {
                botw::abi::call<void>(0x026acce0u, this);
                return;
            }
            if (botw::abi::call<u32>(0x0378af4cu, detail::ptrOf(mActor)) == 0u) {
                botw::abi::call<void>(0x026acef4u, this);
                return;
            }
            if (botw::abi::call<u32>(0x0294e318u, detail::ptrOf(mActor)) != 0u) {
                sendTargetMsgOctarock(this, detail::ptrOf(mActor));
                return;
            }
            detail::vcallAt<void>(this, 0x0c, 0x12c);
            return;
        }
        if (detail::vcallAt<u32>(child, 0x0c, 0x34) != 0u &&
            botw::abi::call<u32>(0x0294e318u, detail::ptrOf(mActor)) != 0u) {
            sendTargetMsgOctarock(this, detail::ptrOf(mActor));
            return;
        }
        return;
    }

    if (isCurrentChildOctarock(this, 0x1010e7dcu)) {
        if (detail::vcallAt<u32>(child, 0x0c, 0x2c) != 0u ||
            detail::vcallAt<u32>(child, 0x0c, 0x24) != 0u) {
            if (botw::abi::call<u32>(0x0294e318u, detail::ptrOf(mActor)) != 0u) {
                sendTargetMsgOctarock(this, detail::ptrOf(mActor));
                return;
            }
            if (botw::abi::call<u32>(0x025c8858u, this, 0u) == 0u) {
                detail::vcallAt<void>(this, 0x0c, 0x12c);
                return;
            }
        }
        return;
    }

    if (isCurrentChildOctarock(this, 0x1010e7d0u)) {
        if (detail::vcallAt<u32>(child, 0x0c, 0x2c) != 0u ||
            detail::vcallAt<u32>(child, 0x0c, 0x24) != 0u) {
            if (botw::abi::call<u32>(0x0378af4cu, detail::ptrOf(mActor)) != 0u ||
                botw::abi::call<u32>(0x0294e318u, detail::ptrOf(mActor)) != 0u) {
                detail::vcallAt<void>(this, 0x0c, 0x12c);
                return;
            }
            botw::abi::call<void>(0x026acef4u, this);
            return;
        }
        return;
    }

    if (isCurrentChildOctarock(this, 0x1010e7fcu)) {
        if (detail::vcallAt<u32>(child, 0x0c, 0x2c) != 0u ||
            detail::vcallAt<u32>(child, 0x0c, 0x24) != 0u) {
            detail::setFinished(this);
            return;
        }
        if (detail::readField<u8>(detail::ptrOf(mIsHitGround_s), 0) == 0u) {
            void* actor = detail::ptrOf(mActor);
            if (botw::abi::call<u32>(0x02c1b5c4u, actor, 0u) == 0u &&
                botw::abi::call<u32>(0x02c1b6c0u, actor, 0u) == 0u) {
                botw::abi::call<void>(0x026acf60u, this);
                return;
            }
        }
        return;
    }

    botw::abi::call<void>(0x025c6a20u, this);
}

bool HiddenOctarockNormal::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c57cu, 0x1048c580u, 0x1010e730u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b490u, 0x1048b494u, 0x1010e710u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1010e700u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1010e6f0u>>(type);
}

BOTW_EXPORT(0x026acf90, &HiddenOctarockNormal::calc_);
BOTW_EXPORT(0x026adb08, &HiddenOctarockNormal::loadParams_);

BOTW_EXPORT(0x026ac9dc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x025c21d0u>);
BOTW_EXPORT(0x026aca30, &HiddenOctarockNormal::init_);
BOTW_EXPORT(0x026ae538, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026ae59c, &HiddenOctarockNormal::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
