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

[[maybe_unused]] void setupBoneAccessor(void* dst, void* model, const char* bone_name) {
    botw::GuestLocal<sead::SafeString> ss;
    ss->mStringTop = bone_name;
#if BOTW_GUEST_LAYOUT
    ss->mVtable = gptr<const void>::from_raw(0x10263910u);
#endif
    botw::abi::call<void>(0x0398863cu, dst, model, ss.ptr());
}

} // namespace

bool DemoCookPotCook::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487e0cu, 0x10487e08u, 0x1002fb80u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1002fb70u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1002fb60u>>(type);
}

bool DemoCookPotCook::init_(sead::Heap* heap) {
    (void)heap;
    return true;
}

void DemoCookPotCook::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mIsGreatSuccess = 0;
    if (void* holder_slot = detail::ptrOf(mCurrentCookResultHolder_a)) {
        void* holder = detail::readPtr(holder_slot, 0x00);
        if (detail::readGlobal<u32>(0x10487e14u) == 0u) {
            detail::writeGlobal<u32>(0x10487e14u, 1u);
            detail::writeGlobal<u32>(0x10487e10u, 0x1002fbf8u);
        }
        if (!holder ||
            detail::vcallAt<u32>(holder, 0x00, 0x0c, detail::globalPtr(0x10487e10u)) == 0u) {
            holder = nullptr;
        }
        void* mgr_a = detail::readGlobalPtr(0x10469978u);
        if (holder != nullptr && mgr_a != nullptr) {
            mIsGreatSuccess = detail::readField<u8>(holder, 0x1e0);
            botw::abi::call<void>(0x02eb5ab8u, mgr_a, detail::fieldPtr(holder, 0x04));
            botw::abi::call<void>(0x02db9f78u, detail::fieldPtr(holder, 0x04));
        }
        if (void* mgr_b = detail::readGlobalPtr(0x10464048u)) {
            botw::abi::call<void>(0x02dbb350u, mgr_b);
        }
    }

    mFairyCount = 0;
    mMaterialCount = 0;
    mCookStep = 0;
    if (void* cook_mgr = detail::readGlobalPtr(0x104636b0u)) {
        mMaterialCount = botw::abi::call<s32>(0x02a0f520u, cook_mgr);
        const s32 fairy_cnt = botw::abi::call<s32>(0x02a10e1cu, cook_mgr);
        mFairyCount = fairy_cnt;
        if (detail::readBool(*detail::ptrOf(mIsSuccess_d))) {
            mMaterialCount = static_cast<s32>(mMaterialCount) - fairy_cnt;
        } else {
            mFairyCount = 0;
        }
    }

    if (void* as_list = detail::readPtr(detail::ptrOf(mActor), 0x394)) {
        botw::abi::call<void>(0x03713060u, as_list, 17, 0,
                              static_cast<f32>(static_cast<s32>(mMaterialCount)));
        botw::abi::call<void>(0x03713060u, as_list, 25, 0,
                              static_cast<f32>(static_cast<s32>(mFairyCount)));
    }

    if (void* model = detail::readPtr(detail::ptrOf(mActor), 0x330)) {
        setupBoneAccessor(detail::fieldPtr(this, 0x28), model,
                          detail::globalPtr<const char>(0x1002fc50u));
        setupBoneAccessor(detail::fieldPtr(this, 0x48), model,
                          detail::globalPtr<const char>(0x1002fc5cu));
        setupBoneAccessor(detail::fieldPtr(this, 0x68), model,
                          detail::globalPtr<const char>(0x1002fc6cu));

        botw::GuestLocal<sead::FixedSafeString<64>> unused_str;
        unused_str->mStringTop = unused_str->mBuffer;
#if BOTW_GUEST_LAYOUT
        unused_str->mVtable = gptr<const void>::from_raw(0x10263950u);
#endif
        unused_str->mBufferSize = 64;
        botw::abi::call<void>(0x030b0fbcu, unused_str.ptr());
        unused_str->mBuffer[0] = static_cast<char>(detail::readGlobal<u8>(0x10263a00u));
#if BOTW_GUEST_LAYOUT
        unused_str->mVtable = gptr<const void>::from_raw(0x1002fbc0u);
#endif

        for (s32 i = 0; i < static_cast<s32>(mMaterialCount) + static_cast<s32>(mFairyCount); ++i) {
            const s32 mat_count = static_cast<s32>(mMaterialCount);
            const u32 slot = (static_cast<u32>(i) < 5u) ? static_cast<u32>(i) : 0u;
            void* dst = detail::fieldPtr(&mMaterialSlots[slot], 0x04);
            const char* bone_name = nullptr;
            if (i < mat_count) {
                bone_name =
                    detail::readGlobalPtr<const char>(0x10463010u + static_cast<u32>(i) * 4u);
            } else {
                const u32 fairy_idx = static_cast<u32>(i - mat_count);
                bone_name = detail::readGlobalPtr<const char>(0x10463024u + fairy_idx * 4u);
            }
            setupBoneAccessor(dst, model, bone_name);
        }
    }
}

