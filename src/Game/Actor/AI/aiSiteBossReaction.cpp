// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSiteBossReaction.h"
#include "Game/Actor/AI/aiSkeleton.h"
#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actorCastView.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

struct SiteBossReactionActorView {
    BOTW_PAD(0x00, 0xea4);
    be<u16> mFlagsEa4{};
    BOTW_PAD(0xea6, 0x5a);
    be<u32> mFlagsF00{};
    BOTW_PAD(0xf04, 0xa00);
    u8 mField1904{};
    u8 mField1905{};
    u8 mField1906{};
    u8 mField1907{};
};
BOTW_CHECK_OFFSET(SiteBossReactionActorView, mFlagsEa4, 0xea4);
BOTW_CHECK_OFFSET(SiteBossReactionActorView, mFlagsF00, 0xf00);
BOTW_CHECK_OFFSET(SiteBossReactionActorView, mField1904, 0x1904);
BOTW_CHECK_OFFSET(SiteBossReactionActorView, mField1906, 0x1906);
BOTW_CHECK_OFFSET(SiteBossReactionActorView, mField1907, 0x1907);

} // namespace

void SiteBossReaction::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x025a1fccu, this);
    mField42 = 0u;
    void* actor = detail::ptrOf(mActor);
    detail::writeField<u32>(actor, 0x364, detail::readField<u32>(actor, 0x364) & 0xffffffdfu);
    mField44 = 0u;

    auto* boss = uking::action::dynamicCastActor<SiteBossReactionActorView, 0x10487aa4u,
                                                 0x10487aa0u, 0x10157534u>(mActor);
    if (!boss)
        return;

    if (boss->mField1904 == 0u) {
        boss->mField1904 = 1u;
        boss->mField1907 = boss->mField1906;
    }
    boss->mField1906 = static_cast<u8>(boss->mField1906 | 1u);

    if (botw::abi::call<u32>(0x025a1ff0u, this) != 0u) {
        if (detail::readBool(*mIsChangeEffectiveDamage_s))
            botw::abi::call<void>(0x028bf8a0u, this);
        mField40 = 0u;
        mField41 = 0u;
        botw::abi::call<void>(0x025a1ce8u, this, params);
        return;
    }

    void* cur_actor = detail::ptrOf(mActor);
    bool force_flag = detail::readField<u32>(cur_actor, 0xfc) != 0u;
    if (!force_flag) {
        if (void* sub_4fc = detail::readPtr(cur_actor, 0x4fc))
            force_flag = ((detail::readField<u32>(sub_4fc, 0x0) >> 17) & 1u) != 0u;
        if (!force_flag)
            force_flag = botw::abi::call<u32>(0x028bf794u, this, boss) != 0u;
    }
    if (force_flag) {
        if (((static_cast<u16>(boss->mFlagsEa4) >> 9) & 1u) == 0u) {
            boss->mFlagsF00 = static_cast<u32>(boss->mFlagsF00) | 0x800u;
            botw::abi::call<void>(0x037b8284u, this, botw::global_ptr_at<const char, 0x10157608u>(),
                                  nullptr);
        }
        return;
    }

    void* react_mgr = botw::abi::call<void*>(0x02b62bc8u, detail::ptrOf(mActor));
    if (react_mgr) {
        const s32 dmg_type = detail::vcallAt<s32>(react_mgr, 0x1c, 0x44);
        if (botw::abi::call<u32>(0x028bf7f4u, this, react_mgr, boss) != 0u) {
            if (dmg_type == 9) {
                botw::abi::call<void>(0x037b8284u, this,
                                      botw::global_ptr_at<const char, 0x10157624u>(), nullptr);
                boss->mFlagsF00 = static_cast<u32>(boss->mFlagsF00) & 0xfbffffffu;
                return;
            }
            if (((static_cast<u32>(boss->mFlagsF00) >> 26) & 1u) != 0u)
                botw::abi::call<void>(0x028bf8a0u, this);
            detail::vcallAt<void>(this, 0x0c, 0x144, 0u);
            boss->mFlagsF00 = static_cast<u32>(boss->mFlagsF00) & 0xfbffffffu;
            return;
        }

        if (detail::vcallAt<u32>(react_mgr, 0x1c, 0x4c, 0u) != 0u && dmg_type == 22) {
            if (!detail::readBool(*mIsChangeEffectiveDamage_s))
                detail::vcallAt<void>(this, 0x0c, 0x144, 0u);
            else
                botw::abi::call<void>(0x028bfbacu, this);
            return;
        }

        if (dmg_type == 12 || dmg_type == 9 || dmg_type == 11) {
            auto* cast_boss =
                uking::action::dynamicCastActor<SiteBossReactionActorView, 0x10487aa4u, 0x10487aa0u,
                                                0x10157534u>(mActor);
            if (cast_boss && ((static_cast<u16>(cast_boss->mFlagsEa4) >> 8) & 1u) != 0u) {
                mField40 = 0u;
                mField42 = 1u;
                mField41 = 0u;
                botw::abi::call<void>(0x025a1ce8u, this, params);
                return;
            }
        } else if (dmg_type == 21 || dmg_type == 22) {
            if (detail::readBool(*mIsChangeEffectiveDamage_s)) {
                botw::abi::call<void>(0x028bfbacu, this);
                return;
            }
            auto* cast_boss =
                uking::action::dynamicCastActor<SiteBossReactionActorView, 0x10487aa4u, 0x10487aa0u,
                                                0x10157534u>(mActor);
            if (cast_boss) {
                const u16 flags_ea4 = static_cast<u16>(cast_boss->mFlagsEa4);
                if (((flags_ea4 >> 1) & 1u) != 0u &&
                    ((((flags_ea4 >> 2) & 1u) != 0u && dmg_type == 21) || dmg_type == 22)) {
                    detail::vcallAt<void>(this, 0x0c, 0x144, 0u);
                    return;
                }
            }
        } else if (dmg_type == 7 || dmg_type == 8) {
            auto* cast_boss =
                uking::action::dynamicCastActor<SiteBossReactionActorView, 0x10487aa4u, 0x10487aa0u,
                                                0x10157534u>(mActor);
            if (cast_boss) {
                const u16 flags_ea4 = static_cast<u16>(cast_boss->mFlagsEa4);
                if (((flags_ea4 >> 1) & 1u) != 0u) {
                    cast_boss->mFlagsEa4 = static_cast<u16>(flags_ea4 | 0x20u);
                    mField40 = 0u;
                    mField41 = 0u;
                    botw::abi::call<void>(0x025a1ce8u, this, params);
                    return;
                }
            }
        }
    }

    mField40 = 0u;
    mField41 = 0u;
    botw::abi::call<void>(0x025a1ce8u, this, params);
}

void SiteBossReaction::loadParams_() {
    botw::abi::call<void>(0x025a1c34u, this); // uking::ai::EnemyDefaultReaction::loadParams_
    getStaticParam(&mIsChangeEffectiveDamage_s, "IsChangeEffectiveDamage");
}

bool SiteBossReaction::init_(sead::Heap* heap) { return true; }

bool SiteBossReaction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048db3cu, 0x1048db38u, 0x101574e4u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b1d4u, 0x1048b1d8u, 0x101574d4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101574c4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101574b4u>>(type);
}

BOTW_EXPORT(0x028bfe80, &SiteBossReaction::enter_);
BOTW_EXPORT(0x028c0f50, &SiteBossReaction::loadParams_);

BOTW_EXPORT(0x028bf738, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x028bf78c, &SiteBossReaction::init_);
BOTW_EXPORT(0x028c194c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028c1994, &SiteBossReaction::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
