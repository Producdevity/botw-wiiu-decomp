// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDemoCookPotCook.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct CookActorView {
    BOTW_PAD(0x00, 0x394);
    gptr<void> mModel394;
};
BOTW_CHECK_OFFSET(CookActorView, mModel394, 0x394);

struct CookMgrView {
    BOTW_PAD(0x00, 0x88);
    be<f32> mField88;
};
BOTW_CHECK_OFFSET(CookMgrView, mField88, 0x88);

struct SafeStringRaw {
    be<u32> mWord0{};
    be<u32> mWord1{};
};
BOTW_CHECK_SIZE(SafeStringRaw, 0x08);

} // namespace

bool DemoCookPotCook::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487e0cu, 0x10487e08u, 0x1002fb80u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1002fb70u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1002fb60u>>(type);
}

bool DemoCookPotCook::init_(sead::Heap* heap) { return true; }

void DemoCookPotCook::leave_() {
    mSlotA0 = -1;
    mSlotA1 = -1;
    mSlotB0 = -1;
    mSlotB1 = -1;
    mSlotC0 = -1;
    mSlotC1 = -1;
    for (int i = 0; i < 5; ++i) {
        mMaterialSlots[i].mId0 = -1;
        mMaterialSlots[i].mId1 = -1;
    }

    auto* actor = reinterpret_cast<CookActorView*>(detail::ptrOf(mActor));
    if (auto* model = detail::ptrOf(actor->mModel394)) {
        if (botw::abi::call<u32>(0x03794838u, this,
                                 static_cast<s32>(*detail::ptrOf(mMaterialTargetBone_s)),
                                 0u) == 0u) {
            botw::GuestLocal<SafeStringRaw> s1;
            const auto* src1 = detail::globalPtr<SafeStringRaw>(0x1002fb18u);
            s1->mWord0 = src1->mWord0;
            s1->mWord1 = src1->mWord1;
            botw::abi::call<void>(0x03712cfcu, model,
                                  static_cast<s32>(*detail::ptrOf(mMaterialTargetBone_s)), 0u,
                                  s1.ptr());

            botw::GuestLocal<SafeStringRaw> s2;
            const auto* src2 = detail::globalPtr<SafeStringRaw>(0x1002fb10u);
            s2->mWord0 = src2->mWord0;
            s2->mWord1 = src2->mWord1;
            botw::abi::call<void>(0x0370e720u, model,
                                  static_cast<s32>(*detail::ptrOf(mMaterialTargetBone_s)), 0u,
                                  s2.ptr());
        }
        botw::abi::call<void>(0x0370d910u, model,
                              static_cast<s32>(*detail::ptrOf(mFairyTargetBone_s)), 0u, 0u);
    }

    auto* cookMgr = detail::readGlobalPtr<CookMgrView>(0x104636b0u);
    if (!cookMgr) {
        return;
    }

    const s32 step = static_cast<s32>(mCookStep);
    if (step == 0) {
        cookMgr->mField88 = detail::readGlobal<f32>(0x1002fc80u);
        botw::abi::call<void>(0x02a10bf8u, cookMgr);
        mCookStep = 1;
    } else if (step == 3) {
        return;
    }

    if (!detail::readBool(*detail::ptrOf(mIsSuccess_d))) {
        botw::abi::call<void>(0x0383e968u, actor, detail::globalPtr(0x1002fcf8u), 2u, 0u);
        botw::abi::call<void>(0x02a10c80u, cookMgr);
        mCookStep = 3;
        return;
    }

    if (mIsGreatSuccess != 0) {
        botw::abi::call<void>(0x0383e968u, actor, detail::globalPtr(0x1002fcf0u), 0u, 0u);
        botw::abi::call<void>(0x0383e968u, actor, detail::globalPtr(0x1002fd00u), 1u, 0u);
    } else {
        botw::abi::call<void>(0x0383e968u, actor, detail::globalPtr(0x1002fcf0u), 2u, 0u);
    }
    botw::abi::call<void>(0x02a10c80u, cookMgr);
    mCookStep = 3;
}

void DemoCookPotCook::loadParams_() {
    getStaticParam(&mMaterialTargetBone_s, "MaterialTargetBone");
    getStaticParam(&mFairyTargetBone_s, "FairyTargetBone");
    getDynamicParam(&mIsSuccess_d, "IsSuccess");
    getAITreeVariable(&mCurrentCookResultHolder_a, "CurrentCookResultHolder");
}

BOTW_EXPORT(0x02156acc, &DemoCookPotCook::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02155210, &DemoCookPotCook::init_);
BOTW_EXPORT(0x0215607c, &DemoCookPotCook::leave_);
BOTW_EXPORT(0x021562b4, &DemoCookPotCook::loadParams_);

} // namespace uking::action
