#include <cstddef>

#include "KingSystem/ActorSystem/actActorParamMgr.h"
#include "botw/globals.h"

namespace ksys::act {
namespace {

struct ParamResource {
    BOTW_PAD(0x00, 0x190);
    be<u32> mType;
    sead::BufferedSafeString mPath;
};
BOTW_CHECK_OFFSET(ParamResource, mType, 0x190);
BOTW_CHECK_OFFSET(ParamResource, mPath, 0x194);

struct ActorLoadUnit {
    BOTW_PAD(0x00, 0x284);
    sead::SafeString mPath;
};
BOTW_CHECK_OFFSET(ActorLoadUnit, mPath, 0x284);

struct ParamHandle {
    BOTW_PAD(0x00, 0x08);
    gptr<ActorLoadUnit> mUnit;
    BOTW_PAD(0x0c, 0x24);
};
BOTW_CHECK_OFFSET(ParamHandle, mUnit, 0x08);
BOTW_CHECK_SIZE(ParamHandle, 0x30);

struct ParamHandleList {
    be<u32> mCount;
    gptr<ParamHandle> mHandles;
};
BOTW_CHECK_SIZE(ParamHandleList, 8);

struct ParamLoadState {
    BOTW_PAD(0x00, 0x06);
    u8 mLoadFailed;
    BOTW_PAD(0x07, 0x01);
    sead::SafeString mName;
    BOTW_PAD(0x10, 0x54);
    be<u32> mActiveList;
    gptr<ParamResource> mResources[25];
    ParamHandleList mLists[2];
    be<u32> mCursors[2];

    be<u32>& activeCursor() {
#if BOTW_GUEST_LAYOUT
        return *botw::guest_to_host<be<u32>>(botw::host_to_guest(mCursors) +
                                             static_cast<u32>(mActiveList * sizeof(be<u32>)));
#else
        return mCursors[mActiveList];
#endif
    }

    ParamHandle* reserveHandle() {
        const u32 index = activeCursor()++;
        return handleAt(index);
    }

    void rollbackHandle() { --activeCursor(); }

    void registerResource(u32 type, ParamResource* resource) {
        mResources[type < 25 ? type : 0] = resource;
#if BOTW_GUEST_LAYOUT
        // Preserve the guest fault if a dummy resource fails its type check.
        const u32 address = botw::host_to_guest(resource) + offsetof(ParamResource, mType);
        *botw::guest_to_host<be<u32>>(address) = type;
#else
        resource->mType = type;
#endif
    }

