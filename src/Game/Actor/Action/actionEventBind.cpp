// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventBind.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

namespace {

struct BindUnitView {
    BOTW_PAD(0x00, 0x18);
    gptr<const char> mNodeName;
    be<s16> mBoneIdx;
    be<s16> mSubIdx;
    BOTW_PAD(0x20, 0x1c);
    be<f32> mOffsetMtx[12];
};
BOTW_CHECK_OFFSET(BindUnitView, mNodeName, 0x18);
BOTW_CHECK_OFFSET(BindUnitView, mBoneIdx, 0x1c);
BOTW_CHECK_OFFSET(BindUnitView, mSubIdx, 0x1e);
BOTW_CHECK_OFFSET(BindUnitView, mOffsetMtx, 0x3c);

inline f32 quietF32(be<f32> v) { return static_cast<f32>(static_cast<f64>(static_cast<f32>(v))); }

} // namespace

EventBind* EventBind::construct(EventBind* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<EventBind*>(detail::allocObject(0xc0u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x10, 0u);
    detail::writeField<u32>(self, 0x0c, 0x1003c604u);
    for (s32 off = 0x14; off < 0x30; off += 4)
        detail::writeField<u32>(self, off, 0u);
    for (s32 off = 0x30; off < 0x48; off += 8) {
        detail::writeField<u32>(self, off, 0x10263a00u);
        detail::writeField<u32>(self, off + 4, 0x10263910u);
    }
    botw::abi::call<void>(0x0312534cu, detail::addOffset(self, 0x48));
    detail::writeField<u32>(self, 0xb8, 0x1003c334u);
    detail::writeField<u32>(self, 0xbc, 0u);
    return self;
}

void EventBind::loadParams_() {
    getDynamicParam(&mRotOffsetX_d, "RotOffsetX");
    getDynamicParam(&mRotOffsetY_d, "RotOffsetY");
    getDynamicParam(&mRotOffsetZ_d, "RotOffsetZ");
    getDynamicParam(&mTransOffsetX_d, "TransOffsetX");
    getDynamicParam(&mTransOffsetY_d, "TransOffsetY");
    getDynamicParam(&mTransOffsetZ_d, "TransOffsetZ");
    getDynamicParam(&mIsContinueBind_d, "IsContinueBind");
    getDynamicParam(&mActorName_d, "ActorName");
    getDynamicParam(&mUniqueName_d, "UniqueName");
    getDynamicParam(&mNodeName_d, "NodeName");
    getAITreeVariable(&mEventBindUnit_a, "EventBindUnit");
}

bool EventBind::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104882ecu, 0x104882f0u, 0x1003c364u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1003c324u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1003c314u>>(type);
}

bool EventBind::init_(sead::Heap* heap) {
    (void)heap;
    detail::writePtr(detail::ptrOf(mEventBindUnit_a), 0x0, detail::fieldPtr(this, 0xb8));
    return true;
}

void EventBind::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* unit = reinterpret_cast<BindUnitView*>(detail::ptrOf(mBindUnit));
    if (unit == nullptr)
        unit = reinterpret_cast<BindUnitView*>(mInlineBindUnit);

    void* target = detail::vcallAt<void*>(this, 0x0c, 0x104);
    if (target == nullptr) {
        botw::abi::call<void>(0x030ea2e0u, this);
        return;
    }

    botw::abi::call<void>(0x0378dc60u, unit, target);
    detail::vcallAt<void>(unit, 0x14, 0x54, unit);
    detail::vcallAt<void>(&mNodeName_d, 4, 0x1c);

    unit->mBoneIdx = -1;
    unit->mSubIdx = -1;
    unit->mNodeName = mNodeName_d.mStringTop;

    constexpr f32 kDegToRad = 0.01745329238474369f;
    botw::GuestLocal<sead::Vector3f> rot;
    rot->x = static_cast<f32>(*detail::ptrOf(mRotOffsetX_d)) * kDegToRad;
    rot->y = static_cast<f32>(*detail::ptrOf(mRotOffsetY_d)) * kDegToRad;
    rot->z = static_cast<f32>(*detail::ptrOf(mRotOffsetZ_d)) * kDegToRad;

    botw::GuestLocal<sead::Vector3f> trans;
    trans->x = quietF32(*detail::ptrOf(mTransOffsetX_d));
    trans->y = quietF32(*detail::ptrOf(mTransOffsetY_d));
    trans->z = quietF32(*detail::ptrOf(mTransOffsetZ_d));

    botw::abi::call<void>(0x02000afcu, &unit->mOffsetMtx, rot.ptr(), trans.ptr());
    botw::abi::call<void>(0x03798804u, detail::ptrOf(mActor), unit);
    botw::abi::call<void>(0x030ea2ccu, this);
}

void EventBind::leave_() {
    u8 val_1 = detail::readField<u8>(detail::ptrOf(mIsContinueBind_d), 0x0);
    if (val_1 != 0) {
        return;
    }
    u32 val_2 = detail::readField<u32>(this, 0xbc);
    if (val_2 != 0) {
        botw::abi::call<void>(0x0379884cu, detail::ptrOf(mActor));
        detail::writeField<u32>(this, 0xbc, static_cast<u32>(0u));
        return;
    }
    botw::abi::call<void>(0x0379884cu, detail::ptrOf(mActor));
}

BOTW_EXPORT(0x0219a9f0, &EventBind::construct);
BOTW_EXPORT(0x0219ab9c, &EventBind::init_);
BOTW_EXPORT(0x0219abb0, &EventBind::enter_);
BOTW_EXPORT(0x0219ace4, &EventBind::leave_);
BOTW_EXPORT(0x0219ad54, &EventBind::loadParams_);

BOTW_EXPORT(0x0219c6ec, &EventBind::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
