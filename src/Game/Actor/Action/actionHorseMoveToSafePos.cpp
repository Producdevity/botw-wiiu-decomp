// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionHorseMoveToSafePos.h"

#include "Game/Actor/Action/actionCommon.h"
#include <cmath>

namespace uking::action {

namespace {

struct HorseSafeCtrlView {
    BOTW_PAD(0x00, 0x2c);
    gptr<void> mNav2c{};
    BOTW_PAD(0x30, 0x164);
    be<u8> mByte194{};
    BOTW_PAD(0x195, 0x3f);
    be<u32> mFlags1d4{};
    BOTW_PAD(0x1d8, 0x80);
    be<u32> mFlags258{};
};
BOTW_CHECK_OFFSET(HorseSafeCtrlView, mNav2c, 0x2c);
BOTW_CHECK_OFFSET(HorseSafeCtrlView, mByte194, 0x194);
BOTW_CHECK_OFFSET(HorseSafeCtrlView, mFlags1d4, 0x1d4);
BOTW_CHECK_OFFSET(HorseSafeCtrlView, mFlags258, 0x258);

struct HorseSafeActorView {
    BOTW_PAD(0x00, 0x394);
    gptr<void> mSub394{};
};
BOTW_CHECK_OFFSET(HorseSafeActorView, mSub394, 0x394);

} // namespace

bool HorseMoveToSafePos::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489448u, 0x1048944cu, 0x1006c82cu>,
        sead::RuntimeTypeInfo::TypeNode<0x104874b0u, 0x104874bcu, 0x1006c79cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1006c78cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1006c77cu>>(type);
}

bool HorseMoveToSafePos::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x032ca8b0u, this, heap);
}

void HorseMoveToSafePos::loadParams_() {
    botw::abi::call<void>(0x032cbc04u, this); // uking::action::AnimalMoveGuidedBase::loadParams_
    getStaticParam(&mSearchRadius_s, "SearchRadius");
    getStaticParam(&mAreaThreshold_s, "AreaThreshold");
    getStaticParam(&mResolvePenetrationRadiusScale_s, "ResolvePenetrationRadiusScale");
    getStaticParam(&mResolvePenetrationSearchRadius_s, "ResolvePenetrationSearchRadius");
    getStaticParam(&mSetEndIfCurrentFaceIsSafe_s, "SetEndIfCurrentFaceIsSafe");
}

void HorseMoveToSafePos::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x032ca8b8u, this, params);
    auto* ctrl = detail::vcallAt<HorseSafeCtrlView*>(detail::ptrOf(mActor), 0xe8, 0x16c);
    if (ctrl == nullptr || (static_cast<u32>(ctrl->mFlags258) & 0xffffu) == 23u) {
        detail::setFailed(this);
        return;
    }

    if (detail::readBool(*detail::ptrOf(mSetEndIfCurrentFaceIsSafe_s))) {
        const u32 face = static_cast<u32>(ctrl->mFlags258) & 0xffffu;
        if (face != 23u) {
            bool is_safe = false;
            if (auto* nav = detail::ptrOf(ctrl->mNav2c)) {
                botw::GuestLocal<be<u32>> out(0u);
                is_safe = detail::vcallAt<u32>(nav, 0x00, 0x24, ctrl, face, 0u, out.ptr()) != 0u;
            } else {
                botw::GuestLocal<be<u32>> flag(static_cast<u32>(static_cast<u8>(ctrl->mByte194)));
                const f32 area = botw::abi::call<f32>(0x03465f94u, flag.ptr(), face);
                is_safe = !(detail::readGlobal<f32>(0x1006c778u) < std::fabs(area));
            }
            if (is_safe) {
                detail::setFinished(this);
                return;
            }
        }
    }

    if (botw::abi::call<u32>(0x022848b0u, this, ctrl) == 0u) {
        detail::setFailed(this);
    }
}

