// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorOnChangeXLinkCreateForLocator.h"

#include <algorithm>

#include "Game/Actor/Behavior/behaviorCommon.h"
#include "KingSystem/Utils/Byaml/Byaml.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct XLinkPoolView {
    BOTW_PAD(0x00, 0x0c);
    gptr<const be<u32>> mVtable;
};
BOTW_CHECK_OFFSET(XLinkPoolView, mVtable, 0x0c);

struct LinkedObjectView {
    BOTW_PAD(0x00, 0x04);
    be<u16> mIndex;
    BOTW_PAD(0x06, 0x02);
    u8 mUnitIndex;
    BOTW_PAD(0x09, 0x13);
    al::ByamlIter mParams;
    BOTW_PAD(0x24, 0x14);
    sead::Vector3f mTranslate;
};
BOTW_CHECK_OFFSET(LinkedObjectView, mIndex, 0x04);
BOTW_CHECK_OFFSET(LinkedObjectView, mUnitIndex, 0x08);
BOTW_CHECK_OFFSET(LinkedObjectView, mParams, 0x1c);
BOTW_CHECK_OFFSET(LinkedObjectView, mTranslate, 0x38);

struct MapUnitView {
    BOTW_PAD(0x00, 0x298);
    be<u32> mFieldBodyGroupNum;
};
BOTW_CHECK_OFFSET(MapUnitView, mFieldBodyGroupNum, 0x298);

struct MapMgrView {
    BOTW_PAD(0x00, 0x124);
    gptr<void> mUnits;
};
BOTW_CHECK_OFFSET(MapMgrView, mUnits, 0x124);

bool isTarget(void* object, const sead::SafeString& target_name) {
    if (object == nullptr)
        return false;
    botw::GuestLocal<sead::SafeString> name(
        sead::SafeString(botw::abi::call<const char*>(0x031378ecu, object)));
    return name->findIndex(target_name) != -1;
}

/// Field body group that the parameters of the object choose, or null.
void* findFieldBodyGroup(LinkedObjectView* object) {
    if (!object->mParams.isValid())
        return nullptr;

    botw::GuestLocal<be<s32>> group(-1);
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x1017ec4cu));
    botw::abi::call<u32>(0x03420b1cu, &object->mParams, group.ptr(), key.ptr());
    *group = *group + 1;
    if (*group < 0)
        return nullptr;

    const auto* map_mgr = detail::readGlobalPtr<const MapMgrView>(0x1047c318u);
    auto* unit = botw::abi::call<MapUnitView*>(0x031329bcu, detail::ptrOf(map_mgr->mUnits),
                                               static_cast<u32>(object->mUnitIndex));
    if (unit == nullptr || (unit->mFieldBodyGroupNum != 1u && *group <= 0))
        return nullptr;
    return botw::abi::call<void*>(0x0312e568u, unit, static_cast<s32>(*group));
}
#endif
} // namespace

bool OnChangeXLinkCreateForLocator::init_([[maybe_unused]] sead::Heap* heap) {
    if (!botw::abi::call<bool>(0x029caa50u, this, heap))
        return false;
#if BOTW_GUEST_LAYOUT
    const auto* map_object = detail::ptrOf(actorView(mActor)->mMapObject);
    if (map_object == nullptr)
        return true;
    const auto* links = detail::ptrOf(map_object->mLinks);
    if (links == nullptr)
        return true;
    const auto get_object = [links](s32 index) {
        return static_cast<LinkedObjectView*>(
            detail::ptrOf(links->mObjects[static_cast<u32>(index)]));
    };

    const s32 link_num = links->mObjects.size();
    s32 target_num = 0;
    for (s32 i = 0; i < link_num; ++i) {
        if (isTarget(get_object(i), mTargetLocaterName))
            ++target_num;
    }
    mHasTarget = target_num > 0;
    allocLocators_(std::max(target_num, 1), heap);
    if (!mHasTarget)
        return true;

    u32 locator_index = 0;
    for (s32 i = 0; i < link_num; ++i) {
        auto* object = get_object(i);
        if (!isTarget(object, mTargetLocaterName))
            continue;

        mLocators[locator_index].mObjectIndex = object->mIndex;
        auto& locator = mLocators[locator_index];
        botw::GuestLocal<sead::Vector3f> rotate;
        botw::abi::call<void>(0x031380f0u, rotate.ptr(), object);
        botw::GuestLocal<sead::Vector3f> translate(object->mTranslate);
        botw::abi::call<void>(0x02000afcu, &locator.mMtx, rotate.ptr(), translate.ptr());
        if (auto* group = findFieldBodyGroup(object))
            mLocators[locator_index].mFieldBodyGroup = group;
        ++locator_index;
    }
#endif
    return true;
}

