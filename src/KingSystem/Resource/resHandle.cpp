#include "botw/abi.h"
#include "botw/globals.h"
#include "prim/seadSafeString.h"

namespace ksys::res {
namespace {

struct ResourceHeapView {
    BOTW_PAD(0x00, 0x10);
    gptr<const char> mName;
};
BOTW_CHECK_OFFSET(ResourceHeapView, mName, 0x10);

struct ResourceArenaView {
    BOTW_PAD(0x00, 0x0c);
    gptr<ResourceHeapView> mHeap;
};
BOTW_CHECK_OFFSET(ResourceArenaView, mHeap, 0x0c);

struct HandleUnitView {
    BOTW_PAD(0x00, 0x08);
    be<u32> mStatusFlags;
    BOTW_PAD(0x0c, 0x08);
    gptr<ResourceArenaView> mArena;
    BOTW_PAD(0x18, 0x08);
    gptr<void> mResource;
    BOTW_PAD(0x24, 0x260);
    sead::SafeString mPath;
};
BOTW_CHECK_OFFSET(HandleUnitView, mStatusFlags, 0x08);
BOTW_CHECK_OFFSET(HandleUnitView, mArena, 0x14);
BOTW_CHECK_OFFSET(HandleUnitView, mResource, 0x20);
BOTW_CHECK_OFFSET(HandleUnitView, mPath, 0x284);

struct HandleLoadRequest {
    u8 data[0x50];
};

void* resourceManager() { return botw::global_at<gptr<void>, 0x1047c3c8>(); }

struct HandleView {
    void requestUnload();
    void checkLoadStatus();
    bool parseResource(void* context);
    bool processUnit(void* context);
    sead::SafeString* getDebugName(sead::SafeString* name) const;
    void failLoad(u32 status);
    void clearUnitFlag();
    void* load(const sead::SafeString& path, const HandleLoadRequest* request, be<u32>* status);
    bool requestLoad(const sead::SafeString& path, const HandleLoadRequest* request,
                     be<u32>* status);
    void finishLoad();
    bool beginLoad(const sead::SafeString& path, bool async, be<u32>* status);
    u32 submitLoad(const sead::SafeString& path, const HandleLoadRequest* request, u32 target);
    HandleView* setStatus(u32 status);
    void handleParseFailure();
    bool isLoading() const;
    bool isSuccess() const;
    void* getResource() const;
    bool waitForReady();
    bool waitForReadyWithTimeout(const void* timeout);
    bool isReady() const;
    bool isReadyOrNeedsParse() const;

    bool hasLoadRequest() const { return botw::abi::call<u32>(0x037e5f50, this) != 0; }
    bool isTaskRunning() const { return botw::abi::call<u32>(0x036296f8, &mTask) != 0; }

