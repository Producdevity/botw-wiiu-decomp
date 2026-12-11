// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWarpToScheduleAnchor.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct WarpAnchorNodeView {
    BOTW_PAD(0x00, 0x38);
    sead::Vector3f mPos38{};
};
BOTW_CHECK_OFFSET(WarpAnchorNodeView, mPos38, 0x38);

struct WarpAnchorActorView {
    BOTW_PAD(0x00, 0x274);
    sead::Vector3f mScale274{};
    BOTW_PAD(0x280, 0x8b4);
    be<u32> mFlagsB34{};
    BOTW_PAD(0xb38, 0xa0);
    be<f32> mFieldBd8{};
};
BOTW_CHECK_OFFSET(WarpAnchorActorView, mScale274, 0x274);
BOTW_CHECK_OFFSET(WarpAnchorActorView, mFlagsB34, 0xb34);
BOTW_CHECK_OFFSET(WarpAnchorActorView, mFieldBd8, 0xbd8);

struct WarpMatrix34f {
    be<f32> m[3][4]{};
};
BOTW_CHECK_SIZE(WarpMatrix34f, 0x30);

} // namespace

bool WarpToScheduleAnchor::oneShot_() {
    auto* node = botw::abi::call<WarpAnchorNodeView*>(0x0339a630u, detail::ptrOf(mActor),
                                                      &mAnchorName_d, &mUniqueName_d, 0);
    if (node == nullptr) {
        return true;
    }

    auto* actor = reinterpret_cast<WarpAnchorActorView*>(detail::ptrOf(mActor));
    botw::GuestLocal<sead::Vector3f> scale;
    *scale.ptr() = actor->mScale274;

    botw::GuestLocal<sead::Vector3f> pos;
    *pos.ptr() = node->mPos38;

    botw::GuestLocal<sead::Vector3f> rot;
    botw::abi::call<void>(0x031380f0u, rot.ptr(), node);

    botw::GuestLocal<WarpMatrix34f> mtx;
    botw::abi::call<void>(0x0243f28cu, mtx.ptr(), scale.ptr(), rot.ptr(), pos.ptr());
    detail::vcallAt<void>(detail::ptrOf(mActor), 0xe8, 0x2ac, mtx.ptr(), 0, 1);

    auto* rtti_guard = detail::globalPtr<be<u32>>(0x104868f4u);
    auto* rtti_slot = detail::globalPtr<be<u32>>(0x104868f8u);
    auto* cur_actor = reinterpret_cast<WarpAnchorActorView*>(detail::ptrOf(mActor));
    if (static_cast<u32>(*rtti_guard) == 0u) {
        *rtti_guard = 1u;
        *rtti_slot = 0x100ba5f8u;
    }
    if (cur_actor != nullptr && detail::vcallAt<u32>(cur_actor, 0xe8, 0x0c, rtti_slot) != 0u) {
        cur_actor->mFieldBd8 = pos->y;
        cur_actor->mFlagsB34 = static_cast<u32>(cur_actor->mFlagsB34) | 2u;
    }
    return true;
}

void WarpToScheduleAnchor::loadParams_() {
    getDynamicParam(&mAnchorName_d, "AnchorName");
    getDynamicParam(&mUniqueName_d, "UniqueName");
}

bool WarpToScheduleAnchor::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048af14u, 0x1048af18u, 0x100ba5c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100ba5b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ba5a8u>>(type);
}

BOTW_EXPORT(0x02459554, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x024595a8, &WarpToScheduleAnchor::oneShot_);
BOTW_EXPORT(0x024596d8, &WarpToScheduleAnchor::loadParams_);
BOTW_EXPORT(0x02459c10, &WarpToScheduleAnchor::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
