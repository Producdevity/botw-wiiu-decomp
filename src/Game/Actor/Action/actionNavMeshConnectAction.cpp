// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNavMeshConnectAction.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

namespace {

struct NavNodeView {
    BOTW_PAD(0x00, 0x38);
    sead::Vector3f mPos38{};
};
BOTW_CHECK_OFFSET(NavNodeView, mPos38, 0x38);

struct NavListView {
    BOTW_PAD(0x00, 0x08);
    be<s32> mCount08{};
    gptr<gptr<NavNodeView>> mNodes0c{};
};
BOTW_CHECK_OFFSET(NavListView, mCount08, 0x08);
BOTW_CHECK_OFFSET(NavListView, mNodes0c, 0x0c);

struct NavSub4fcView {
    BOTW_PAD(0x00, 0x28);
    gptr<NavListView> mList28{};
};
BOTW_CHECK_OFFSET(NavSub4fcView, mList28, 0x28);

struct NavActorView {
    BOTW_PAD(0x00, 0x3a0);
    gptr<void> mSub3a0{};
    BOTW_PAD(0x3a4, 0x158);
    gptr<NavSub4fcView> mSub4fc{};
};
BOTW_CHECK_OFFSET(NavActorView, mSub3a0, 0x3a0);
BOTW_CHECK_OFFSET(NavActorView, mSub4fc, 0x4fc);

} // namespace

NavMeshConnectAction* NavMeshConnectAction::construct(NavMeshConnectAction* self,
                                                      const InitArg* arg) {
    if (!self) {
        self = static_cast<NavMeshConnectAction*>(detail::allocObject(0x48u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x0c, 0x1029b150u);
    for (s32 i = 0; i < 12; ++i) {
        detail::writeField<u32>(self, 0x10 + i * 4,
                                detail::readGlobal<u32>(0x10549864u + static_cast<u32>(i) * 4u));
    }
    self->mFlag44 = 0u;
    self->mField40 = detail::readGlobal<f32>(0x1029b118u);
    self->mFlag45 = 0u;
    return self;
}

void NavMeshConnectAction::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mFlag45 = 0;
    mField40 = detail::readGlobal<f32>(0x1029b11cu);
    mFlag44 = 0;

    botw::GuestLocal<sead::SafeString> key;
    *reinterpret_cast<be<u32>*>(key.ptr()) = 0x1029b124u;
    *(reinterpret_cast<be<u32>*>(key.ptr()) + 1) = 0x10263910u;

    auto* actor = reinterpret_cast<NavActorView*>(detail::ptrOf(mActor));
    const u32 connection =
        botw::abi::call<u32>(0x034bcbbcu, detail::ptrOf(actor->mSub3a0), key.ptr());
    if (connection == 0u) {
        return;
    }

    actor = reinterpret_cast<NavActorView*>(detail::ptrOf(mActor));
    auto* sub4fc = detail::ptrOf(actor->mSub4fc);
    auto* list = sub4fc != nullptr ? detail::ptrOf(sub4fc->mList28) : nullptr;
    if (list == nullptr || static_cast<s32>(list->mCount08) == 0 ||
        static_cast<s32>(list->mCount08) >= 2) {
        botw::abi::call<void>(0x034a9b38u, connection);
        return;
    }

    auto* node = detail::ptrOf(detail::ptrOf(list->mNodes0c)[0]);
    botw::GuestLocal<sead::Vector3f> rot;
    botw::abi::call<void>(0x031380f0u, rot.ptr(), node);

    auto* node2 = detail::ptrOf(detail::ptrOf(list->mNodes0c)[0]);
    botw::GuestLocal<sead::Vector3f> pos;
    pos->x = node2->mPos38.x;
    pos->y = node2->mPos38.y;
    pos->z = node2->mPos38.z;
    botw::abi::call<void>(0x02000afcu, mMtx10, rot.ptr(), pos.ptr());

    const f32 xz = detail::readGlobal<f32>(0x1029b118u);
    const f32 y = detail::readGlobal<f32>(0x1029b120u);
    botw::abi::call<void>(0x03c700b0u, mMtx10, mMtx10, xz, y, xz);
    mFlag44 = 1;
}

bool NavMeshConnectAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fe30u, 0x10492928u, 0x1029b108u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1029b0f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1029b0e8u>>(type);
}

BOTW_EXPORT(0x0326a708, &NavMeshConnectAction::construct);
BOTW_EXPORT(0x0326a7bc, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0326a818, &NavMeshConnectAction::enter_);
BOTW_EXPORT(0x0326ab30, &NavMeshConnectAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