void DemoCookPotCook::calc_() {
    if (detail::vcallAt<u32>(this, 0x0c, 0x2c) != 0u ||
        detail::vcallAt<u32>(this, 0x0c, 0x24) != 0u) {
        return;
    }

    auto* cook_mgr = detail::readGlobalPtr<CookMgrView>(0x104636b0u);
    auto* actor = reinterpret_cast<CookActorView*>(detail::ptrOf(mActor));
    if (!cook_mgr) {
        return;
    }

    const u32 step = static_cast<u32>(static_cast<s32>(mCookStep));
    const f32 min_val = detail::readGlobal<f32>(0x1002fc80u);
    if (step == 0u) {
        mCookStep = 1;
        botw::abi::call<void>(0x02155590u, this, 0x1002fcd4u, 0x1002fca8u);
        cook_mgr->mField88 = min_val;
        botw::abi::call<void>(0x02a10bf8u, cook_mgr);
        return;
    }

    if (step == 1u) {
        botw::abi::call<void>(0x0215563cu, this);
        const u32 done = botw::abi::call<u32>(0x02155c18u, this);
        const f32 max_val = detail::readGlobal<f32>(0x1002fc8cu);
        if (done != 0u) {
            mCookStep = 2;
            cook_mgr->mField88 = max_val;
            if (detail::readField<u8>(detail::ptrOf(mIsSuccess_d), 0x0) != 0) {
                botw::abi::call<void>(0x02155590u, this, 0x1002fc90u, 0x1002fce0u);
            } else {
                botw::abi::call<void>(0x02155590u, this, 0x1002fcb8u, 0u);
            }
            return;
        }

        if (void* model = detail::ptrOf(actor->mModel394)) {
            botw::GuestLocal<SafeStringRaw> s1;
            const auto* src1 = detail::globalPtr<SafeStringRaw>(0x1002fb08u);
            s1->mWord0 = src1->mWord0;
            s1->mWord1 = src1->mWord1;
            const f32 num = botw::abi::call<f32>(0x03712cfcu, model, 0u, 0u, s1.ptr());

            botw::GuestLocal<SafeStringRaw> s2;
            const auto* src2 = detail::globalPtr<SafeStringRaw>(0x1002fb18u);
            s2->mWord0 = src2->mWord0;
            s2->mWord1 = src2->mWord1;
            const f32 den = botw::abi::call<f32>(0x03712cfcu, model, 0u, 0u, s2.ptr());

            f32 ratio = num / den;
            if (ratio < min_val) {
                cook_mgr->mField88 = min_val;
                return;
            }
            if (ratio > max_val) {
                ratio = max_val;
            }
            cook_mgr->mField88 = ratio;
            return;
        }
    } else if (step == 2u) {
        botw::abi::call<void>(0x0215563cu, this);
        if (botw::abi::call<u32>(0x02155c18u, this) != 0u) {
            if (detail::readField<u8>(detail::ptrOf(mIsSuccess_d), 0x0) == 0) {
                botw::abi::call<void>(0x0383e968u, actor, detail::globalPtr(0x1002fca0u), 2u, 0u);
            } else if (mIsGreatSuccess == 0) {
                botw::abi::call<void>(0x0383e968u, actor, detail::globalPtr(0x1002fc98u), 2u, 0u);
            } else {
                botw::abi::call<void>(0x0383e968u, actor, detail::globalPtr(0x1002fc98u), 0u, 0u);
                botw::abi::call<void>(0x0383e968u, actor, detail::globalPtr(0x1002fcc4u), 1u, 0u);
            }
            mCookStep = 3;
            botw::abi::call<void>(0x02a10c80u, cook_mgr);
            setFinished();
        }
    }
}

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
BOTW_EXPORT(0x02155218, &DemoCookPotCook::enter_);
BOTW_EXPORT(0x02155c60, &DemoCookPotCook::calc_);
BOTW_EXPORT(0x0215607c, &DemoCookPotCook::leave_);
BOTW_EXPORT(0x021562b4, &DemoCookPotCook::loadParams_);

} // namespace uking::action
