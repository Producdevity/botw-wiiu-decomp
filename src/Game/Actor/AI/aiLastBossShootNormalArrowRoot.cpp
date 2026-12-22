// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiLastBossShootNormalArrowRoot.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

using ActorTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x1011dd08u>;
using EnemyTypeNode = sead::RuntimeTypeInfo::TypeNode<0x104867bcu, 0x104867b8u, 0x1011dd48u>;

struct ArrowLinkLocal {
    be<u8> acquired{};
    u8 pad0[3]{};
    be<u32> actor{};
    be<u8> flag{};
    u8 pad1[3]{};
};
BOTW_CHECK_SIZE(ArrowLinkLocal, 0x0c);

struct ArrowLinkData {
    gptr<void> mgr;
    be<s32> handleId;
    be<u8> handleFlag;
    u8 pad9[3];
};
BOTW_CHECK_SIZE(ArrowLinkData, 0x0c);

struct ArrowNameBuf {
    char mData[0x30]{};
};
BOTW_CHECK_SIZE(ArrowNameBuf, 0x30);

} // namespace

void LastBossShootNormalArrowRoot::destroy(LastBossShootNormalArrowRoot* self, u32 flags) {
    if (!self)
        return;

#if BOTW_GUEST_LAYOUT
    self->mVtable = gptr<const void>::from_raw(0x1011df68u);
#endif

    if (rawPtr(self->mArrowNum_s) != nullptr) {
        void* actor = rawPtr(self->mActor);
        if (dynamicCast<EnemyTypeNode>(actor, 0xe8u) != nullptr && actor != nullptr &&
            static_cast<u32>(*rawPtr(self->mArrowNum_s)) != 0u) {
            void* part_mgr = reinterpret_cast<u8*>(actor) + 0xbf0u;
            u32 idx = 0u;
            do {
                self->mPartsName_s.callAssureTermination();
                botw::GuestLocal<ArrowNameBuf> name_buf{};
                botw::abi::call<void>(0x02725518u, name_buf.ptr(),
                                      botw::global_ptr_at<u8, 0x1011dd94u>(),
                                      self->mPartsName_s.cstr(), idx);

                botw::GuestLocal<ArrowLinkLocal> ref{};
                ref->acquired = 0u;
                ref->actor = 0u;
                ref->flag = 0u;

                auto* link = botw::abi::call<ArrowLinkData*>(0x031271f0u, part_mgr, name_buf.ptr());
                if (static_cast<s32>(link->handleId) == -1) {
                    botw::abi::call<void>(0x031f9dc0u, ref.ptr(), nullptr);
                } else {
                    void* lock = botw::abi::call<void*>(0x0378d87cu, rawPtr(link->mgr));
                    void* proc = botw::abi::call<void*>(0x0378d8dcu, rawPtr(link->mgr),
                                                        static_cast<s32>(link->handleId),
                                                        static_cast<u32>(link->handleFlag));
                    if (proc != nullptr) {
                        void* target = dynamicCast<ActorTypeNode>(proc, 0xe8u);
                        botw::abi::call<void>(0x031f9dc0u, ref.ptr(), target);
                    }
                    if (lock != nullptr)
                        botw::abi::call<void>(0x030bb69cu, lock);
                }

                if (static_cast<u32>(ref->actor) != 0u)
                    botw::abi::call<void>(0x030e0984u, ref.ptr(), 0u);
                botw::abi::call<void>(0x03126cb0u, part_mgr, name_buf.ptr());
                botw::abi::call<void>(0x031f9d70u, ref.ptr(), 2u);
                ++idx;
            } while (idx < static_cast<u32>(*rawPtr(self->mArrowNum_s)));
        }
    }

    auto* base = reinterpret_cast<u8*>(self);
    botw::abi::call<void>(0x039883bcu, base + 0x170u, 2u);
    botw::abi::call<void>(0x039883bcu, base + 0x114u, 2u);
    botw::abi::call<void>(0x039883bcu, base + 0xa0u, 2u);
    botw::abi::call<void>(kAiDtor, self, 0u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(ksys::act::ai::ActionBase::kOperatorDelete, self);
}

void LastBossShootNormalArrowRoot::loadParams_() {
    getStaticParam(&mArrowNum_s, "ArrowNum");
    getStaticParam(&mAtMinDamage_s, "AtMinDamage");
    getStaticParam(&mAttackPower_s, "AttackPower");
    getStaticParam(&mAttackPowerForPlayer_s, "AttackPowerForPlayer");
    getStaticParam(&mBattleNodeOffsetLR_s, "BattleNodeOffsetLR");
    getStaticParam(&mBattleNodeOffsetUD_s, "BattleNodeOffsetUD");
    getStaticParam(&mIsPrepreNextArrow_s, "IsPrepreNextArrow");
    getStaticParam(&mArrowName_s, "ArrowName");
    getStaticParam(&mPartsName_s, "PartsName");
    getStaticParam(&mReflectOffset_s, "ReflectOffset");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool LastBossShootNormalArrowRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c0d0u, 0x1048c0ccu, 0x1011dcf8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1011dc80u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1011dc70u>>(type);
}

BOTW_EXPORT(0x02722ee0, &LastBossShootNormalArrowRoot::destroy);
BOTW_EXPORT(0x02724aa4, &LastBossShootNormalArrowRoot::loadParams_);

BOTW_EXPORT(0x02725d40, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02725d88, &LastBossShootNormalArrowRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
