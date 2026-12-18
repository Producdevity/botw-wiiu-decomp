// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDemoMotorcyclePutMaterials.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool DemoMotorcyclePutMaterials::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10486e74u, 0x10486e70u, 0x1000c244u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1000c234u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1000c224u>>(type);
}

bool DemoMotorcyclePutMaterials::init_(sead::Heap* heap) {
    (void)heap;
    return true;
}

void DemoMotorcyclePutMaterials::loadParams_() {
    getStaticParam(&mCloseSaddleFramesSincePut_s, "CloseSaddleFramesSincePut");
    getStaticParam(&mFinishCookFramesSincePut_s, "FinishCookFramesSincePut");
    getStaticParam(&mCloseSaddleFramesSincePutFairy_s, "CloseSaddleFramesSincePutFairy");
    getStaticParam(&mFinishCookFramesSincePutFairy_s, "FinishCookFramesSincePutFairy");
}

void DemoMotorcyclePutMaterials::leave_() {
    auto* gval_1 = detail::readGlobalPtr(0x10486d90u);
    if (gval_1 != nullptr) {
        if (detail::ptrOf(mActor) == nullptr) {
            if (0u == 0) {
                return;
            }
            f32 fres_2 = botw::abi::call<f32>(0x020956f0u, 0x7fcu, detail::globalPtr(0x10486d94u));
            if (!(fres_2 > 0.0f)) {
                return;
            }
            detail::writeGlobal<u8>(0x0000097eu, static_cast<u8>(0u));
            return;
        } else {
            u32 res_3 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc,
                                             detail::globalPtr(0x10486d94u));
            if (res_3 != 0) {
                if (detail::ptrOf(mActor) == nullptr) {
                    return;
                }
                f32 fres_4 = botw::abi::call<f32>(0x020956f0u,
                                                  detail::fieldPtr(detail::ptrOf(mActor), 0x7fc));
                if (!(fres_4 > 0.0f)) {
                    return;
                }
                detail::writeField<u8>(detail::ptrOf(mActor), 0x97e, static_cast<u8>(0u));
                return;
            } else {
                if (0u == 0) {
                    return;
                }
                f32 fres_5 = botw::abi::call<f32>(0x020956f0u, 0x7fcu);
                if (!(fres_5 > 0.0f)) {
                    return;
                }
                detail::writeGlobal<u8>(0x0000097eu, static_cast<u8>(0u));
                return;
            }
        }
    } else {
        detail::writeGlobal<u32>(0x10486d90u, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x10486d94u, static_cast<u32>(0x1000c2dcu));
        if (detail::ptrOf(mActor) == nullptr) {
            if (0u == 0) {
                return;
            }
            f32 fres_6 = botw::abi::call<f32>(0x020956f0u, 0x7fcu, detail::globalPtr(0x10486d94u));
            if (!(fres_6 > 0.0f)) {
                return;
            }
            detail::writeGlobal<u8>(0x0000097eu, static_cast<u8>(0u));
            return;
        } else {
            u32 res_7 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc,
                                             detail::globalPtr(0x10486d94u));
            if (res_7 != 0) {
                if (detail::ptrOf(mActor) == nullptr) {
                    return;
                }
                f32 fres_8 = botw::abi::call<f32>(0x020956f0u,
                                                  detail::fieldPtr(detail::ptrOf(mActor), 0x7fc));
                if (!(fres_8 > 0.0f)) {
                    return;
                }
                detail::writeField<u8>(detail::ptrOf(mActor), 0x97e, static_cast<u8>(0u));
                return;
            } else {
                if (0u == 0) {
                    return;
                }
                f32 fres_9 = botw::abi::call<f32>(0x020956f0u, 0x7fcu);
                if (!(fres_9 > 0.0f)) {
                    return;
                }
                detail::writeGlobal<u8>(0x0000097eu, static_cast<u8>(0u));
                return;
            }
        }
    }
}