void OnChangeXLinkCreateForLocator::allocLocators_(s32 num, sead::Heap* heap) {
#if BOTW_GUEST_LAYOUT
    static constexpr s32 kHeapVtableOffset = 0x0c;
    static constexpr s32 kTryAlloc = 0x34;

    botw::GuestLocal<Locator> initial;
    initial->mFieldBodyGroup = nullptr;
    std::copy_n(detail::globalPtr<const be<f32>>(0x10549864u), 12, &initial->mMtx[0][0]);
    initial->mObjectIndex = -1;

    void* const target_heap =
        heap != nullptr ? static_cast<void*>(heap)
                        : botw::abi::call<void*>(0x030aa1acu, detail::readGlobalPtr(0x1046c8b0u));
    auto* buffer =
        detail::vcallAt<Locator*>(target_heap, kHeapVtableOffset, kTryAlloc,
                                  static_cast<u32>(num * static_cast<s32>(sizeof(Locator))), 4u);
    if (buffer != nullptr) {
        std::fill_n(buffer, num, *initial);
        mLocators.mSize = num;
        mLocators.mBuffer = buffer;
    }

    for (s32 i = 0; i < mLocators.size(); ++i) {
        auto& locator = detail::ptrOf(mLocators.mBuffer)[i];
        locator.mFieldBodyGroup = nullptr;
        botw::abi::call<void>(0x03c6fe5cu, &initial->mMtx, &locator.mMtx);
        locator.mObjectIndex = static_cast<s32>(initial->mObjectIndex);
    }
#else
    (void)num;
    (void)heap;
#endif
}

void OnChangeXLinkCreateForLocator::destroy(OnChangeXLinkCreateForLocator* self, u32 flags) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        return;
    auto* obj = static_cast<void*>(self->mLocators.mBuffer);
    self->mVtable = gptr<const void>::from_raw(0x1017ec88u);
    if (obj) {
        auto* mgr = static_cast<void*>(*botw::guest_to_host<const gptr<void>>(0x1046c8b0u));
        auto* pool = botw::abi::call<XLinkPoolView*>(0x030a9eb8u, mgr);
        const u32 free_fn = static_cast<u32>(pool->mVtable[0x3c / 4]);
        botw::abi::call<void>(free_fn, pool, static_cast<void*>(self->mLocators.mBuffer));
        self->mLocators.mSize = 0;
        self->mLocators.mBuffer = nullptr;
    }
    botw::abi::call<void>(0x029caa3cu, self, 0u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(kOperatorDelete, self);
#else
    (void)self;
    (void)flags;
#endif
}

void OnChangeXLinkCreateForLocator::loadParams() {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x029caa70u, this);
    getStaticParam(&mEmitSourceType, "EmitSourceType");
    getStaticParam(&mTargetLocaterName, "TargetLocaterName");
#endif
}

BOTW_EXPORT(0x029cb1e0, &OnChangeXLinkCreateForLocator::destroy);
BOTW_EXPORT(0x029cb280, &OnChangeXLinkCreateForLocator::init_);
BOTW_EXPORT(0x029cbc88, &OnChangeXLinkCreateForLocator::loadParams);

} // namespace uking::behavior