void HorseMoveToSafePos::calc_() {
    auto* ctrl = detail::vcallAt<HorseSafeCtrlView*>(detail::ptrOf(mActor), 0xe8, 0x16c);
    if (detail::vcallAt<u32>(this, 0x0c, 0x2c) == 0u &&
        detail::vcallAt<u32>(this, 0x0c, 0x24) == 0u && ctrl != nullptr &&
        (static_cast<u32>(ctrl->mFlags1d4) & 0x00041000u) == 0u) {
        bool run_idle = false;
        if (detail::ptrOf(mField54) == nullptr) {
            if (static_cast<u8>(mFlag58) != 0u) {
                if (botw::abi::call<u32>(0x02284c98u, this, ctrl) == 0u) {
                    detail::setFailed(this);
                }
                run_idle = true;
            }
        } else {
            if (static_cast<u8>(mFlag58) == 0u) {
                if (botw::abi::call<u32>(0x02284f90u, this, ctrl) != 0u) {
                    detail::setFailed(this);
                }
            }
            run_idle = true;
        }
        if (run_idle) {
            const f32 rate = detail::readGlobal<f32>(0x1006c84cu);
            auto* actor = reinterpret_cast<HorseSafeActorView*>(detail::ptrOf(mActor));
            botw::abi::call<void>(0x03713060u, detail::ptrOf(actor->mSub394), 1, 0, rate);
            botw::abi::call<void>(0x03713060u, detail::ptrOf(actor->mSub394), 2, 0, rate);
            botw::abi::call<void>(0x03713060u, detail::ptrOf(actor->mSub394), 9, 0, rate);
            auto* sub = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x424);
            auto* actor2 = reinterpret_cast<HorseSafeActorView*>(detail::ptrOf(mActor));
            auto* state = botw::abi::call<void*>(0x037966a8u, actor2);
            botw::abi::call<void>(0x03309c1cu, sub, detail::ptrOf(actor2->mSub394), state);
            return;
        }
    }
    botw::abi::call<void>(0x032ca9bcu, this);
}

void HorseMoveToSafePos::leave_() {
    botw::abi::call<void>(0x032cbc00u, this);
    u8 val_1 = detail::readField<u8>(this, 0x58);
    if (val_1 == 0) {
        u32 val_2 = detail::readField<u32>(this, 0x54);
        if (val_2 == 0) {
            return;
        }
        auto* gval_3 = detail::readGlobalPtr(0x1046fe50u);
        botw::abi::call<void>(0x03479bc8u, gval_3, val_2);
        detail::writeField<u32>(this, 0x54, static_cast<u32>(0u));
        return;
    } else {
        u32 res_4 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x16c);
        if (res_4 == 0) {
            detail::writeField<u8>(this, 0x58, static_cast<u8>(0u));
            u32 val_5 = detail::readField<u32>(this, 0x54);
            if (val_5 == 0) {
                return;
            }
            auto* gval_6 = detail::readGlobalPtr(0x1046fe50u);
            botw::abi::call<void>(0x03479bc8u, gval_6, val_5);
            detail::writeField<u32>(this, 0x54, static_cast<u32>(0u));
            return;
        } else {
            botw::abi::call<void>(0x034666c4u, res_4);
            detail::writeField<u8>(this, 0x58, static_cast<u8>(0u));
            u32 val_7 = detail::readField<u32>(this, 0x54);
            if (val_7 == 0) {
                return;
            }
            auto* gval_8 = detail::readGlobalPtr(0x1046fe50u);
            botw::abi::call<void>(0x03479bc8u, gval_8, val_7);
            detail::writeField<u32>(this, 0x54, static_cast<u32>(0u));
            return;
        }
    }
}

BOTW_EXPORT(0x02284b5c, &HorseMoveToSafePos::enter_);
BOTW_EXPORT(0x02284ff4, &HorseMoveToSafePos::calc_);
BOTW_EXPORT(0x022851ac, &HorseMoveToSafePos::leave_);
BOTW_EXPORT(0x022854c4, &HorseMoveToSafePos::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02284858, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022848ac, &HorseMoveToSafePos::init_);
BOTW_EXPORT(0x02285230, &HorseMoveToSafePos::loadParams_);

} // namespace uking::action
