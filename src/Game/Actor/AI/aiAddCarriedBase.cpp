// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiAddCarriedBase.h"
#include "Game/Actor/AI/aiSubobjectThunk.h"
#include "Game/Actor/actorHelpers.h"

#include <cstring>

namespace uking::ai {

void AddCarriedBase::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    using CarrierType = sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x100c6c20u>;

    void* actor = rawPtr(mActor);
    void* carrier1 = dynamicCast<CarrierType>(botw::abi::call<void*>(0x0378af6cu, actor), 0xe8u);

    fieldAt<be<u32>>(actor, 0x364u) = static_cast<u32>(fieldAt<be<u32>>(actor, 0x364u)) | 0x4000u;
    fieldAt<be<u32>>(this, 0x34u) = 0u;

    void* sub38 = reinterpret_cast<u8*>(this) + 0x38u;
    botw::abi::call<void>(0x02b1ba18u, sub38);
    botw::abi::call<void>(0x02b1b11cu, sub38);

    void* sub_obj = virtualCall<void*>(this, 0x0Cu, 34u);
    void* carrier2 = dynamicCast<CarrierType>(botw::abi::call<void*>(0x0378af6cu, actor), 0xe8u);
    botw::abi::call<void>(0x0378dce8u, sub_obj, carrier2, 0u);
    virtualCall<void>(sub_obj, 0x14u, 9u, sub_obj);
    virtualCall<void>(this, 0x0Cu, 35u);
    fieldAt<u8>(sub_obj, 0x0cu) = 1u;

    if (void* trail = virtualCall<void*>(actor, 0xe8u, 99u)) {
        botw::abi::call<void>(0x032c6210u, trail, carrier1);
        fieldAt<be<f32>>(trail, 0x10cu) = botw::abi::call<f32>(0x02b665a4u, actor);

        const u32 arg_1ce0 = botw::abi::call<u32>(0x02951ce0u, actor);
        botw::GuestLocal<actor::Mtx34> mtx_c0;
        const f32 c_6c30 = static_cast<f32>(botw::global_at<be<f32>, 0x100c6c30u>());
        f32 trail_off = 0.0f;
        if (botw::abi::call<u32>(0x02b74f60u, actor, arg_1ce0, mtx_c0.ptr()) == 0u) {
            botw::abi::call<void>(0x032c4ef8u, trail, static_cast<u8*>(actor) + 0x1f8u, c_6c30);
            trail_off = botw::abi::call<f32>(0x032c5f38u, trail);
        } else {
            botw::GuestLocal<actor::Mtx34> mtx_60;
            std::memcpy(mtx_60.ptr(), mtx_c0.ptr(), sizeof(actor::Mtx34));
            botw::abi::call<void>(0x02b16670u, sub38, mtx_60.ptr());
            botw::GuestLocal<actor::Mtx34> mtx_90;
            botw::abi::call<void>(0x02b1520cu, mtx_90.ptr(), sub38, mtx_c0.ptr());
            botw::abi::call<void>(0x032c4ef8u, trail, mtx_90.ptr(), c_6c30);
            trail_off = botw::abi::call<f32>(0x032c5f38u, trail);
        }

        if (getGParamList() != nullptr) {
            auto get_elem30 = [this]() -> const void* {
                const void* gp = getGParamList();
                const u32 count = static_cast<u32>(fieldAt<be<u32>>(gp, 0x240u));
                const void* arr = rawPtr(fieldAt<gptr<void>>(gp, 0x244u));
                if (count > 0x1eu)
                    arr = static_cast<const u8*>(arr) + 0x1eu * 4u;
                return rawPtr(fieldAt<gptr<void>>(arr, 0x0u));
            };
            if (get_elem30() != nullptr) {
                const s32 val_98 = static_cast<s32>(fieldAt<be<s32>>(get_elem30(), 0x98u));
                botw::abi::call<void>(0x02b15428u, sub38, trail_off, static_cast<f32>(val_98));
            }
        }

        const u32 arg_1ca0 = botw::abi::call<u32>(0x02951ca0u, actor);
        virtualCall<void>(this, 0x0Cu, 36u, arg_1ca0);
    }

    botw::abi::call<void>(0x03798804u, rawPtr(mActor), sub_obj);
    void* carrier3 =
        dynamicCast<CarrierType>(botw::abi::call<void*>(0x0378af6cu, rawPtr(mActor)), 0xe8u);
    if (carrier3 != nullptr) {
        botw::abi::call<void>(0x02b749d8u, actor, carrier3);
        botw::abi::call<void>(0x02b74a50u, actor, carrier3);
    }

    botw::abi::call<void>(0x03799990u, rawPtr(mActor), botw::global_ptr_at<u8, 0x10549dd0u>(),
                          botw::global_ptr_at<u8, 0x10549dd0u>());
    botw::abi::call<void>(0x02b15538u, sub38);
    botw::abi::call<void>(0x02b16a54u, sub38);

    const u8 nul = botw::global_at<u8, 0x10263a00u>();
    if (static_cast<u8>(*mHoldOnXLinkKey_s.cstr()) != nul) {
        mHoldOnXLinkKey_s.callAssureTermination();
        botw::abi::call<void>(0x0383e968u, rawPtr(mActor), mHoldOnXLinkKey_s.cstr(), 1u, 0u);
    }

    botw::abi::call<void>(kAiChangeChildByName, this,
                          botw::global_ptr_at<const char, 0x100c6c40u>(), 0u);
}

bool AddCarriedBase::updateForPreDelete() { return callSubobject<0x38u, 0x02b1b9f0u, bool>(this); }

void AddCarriedBase::loadParams_() {
    getStaticParam(&mFailDistance_s, "FailDistance");
    getStaticParam(&mIsRecoverCharCtrlAxis_s, "IsRecoverCharCtrlAxis");
    getStaticParam(&mIsUseConstraint_s, "IsUseConstraint");
    getStaticParam(&mHoldOnXLinkKey_s, "HoldOnXLinkKey");
}

bool AddCarriedBase::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b154u, 0x1048b158u, 0x100c6c10u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100c6c00u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100c6bf0u>>(type);
}

bool AddCarriedBase::hasUpdateForPreDeleteCb() { return true; }

BOTW_EXPORT(0x024be090, &AddCarriedBase::enter_);

BOTW_EXPORT(0x024beb4c, &AddCarriedBase::loadParams_);

BOTW_EXPORT(0x024bef88, &AddCarriedBase::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x024c057c, &AddCarriedBase::hasUpdateForPreDeleteCb);

BOTW_EXPORT(0x024bf044, &AddCarriedBase::updateForPreDelete);

BOTW_EXPORT(0x024c0574, &AddCarriedBase::updateForPreDelete);

} // namespace uking::ai