    ParamHandle* handleAt(u32 index) const {
#if BOTW_GUEST_LAYOUT
        const auto* list = botw::guest_to_host<ParamHandleList>(
            botw::host_to_guest(mLists) + static_cast<u32>(mActiveList * sizeof(ParamHandleList)));
#else
        const auto* list = &mLists[mActiveList];
#endif
        const u32 slot = index < list->mCount ? index : 0;
#if BOTW_GUEST_LAYOUT
        return botw::guest_to_host<ParamHandle>(list->mHandles.raw() +
                                                static_cast<u32>(slot * sizeof(ParamHandle)));
#else
        return list->mHandles + slot;
#endif
    }
};
BOTW_CHECK_OFFSET(ParamLoadState, mLoadFailed, 0x06);
BOTW_CHECK_OFFSET(ParamLoadState, mName, 0x08);
BOTW_CHECK_OFFSET(ParamLoadState, mActiveList, 0x64);
BOTW_CHECK_OFFSET(ParamLoadState, mResources, 0x68);
BOTW_CHECK_OFFSET(ParamLoadState, mLists, 0xcc);
BOTW_CHECK_OFFSET(ParamLoadState, mCursors, 0xdc);
BOTW_CHECK_SIZE(ParamLoadState, 0xe4);

BOTW_EXPORT(0x03743a18, &ParamLoadState::registerResource);
BOTW_EXPORT(0x03743b58, &ParamLoadState::reserveHandle);
BOTW_EXPORT(0x03743b94, &ParamLoadState::rollbackHandle);

struct ParamResourceBase {
    gptr<be<u32>> mVtable;
};

template <u32 Guard, u32 TypeInfo, bool GuardFirst = false>
ParamResource* getParamResource(const ParamHandle* handle) {
    auto* resource = botw::abi::call<ParamResourceBase*>(0x037e61a8, handle);
    auto& initialized = botw::global_at<be<u32>, Guard>();
    auto& type = botw::global_at<be<u32>, TypeInfo>();
    if (!initialized) {
        if constexpr (GuardFirst)
            initialized = 1;
        type = 0x1030bf18;
        if constexpr (!GuardFirst)
            initialized = 1;
    }
    if (!resource || !botw::abi::call<u32>(resource->mVtable[3], resource, &type))
        return nullptr;
    return reinterpret_cast<ParamResource*>(reinterpret_cast<u8*>(resource) - 0x220);
}

template <u32 Guard, u32 TypeInfo>
ParamResource* finishParamLoad(ActorParamMgr* manager, ParamLoadState* actor, be<u32>* index,
                               u32 type) {
    auto* handle = actor->handleAt(*index);
    ++*index;
    const bool registered = static_cast<s32>(type) < 25;
    if (registered) {
        ParamResource* cached = actor->mResources[type < 25 ? type : 0];
        if (cached)
            return cached;
    }

    if (botw::abi::call<u32>(0x037e655c, handle))
        return getParamResource<Guard, TypeInfo>(handle);
    if (!botw::abi::call<u32>(0x037e7300, handle))
        return nullptr;

    botw::abi::call<void>(0x037e6bb0, handle, nullptr);
    if (botw::abi::call<u32>(0x037e71a0, handle) && type != 9)
        actor->mLoadFailed = 1;

    auto* result = getParamResource<Guard, TypeInfo>(handle);
    if (!result) {
        auto* dummy = reinterpret_cast<const ParamHandle*>(manager->mDummyHandles);
        result = getParamResource<Guard, TypeInfo>(&dummy[type < 28 ? type : 0]);
    } else if (handle->mUnit) {
        result->mPath.assignCopy(handle->mUnit->mPath);
    }
    if (result && registered)
        actor->registerResource(type, result);
    return result;
}

template <u32 Guard, u32 TypeInfo, u32 DefaultName>
u32 requestParamLoad(ActorParamMgr* manager, ParamLoadState* actor, u32 type,
                     const sead::SafeString* folder, const sead::SafeString* extension,
                     const sead::SafeString* name, res::Handle* pack, void* context, u32 lane) {
    auto* handle = actor->reserveHandle();
    botw::GuestLocal<sead::SafeString> defaultName(sead::SafeString::fromGuestAddr(DefaultName));
    if (name->isEqual(*defaultName) || !*name->cstr()) {
        if (static_cast<s32>(type) < 25) {
            auto* dummy = reinterpret_cast<const ParamHandle*>(manager->mDummyHandles);
            auto* resource = getParamResource<Guard, TypeInfo, true>(&dummy[type < 28 ? type : 0]);
            actor->registerResource(type, resource);
        }
        return 1;
    }

    botw::GuestLocal<sead::FixedSafeString<128>> path(0x1030bd38u);
    botw::GuestLocal<res::LoadRequest> request;
    botw::abi::call<void>(0x037e5bfc, request.ptr());
    botw::abi::call<void>(0x0371eb40, manager, path.ptr(), request.ptr(), context, folder,
                          extension, name, pack, lane, &actor->mName);
    const u32 result = botw::abi::call<u32>(0x037e63a4, handle, path.ptr(), request.ptr(), 0u);
    botw::abi::call<void>(0x037e5be8, request.ptr(), 0u);
    return result;
}

BOTW_EXPORT(0x0373a7d0, &requestParamLoad<0x10486430, 0x10495ddc, 0x1030de88>);
BOTW_EXPORT(0x0373ad88, &requestParamLoad<0x10485f0c, 0x10495de0, 0x1030de90>);
BOTW_EXPORT(0x0373afd0, &requestParamLoad<0x10493c24, 0x10495de4, 0x1030de98>);
BOTW_EXPORT(0x0373b218, &requestParamLoad<0x10486b08, 0x10495de8, 0x1030dea0>);
BOTW_EXPORT(0x0373b460, &requestParamLoad<0x10486ab8, 0x10495858, 0x1030dea8>);
BOTW_EXPORT(0x0373b6a8, &requestParamLoad<0x10493254, 0x10495df0, 0x1030deb0>);
BOTW_EXPORT(0x0373b8f0, &requestParamLoad<0x10490600, 0x10495df8, 0x1030deb8>);
BOTW_EXPORT(0x0373bb38, &requestParamLoad<0x10486434, 0x10495dfc, 0x1030dec0>);
BOTW_EXPORT(0x0373bd80, &requestParamLoad<0x10488600, 0x10495e00, 0x1030dec8>);
BOTW_EXPORT(0x0373bfc8, &requestParamLoad<0x10495e04, 0x10495e08, 0x1030ded0>);
BOTW_EXPORT(0x0373c210, &requestParamLoad<0x104868ac, 0x10495b14, 0x1030ded8>);
BOTW_EXPORT(0x0373c458, &requestParamLoad<0x10493cec, 0x10495b20, 0x1030dee0>);
BOTW_EXPORT(0x0373c6a0, &requestParamLoad<0x1048cdf8, 0x10495e0c, 0x1030dee8>);
BOTW_EXPORT(0x0373c8e8, &requestParamLoad<0x10488e34, 0x10495b18, 0x1030def0>);
BOTW_EXPORT(0x0373cb30, &requestParamLoad<0x1048ce2c, 0x10495b24, 0x1030def8>);
BOTW_EXPORT(0x0373cd78, &requestParamLoad<0x10495e10, 0x10495e14, 0x1030df00>);
BOTW_EXPORT(0x0373cfc0, &requestParamLoad<0x10495e18, 0x10495e1c, 0x1030df08>);
BOTW_EXPORT(0x0373d208, &requestParamLoad<0x10492524, 0x10495e20, 0x1030df10>);
BOTW_EXPORT(0x0373d450, &requestParamLoad<0x10486850, 0x10495e24, 0x1030df18>);
BOTW_EXPORT(0x0373d698, &requestParamLoad<0x1048ca24, 0x10495b1c, 0x1030df20>);
BOTW_EXPORT(0x0373d8e0, &requestParamLoad<0x10495e28, 0x10495e2c, 0x1030df28>);
BOTW_EXPORT(0x03741fe8, &requestParamLoad<0x1048892c, 0x10495dec, 0x1030df30>);
BOTW_EXPORT(0x03742230, &requestParamLoad<0x104927bc, 0x10495a54, 0x1030df38>);
BOTW_EXPORT(0x03742478, &requestParamLoad<0x10493258, 0x10495df4, 0x1030df40>);

BOTW_EXPORT(0x0373aa18, &finishParamLoad<0x10486430, 0x10495ddc>);
BOTW_EXPORT(0x0373db28, &finishParamLoad<0x10485f0c, 0x10495de0>);
BOTW_EXPORT(0x0373de98, &finishParamLoad<0x10493c24, 0x10495de4>);
BOTW_EXPORT(0x0373e208, &finishParamLoad<0x10486b08, 0x10495de8>);
BOTW_EXPORT(0x0373e578, &finishParamLoad<0x10486ab8, 0x10495858>);
BOTW_EXPORT(0x0373e8e8, &finishParamLoad<0x10493254, 0x10495df0>);
BOTW_EXPORT(0x0373ec58, &finishParamLoad<0x10490600, 0x10495df8>);
BOTW_EXPORT(0x0373efc8, &finishParamLoad<0x10486434, 0x10495dfc>);
BOTW_EXPORT(0x0373f338, &finishParamLoad<0x10488600, 0x10495e00>);
BOTW_EXPORT(0x0373f6a8, &finishParamLoad<0x10495e04, 0x10495e08>);
BOTW_EXPORT(0x0373fa18, &finishParamLoad<0x104868ac, 0x10495b14>);
BOTW_EXPORT(0x0373fd88, &finishParamLoad<0x10493cec, 0x10495b20>);
BOTW_EXPORT(0x037400f8, &finishParamLoad<0x1048cdf8, 0x10495e0c>);
BOTW_EXPORT(0x03740468, &finishParamLoad<0x10488e34, 0x10495b18>);
BOTW_EXPORT(0x037407d8, &finishParamLoad<0x1048ce2c, 0x10495b24>);
BOTW_EXPORT(0x03740b48, &finishParamLoad<0x10495e10, 0x10495e14>);
BOTW_EXPORT(0x03740eb8, &finishParamLoad<0x10495e18, 0x10495e1c>);
BOTW_EXPORT(0x03741228, &finishParamLoad<0x10492524, 0x10495e20>);
BOTW_EXPORT(0x03741598, &finishParamLoad<0x10486850, 0x10495e24>);
BOTW_EXPORT(0x03741908, &finishParamLoad<0x1048ca24, 0x10495b1c>);
BOTW_EXPORT(0x03741c78, &finishParamLoad<0x10495e28, 0x10495e2c>);
BOTW_EXPORT(0x037426c0, &finishParamLoad<0x1048892c, 0x10495dec>);
BOTW_EXPORT(0x03742a30, &finishParamLoad<0x104927bc, 0x10495a54>);
BOTW_EXPORT(0x03742da0, &finishParamLoad<0x10493258, 0x10495df4>);

} // namespace
} // namespace ksys::act