namespace {

struct MotorcycleActorView {
    BOTW_PAD(0x000, 0x394);
    gptr<void> mASList{};
};
BOTW_CHECK_OFFSET(MotorcycleActorView, mASList, 0x394);

struct MotorcycleMgrView {
    BOTW_PAD(0x00, 0x88);
    be<f32> mProgress{};
};
BOTW_CHECK_OFFSET(MotorcycleMgrView, mProgress, 0x88);

struct BoneFormatBuf {
    u8 mData[0x30]{};
};
BOTW_CHECK_SIZE(BoneFormatBuf, 0x30);

[[maybe_unused]] s32 findBoneIndex(void* model, u32 str_guest_addr) {
    botw::GuestLocal<sead::SafeString> name;
#if BOTW_GUEST_LAYOUT
    name->mStringTop = gptr<const char>::from_raw(str_guest_addr);
    name->mVtable = gptr<const void>::from_raw(0x10263910u);
#else
    (void)str_guest_addr;
    name->mStringTop = "";
#endif
    return botw::abi::call<s32>(0x03985f28u, model, name.ptr());
}

} // namespace

void DemoMotorcyclePutMaterials::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    if (void* mgr = detail::readGlobalPtr(0x104636b0u)) {
        mIsFairy = botw::abi::call<s32>(0x02a10e1cu, mgr);
        const s32 total = botw::abi::call<s32>(0x02a0f520u, mgr);
        mMaterialCount = total - static_cast<s32>(mIsFairy);
        botw::abi::call<void>(0x02a10bf8u, mgr);
    } else {
        mMaterialCount = 0;
        mIsFairy = 0;
    }

    const auto* actor = reinterpret_cast<const MotorcycleActorView*>(detail::ptrOf(mActor));
    void* as_list = detail::ptrOf(actor->mASList);
    botw::abi::call<void>(0x03713060u, as_list, 17, 0,
                          static_cast<f32>(static_cast<s32>(mMaterialCount)));
    botw::abi::call<void>(0x03713060u, as_list, 25, 0,
                          static_cast<f32>(static_cast<s32>(mIsFairy)));

    const f32 neg_one = detail::readGlobal<f32>(0x1000c330u);
    {
        botw::GuestLocal<sead::SafeString> as_name;
#if BOTW_GUEST_LAYOUT
        as_name->mStringTop = gptr<const char>::from_raw(0x1000c360u);
        as_name->mVtable = gptr<const void>::from_raw(0x10263910u);
#else
        as_name->mStringTop = "PreCooking";
#endif
        botw::abi::call<void>(0x0370dcf8u, as_list, as_name.ptr(), 1, 0, 1, neg_one, neg_one);
    }

    if (static_cast<s32>(mIsFairy) > 0) {
        botw::GuestLocal<sead::SafeString> as_name;
#if BOTW_GUEST_LAYOUT
        as_name->mStringTop = gptr<const char>::from_raw(0x1000c334u);
        as_name->mVtable = gptr<const void>::from_raw(0x10263910u);
#else
        as_name->mStringTop = "PreCookingFairy";
#endif
        botw::abi::call<void>(0x0370dcf8u, as_list, as_name.ptr(), 2, 0, 1, neg_one, neg_one);
    }

    const u32 xlink_addr = (static_cast<s32>(mIsFairy) > 0) ? 0x1000c344u : 0x1000c36cu;
    botw::abi::call<void>(0x0383e968u, detail::ptrOf(mActor), detail::globalPtr(xlink_addr), 2, 0);

    if (void* model = detail::readPtr(detail::ptrOf(mActor), 0x330)) {
        mBoneLocRoot = findBoneIndex(model, 0x1000c384u);
        mBoneLocAnimRoot = findBoneIndex(model, 0x1000c390u);
        mBoneFairyAnimRoot = findBoneIndex(model, 0x1000c3a0u);

        botw::GuestLocal<BoneFormatBuf> fmt_buf;
        for (s32 i = 0; i < static_cast<s32>(mMaterialCount) + static_cast<s32>(mIsFairy); ++i) {
            const s32 mat_count = static_cast<s32>(mMaterialCount);
            void* bone_str = nullptr;
            if (i < mat_count) {
                bone_str = botw::abi::call<void*>(0x020732c0u, fmt_buf.ptr(),
                                                  detail::globalPtr(0x1000c3b0u), i + 1);
            } else {
                bone_str =
                    botw::abi::call<void*>(0x020732c0u, fmt_buf.ptr(),
                                           detail::globalPtr(0x1000c3bcu), (i + 1) - mat_count);
            }
            const s32 bone_idx = botw::abi::call<s32>(0x03985f28u, model, bone_str);
            const u32 slot = (static_cast<u32>(i) < 5u) ? static_cast<u32>(i) : 0u;
            mSlotBones[slot] = bone_idx;
        }
    }

    mTimer = neg_one;
}