    u8 mFlags;
    BOTW_PAD(0x01, 3);
    be<u32> mStatus;
    gptr<HandleUnitView> mUnit;
    struct Task {
        BOTW_PAD(0x00, 4);
        be<u32> mStatus;
        BOTW_PAD(0x08, 0x10);
    } mTask;
    BOTW_PAD(0x24, 0x0c);
};
BOTW_CHECK_SIZE(HandleView, 0x30);
BOTW_CHECK_OFFSET(HandleView, mStatus, 0x04);
BOTW_CHECK_OFFSET(HandleView, mUnit, 0x08);
BOTW_CHECK_OFFSET(HandleView, mTask, 0x0c);

HandleView* HandleView::setStatus(u32 status) {
    botw::GuestLocal<be<u32>> value(status);
    return botw::abi::call<HandleView*>(0x037e5f5c, this, value.ptr());
}

void HandleView::requestUnload() {
    if (!hasLoadRequest())
        return;

    mFlags = (mFlags & 0xfc) | 4;
    if (botw::abi::call<u32>(0x036295e4, &mTask) != 0) {
        botw::abi::call<void>(0x0362951c, &mTask);
        if (!mUnit) {
            botw::abi::call<void>(0x037fbff0);
            setStatus(14);
            return;
        }
    }

    if (mUnit) {
        if (auto* manager = resourceManager())
            botw::abi::call<void>(0x037eebbc, manager, this);
    }
}

bool HandleView::beginLoad(const sead::SafeString& path, bool async, be<u32>* status) {
    if (!hasLoadRequest()) {
        mFlags = (mFlags & 0xf0) | 2;
        setStatus(0);
        return true;
    }

    botw::abi::call<void>(0x037fbff0);
    const char* previous = nullptr;
    if (mUnit) {
        mUnit->mPath.callAssureTermination();
        previous = mUnit->mPath.cstr();
    } else {
        previous = sead::SafeString::fromGuestAddr(async ? 0x1031f1ac : 0x1031f160).cstr();
    }
    path.callAssureTermination();
    botw::GuestLocal<sead::FixedSafeString<512>> message;
    botw::abi::call<void>(0x037e7774, message.ptr(), async ? 0x1031f1b0u : 0x1031f164u, previous,
                          path.cstr());
    if (status)
        *status = 8;
    return false;
}

u32 HandleView::submitLoad(const sead::SafeString& path, const HandleLoadRequest* request,
                           u32 target) {
    if (request)
        return botw::abi::call<u32>(target, resourceManager(), this, &path, request);

    botw::GuestLocal<HandleLoadRequest> defaults;
    botw::abi::call<void>(0x037e5bfc, defaults.ptr());
    const u32 result = botw::abi::call<u32>(target, resourceManager(), this, &path, defaults.ptr());
    botw::abi::call<void>(0x037e5be8, defaults.ptr(), 0);
    return result;
}

void* HandleView::load(const sead::SafeString& path, const HandleLoadRequest* request,
                       be<u32>* status) {
    if (beginLoad(path, false, status)) {
        submitLoad(path, request, 0x037ee13c);
        if (status)
            *status = botw::abi::call<u32>(0x037e6208, this);
    }
    return getResource();
}

bool HandleView::requestLoad(const sead::SafeString& path, const HandleLoadRequest* request,
                             be<u32>* status) {
    if (!beginLoad(path, true, status))
        return false;
    const u32 result = submitLoad(path, request, 0x037edb2c);
    if (status)
        *status = result;
    return result == 7;
}

void HandleView::clearUnitFlag() {
    if (!hasLoadRequest())
        return;
    HandleUnitView* unit = mUnit;
    if (isSuccess() && unit)
        unit->mStatusFlags &= ~0x20000u;
}

bool startsWith(const char* name, const char* prefix) {
    for (; *prefix; ++name, ++prefix) {
        if (*name != *prefix)
            return false;
    }
    return true;
}

void HandleView::checkLoadStatus() {
#if BOTW_GUEST_LAYOUT
    botw::GuestLocal<sead::SafeString> fallback(sead::SafeString::fromGuestAddr(0x1031f1f8));
#else
    botw::GuestLocal<sead::SafeString> fallback("");
#endif
    botw::GuestLocal<sead::FixedSafeString<128>> path(*fallback, 0x1031f020u);
#if BOTW_GUEST_LAYOUT
    path->mVtable = gptr<const void>::from_raw(0x1031f050);
#endif
    if (mUnit)
        path->assignCopy(mUnit->mPath);

    const u32 status = botw::abi::call<u32>(0x037e6208, this);
    const bool check =
        (status >= 4 && status <= 6) || status == 8 ||
        (status == 3 && mUnit &&
         botw::abi::call<u32>(0x037de398, static_cast<ResourceArenaView*>(mUnit->mArena)) != 0);
    if (!check || botw::abi::call<u32>(0x037fbcf8) != 0)
        botw::abi::call<void>(0x037fbff0);

    if (botw::abi::call<u32>(0x037e6208, this) != 3 || !mUnit || !mUnit->mArena)
        return;

    ResourceArenaView* arena = mUnit->mArena;
    if (botw::abi::call<u32>(0x037de398, arena) == 0 || botw::abi::call<u32>(0x037fbcf8) != 0)
        botw::abi::call<void>(0x037fbff0);
    if (botw::abi::call<u32>(0x037de3bc, static_cast<ResourceArenaView*>(mUnit->mArena)) == 0)
        return;

    const char* name = mUnit->mArena->mHeap->mName;
    const bool matched = startsWith(name, botw::global_ptr_at<const char, 0x1031f1fc>()) ||
                         startsWith(name, botw::global_ptr_at<const char, 0x1031f204>());
    botw::abi::call<void>(0x037f2874, resourceManager(), !matched);
}

void HandleView::failLoad(u32 status) {
    setStatus(status)->checkLoadStatus();
    requestUnload();
}

void HandleView::handleParseFailure() { failLoad(9); }

bool HandleView::parseResource(void* context) {
    if (botw::abi::call<u32>(0x037e655c, this) != 0)
        return true;
    if (mFlags & 4)
        return false;

    if (mTask.mStatus == 3 ||
        (mUnit && botw::abi::call<u32>(0x037f5718, static_cast<HandleUnitView*>(mUnit)) != 0)) {
        botw::abi::call<void>(0x037fbff0);
        failLoad(14);
    } else {
        const u32 status = botw::abi::call<u32>(0x037e6208, this);
        if (!status)
            return false;
        if (status <= 3 || (status >= 8 && status <= 14)) {
            checkLoadStatus();
            requestUnload();
        } else if (!processUnit(context)) {
            return false;
        }
    }
    mFlags |= 8;
    return true;
}

bool HandleView::processUnit(void* context) {
    if (!mUnit) {
        botw::abi::call<void>(0x037fbff0);
        return false;
    }
    switch (botw::abi::call<u32>(0x037f56e8, static_cast<HandleUnitView*>(mUnit))) {
    case 0:
    case 7:
        return false;
    case 8:
        botw::abi::call<void>(0x037e697c, this, context);
        break;
    case 9:
        botw::abi::call<void>(0x037e6980, this);
        break;
    case 10:
        botw::abi::call<void>(0x037e6ad4, this, context);
        break;
    case 11:
        botw::abi::call<void>(0x037e6ad8, this, context);
        break;
    case 12:
        handleParseFailure();
        break;
    case 13:
        botw::abi::call<void>(0x037e6b20, this, context);
        break;
    case 14:
        finishLoad();
        break;
    case 15:
        handleParseFailure();
        break;
    }
    return true;
}

sead::SafeString* HandleView::getDebugName(sead::SafeString* name) const {
    if (!name) {
        name = botw::abi::call<sead::SafeString*>(0x0308e578,
                                                  static_cast<u32>(sizeof(sead::SafeString)));
        if (!name)
            return nullptr;
    }
    *name = sead::SafeString(botw::global_at<gptr<const char>, 0x10549fec>());
    return name;
}

void HandleView::finishLoad() {
    if (botw::abi::call<u32>(0x037e6208, this) == 7)
        setStatus(4);
    checkLoadStatus();
}

bool HandleView::isLoading() const {
    if (isTaskRunning())
        return true;
    return hasLoadRequest() && mUnit &&
           botw::abi::call<u32>(0x037f573c, static_cast<HandleUnitView*>(mUnit)) != 0;
}

bool HandleView::isSuccess() const {
    return hasLoadRequest() && !isLoading() && mUnit &&
           botw::abi::call<u32>(0x037f58b8, static_cast<HandleUnitView*>(mUnit)) != 0;
}

void* HandleView::getResource() const {
    if (!isSuccess())
        return nullptr;
    return mUnit->mResource;
}

bool HandleView::waitForReady() {
    if (isTaskRunning())
        botw::abi::call<void>(0x036295f4, &mTask);
    if (mUnit)
        botw::abi::call<void>(0x037f5cd0, static_cast<HandleUnitView*>(mUnit));
    return true;
}

bool HandleView::waitForReadyWithTimeout(const void* timeout) {
    if (isTaskRunning() && botw::abi::call<u32>(0x0362964c, &mTask, timeout) == 0)
        return false;
    return !mUnit ||
           botw::abi::call<u32>(0x037f61cc, static_cast<HandleUnitView*>(mUnit), timeout) != 0;
}

bool HandleView::isReady() const {
    return isSuccess() || botw::abi::call<u32>(0x037e71a0, this) != 0;
}

bool HandleView::isReadyOrNeedsParse() const {
    if (botw::abi::call<u32>(0x037e655c, this) != 0 || !hasLoadRequest() || isLoading())
        return false;
    return isReady() ||
           (mUnit && botw::abi::call<u32>(0x037f57c0, static_cast<HandleUnitView*>(mUnit)) != 0);
}

BOTW_EXPORT(0x037e5f68, &HandleView::requestUnload);
BOTW_EXPORT(0x037e608c, &HandleView::isLoading);
BOTW_EXPORT(0x037e6128, &HandleView::isSuccess);
BOTW_EXPORT(0x037e61a8, &HandleView::getResource);
BOTW_EXPORT(0x037e6210, &HandleView::load);
BOTW_EXPORT(0x037e63a4, &HandleView::requestLoad);
BOTW_EXPORT(0x037e6568, &HandleView::checkLoadStatus);
BOTW_EXPORT(0x037e6adc, &HandleView::handleParseFailure);
BOTW_EXPORT(0x037e6b24, &HandleView::finishLoad);
BOTW_EXPORT(0x037e6b6c, &HandleView::handleParseFailure);
BOTW_EXPORT(0x037e6bb0, &HandleView::parseResource);
BOTW_EXPORT(0x037e6ed4, &HandleView::waitForReady);
BOTW_EXPORT(0x037e6f28, &HandleView::waitForReadyWithTimeout);
BOTW_EXPORT(0x037e7144, &HandleView::clearUnitFlag);
BOTW_EXPORT(0x037e72a8, &HandleView::isReady);
BOTW_EXPORT(0x037e7300, &HandleView::isReadyOrNeedsParse);
BOTW_EXPORT(0x037e73b8, &HandleView::getDebugName);

} // namespace
} // namespace ksys::res
