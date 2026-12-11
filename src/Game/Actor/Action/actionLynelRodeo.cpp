// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionLynelRodeo.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct LynelRodeoCompView {
    BOTW_PAD(0x00, 0x100);
    be<u32> mFlags100{};
    BOTW_PAD(0x104, 0xe1);
    be<s8> mState1e5{};
};
BOTW_CHECK_OFFSET(LynelRodeoCompView, mFlags100, 0x100);
BOTW_CHECK_OFFSET(LynelRodeoCompView, mState1e5, 0x1e5);

struct LynelRodeoActorView {
    BOTW_PAD(0x00, 0x394);
    gptr<void> mCtrl394{};
};
BOTW_CHECK_OFFSET(LynelRodeoActorView, mCtrl394, 0x394);

} // namespace

void LynelRodeo::calc_() {
    auto* actor = reinterpret_cast<LynelRodeoActorView*>(detail::ptrOf(mActor));
    auto* comp = detail::vcallAt<LynelRodeoCompView*>(actor, 0xe8, 0x41c);
    if (!comp || (static_cast<u32>(comp->mFlags100) & 0xffu) == 0) {
        detail::setFailed(this);
        return;
    }
    auto* ctrl = detail::ptrOf(actor->mCtrl394);
    if (!ctrl) {
        detail::setFailed(this);
        return;
    }
    auto* phys = botw::abi::call<void*>(0x037966a8u, actor);
    if (!phys) {
        return;
    }
    botw::abi::call<void>(0x03309c1cu, comp, ctrl, phys);
    if (static_cast<s8>(comp->mState1e5) < 0) {
        detail::setFinished(this);
    }
    if (botw::abi::call<u32>(0x03794838u, this, 0u, 0u) != 0) {
        detail::setFinished(this);
    }
}

bool LynelRodeo::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489a10u, 0x10489a14u, 0x1007b320u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1007b310u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1007b300u>>(type);
}

bool LynelRodeo::init_(sead::Heap* heap) { return true; }

void LynelRodeo::loadParams_() {
    getStaticParam(&mForwardSpeed_s, "ForwardSpeed");
    getStaticParam(&mSideSpeed_s, "SideSpeed");
    getStaticParam(&mRotSpeed_s, "RotSpeed");
    getStaticParam(&mTurnCheckAngleStep_s, "TurnCheckAngleStep");
}

void LynelRodeo::leave_() {
    u32 res_1 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x41c);
    if (res_1 == 0) {
        u32 res_2 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
        if (res_2 == 0) {
            return;
        }
        botw::abi::call<void>(0x0344a2c8u, res_2, 0.0f);
        botw::abi::call<void>(0x0344a2b8u, res_2, 1.0f);
        return;
    } else {
        botw::abi::call<void>(0x032fdfbcu, (res_1 + 8u), 0u);
        u32 res_3 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
        if (res_3 == 0) {
            return;
        }
        botw::abi::call<void>(0x0344a2c8u, res_3, 0.0f);
        botw::abi::call<void>(0x0344a2b8u, res_3, 1.0f);
        return;
    }
}

BOTW_EXPORT(0x022ee62c, &LynelRodeo::calc_);
BOTW_EXPORT(0x022ee72c, &LynelRodeo::leave_);
BOTW_EXPORT(0x022ee954, &LynelRodeo::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x022ee518, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022ee56c, &LynelRodeo::init_);
BOTW_EXPORT(0x022ee7ac, &LynelRodeo::loadParams_);

} // namespace uking::action