void DemoMotorcyclePutMaterials::calc_() {
    const f32 zero = detail::readGlobal<f32>(0x1000c208u);
    if (static_cast<f32>(mTimer) < zero) {
        mTimer = zero;
        return;
    }

    auto* mgr1 = detail::readGlobalPtr<MotorcycleMgrView>(0x104636b0u);
    auto* mgr2 = detail::readGlobalPtr<void>(0x104637c0u);
    const auto* actor = reinterpret_cast<const MotorcycleActorView*>(detail::ptrOf(mActor));
    f32 ratio = botw::abi::call<f32>(0x0370e810u, detail::ptrOf(actor->mASList), 1, 0, 0);
    const f32 one = detail::readGlobal<f32>(0x1000c3d4u);
    if (mgr1) {
        const auto* actor2 = reinterpret_cast<const MotorcycleActorView*>(detail::ptrOf(mActor));
        const u32 frame = botw::abi::call<u32>(0x0370e3bcu, detail::ptrOf(actor2->mASList), 1, 0);
        botw::abi::call<void>(0x02072440u, this, mgr1, frame);
        if (ratio < zero) {
            mgr1->mProgress = zero;
        } else {
            if (ratio > one)
                ratio = one;
            mgr1->mProgress = ratio;
        }
    }

    const f32 prev_timer = static_cast<f32>(mTimer);
    botw::abi::call<void>(0x0379241cu, &mTimer, one);
    const f32 cur_timer = static_cast<f32>(mTimer);

    f32 close_frame = 0.0f;
    f32 finish_frame = 0.0f;
    if (static_cast<s32>(mIsFairy) > 0) {
        close_frame = static_cast<f32>(*detail::ptrOf(mCloseSaddleFramesSincePutFairy_s));
        finish_frame = static_cast<f32>(*detail::ptrOf(mFinishCookFramesSincePutFairy_s));
    } else {
        close_frame = static_cast<f32>(*detail::ptrOf(mCloseSaddleFramesSincePut_s));
        finish_frame = static_cast<f32>(*detail::ptrOf(mFinishCookFramesSincePut_s));
    }

    if (!(close_frame > cur_timer)) {
        botw::abi::call<void>(0x037946f0u, this, detail::globalPtr(0x1000c3d8u), 1, 0, 0,
                              detail::readGlobal<f32>(0x1000c330u));
    }

    if (prev_timer < finish_frame && !(finish_frame > cur_timer)) {
        if (mgr2)
            botw::abi::call<void>(0x02a33dc8u, mgr2);
        const auto* a1 = reinterpret_cast<const MotorcycleActorView*>(detail::ptrOf(mActor));
        botw::abi::call<void>(0x0370d910u, detail::ptrOf(a1->mASList), 1, 0, 1);
        const auto* a2 = reinterpret_cast<const MotorcycleActorView*>(detail::ptrOf(mActor));
        botw::abi::call<void>(0x0370d910u, detail::ptrOf(a2->mASList), 2, 0, 1);
    }

    if (!(close_frame > cur_timer) && !(finish_frame > cur_timer)) {
        detail::setFinished(this);
    }
}

BOTW_EXPORT(0x0207209c, &DemoMotorcyclePutMaterials::enter_);
BOTW_EXPORT(0x02072cfc, &DemoMotorcyclePutMaterials::calc_);
BOTW_EXPORT(0x02072f40, &DemoMotorcyclePutMaterials::leave_);
BOTW_EXPORT(0x020736f4, &DemoMotorcyclePutMaterials::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02072040, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02072094, &DemoMotorcyclePutMaterials::init_);
BOTW_EXPORT(0x02072fe4, &DemoMotorcyclePutMaterials::loadParams_);

} // namespace uking::action
