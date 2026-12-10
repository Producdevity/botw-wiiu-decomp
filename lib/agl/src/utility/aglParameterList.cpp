// Adapted from open-ead/agl (see CREDITS.md) and verified against Wii U v208.
#include "utility/aglParameterList.h"

#include "botw/abi.h"

namespace agl::utl {

namespace {

constexpr u32 kSearchChildParameterObj = 0x03ad43fcu;
constexpr u32 kApplyResParameterListImpl = 0x03ad49c0u;
constexpr u32 kApplyResParameterObjImpl = 0x03ad51fcu;

[[maybe_unused]] void setParameterListName(IParameterList* self, const sead::SafeString* name) {
    self->mNameHash = botw::abi::call<u32>(ParameterBase::kCalcHash, name);
}

} // namespace

void IParameterList::addList(IParameterList* child, const sead::SafeString& name) {
    setParameterListName(child, &name);

    IParameterList* tail = mpChildListTail;
    if (tail != nullptr)
        tail->mNext = child;
    else
        mpChildListHead = child;
    mpChildListTail = child;
    child->mParent = this;
}

void IParameterList::addObj(IParameterObj* child, const sead::SafeString& name) {
    child->mNameHash = botw::abi::call<u32>(ParameterBase::kCalcHash, &name);

    IParameterObj* tail = mpChildObjTail;
    if (tail != nullptr)
        tail->mNext = child;
    else
        mpChildObjHead = child;
    mpChildObjTail = child;
}

void IParameterList::clearList() {
    IParameterList* cur = mpChildListHead;
    while (cur != nullptr) {
        IParameterList* next = cur->mNext;
        cur->mNext = nullptr;
        cur = next;
    }
    mpChildListTail = nullptr;
    mpChildListHead = nullptr;
}

void IParameterList::clearObj() {
    IParameterObj* cur = mpChildObjHead;
    while (cur != nullptr) {
        IParameterObj* next = cur->mNext;
        cur->mNext = nullptr;
        cur = next;
    }
    mpChildObjTail = nullptr;
    mpChildObjHead = nullptr;
}

void IParameterList::removeList(IParameterList* child) {
    IParameterList* cur = mpChildListHead;
    IParameterList* prev = nullptr;
    while (cur != nullptr) {
        if (cur == child) {
            if (prev != nullptr)
                prev->mNext = child->mNext;
            else
                mpChildListHead = child->mNext;
            if (static_cast<IParameterList*>(child->mNext) == nullptr)
                mpChildListTail = prev;
            child->mNext = nullptr;
            return;
        }
        prev = cur;
        cur = cur->mNext;
    }
}

void IParameterList::removeObj(IParameterObj* child) {
    IParameterObj* cur = mpChildObjHead;
    IParameterObj* prev = nullptr;
    while (cur != nullptr) {
        if (cur == child) {
            if (prev != nullptr)
                prev->mNext = child->mNext;
            else
                mpChildObjHead = child->mNext;
            if (static_cast<IParameterObj*>(child->mNext) == nullptr)
                mpChildObjTail = prev;
            child->mNext = nullptr;
            return;
        }
        prev = cur;
        cur = cur->mNext;
    }
}

ResParameterObjData* IParameterList::searchResParameterObj_(const ResParameterList* res,
                                                            const IParameterObj& obj) const {
    ResParameterListData* data = res->mPtr;
    if (data == nullptr)
        return nullptr;

    const u32 num = static_cast<u32>(data->getNumObjects());
    if (num == 0u)
        return nullptr;

    auto* cur = reinterpret_cast<ResParameterObjData*>(reinterpret_cast<u8*>(data) +
                                                       data->getObjectsOffset());
    for (u32 i = 0; i < num; ++i, ++cur) {
        botw::GuestLocal<ResParameterObj> tmp(cur);
#if BOTW_GUEST_LAYOUT
        const u32 is_apply_fn = *botw::guest_to_host<be<u32>>(obj.mVtable.raw() + 0x44u);
        if (botw::abi::call<bool>(is_apply_fn, &obj, tmp.ptr()))
            return cur;
#else
        if (obj.isApply_(tmp.ptr()))
            return cur;
#endif
    }
    return nullptr;
}

IParameterList* IParameterList::searchChildParameterList_(const ResParameterList* res) const {
    ResParameterListData* data = res->mPtr;
    if (data == nullptr)
        return nullptr;

    for (IParameterList* child = mpChildListHead; child != nullptr; child = child->mNext) {
        botw::GuestLocal<ResParameterList> tmp(data);
#if BOTW_GUEST_LAYOUT
        const u32 is_apply_fn = *botw::guest_to_host<be<u32>>(child->mVtable.raw() + 0x34u);
        if (botw::abi::call<bool>(is_apply_fn, child, tmp.ptr()))
            return child;
#else
        if (static_cast<u32>(child->mNameHash) == data->getParameterListNameHash())
            return child;
#endif
    }
    return nullptr;
}

ResParameterListData* IParameterList::searchResParameterList_(const ResParameterList* res,
                                                              const IParameterList& list) const {
    ResParameterListData* data = res->mPtr;
    if (data == nullptr)
        return nullptr;

    const u32 num = data->getNumLists();
    if (num == 0u)
        return nullptr;

    auto* cur = reinterpret_cast<ResParameterListData*>(reinterpret_cast<u8*>(data) +
                                                        data->getListsOffset());
    for (u32 i = 0; i < num; ++i, ++cur) {
        botw::GuestLocal<ResParameterList> tmp(cur);
#if BOTW_GUEST_LAYOUT
        const u32 is_apply_fn = *botw::guest_to_host<be<u32>>(list.mVtable.raw() + 0x34u);
        if (botw::abi::call<bool>(is_apply_fn, &list, tmp.ptr()))
            return cur;
#else
        if (static_cast<u32>(list.mNameHash) == cur->getParameterListNameHash())
            return cur;
#endif
    }
    return nullptr;
}

void IParameterList::applyResParameterObjB_(bool interpolate, const ResParameterList* res, f32 t) {
    ResParameterListData* data = res->mPtr;
    if (data == nullptr)
        return;

    const u32 num = static_cast<u32>(data->getNumObjects());
    if (num == 0u)
        return;

    auto* cur = reinterpret_cast<ResParameterObjData*>(reinterpret_cast<u8*>(data) +
                                                       data->getObjectsOffset());
    IParameterObj* hint = nullptr;
    for (u32 i = 0; i < num; ++i, ++cur) {
        botw::GuestLocal<ResParameterObj> tmp(cur);
        IParameterObj* child =
            botw::abi::call<IParameterObj*>(kSearchChildParameterObj, this, tmp.ptr(), hint);
        if (child != nullptr) {
            botw::GuestLocal<ResParameterObj> empty_obj(nullptr);
            botw::GuestLocal<ResParameterObj> obj_arg(cur);
            botw::abi::call<void>(kApplyResParameterObjImpl, child, interpolate, empty_obj.ptr(),
                                  obj_arg.ptr(), this, t);
            hint = child;
        }
    }
}

void IParameterList::applyResParameterListB_(bool interpolate, const ResParameterList* res, f32 t) {
    ResParameterListData* data = res->mPtr;
    if (data == nullptr)
        return;

    const u32 num = data->getNumLists();
    if (num == 0u)
        return;

    auto* cur = reinterpret_cast<ResParameterListData*>(reinterpret_cast<u8*>(data) +
                                                        data->getListsOffset());
    for (u32 i = 0; i < num; ++i, ++cur) {
        botw::GuestLocal<ResParameterList> tmp(cur);
        IParameterList* child = searchChildParameterList_(tmp.ptr());
        if (child != nullptr) {
            botw::GuestLocal<ResParameterList> empty_list(nullptr);
            botw::GuestLocal<ResParameterList> list_arg(cur);
            botw::abi::call<void>(kApplyResParameterListImpl, child, interpolate, empty_list.ptr(),
                                  list_arg.ptr(), t);
        }
    }
}

void IParameterList::applyResParameterList(const ResParameterList* list) {
    botw::GuestLocal<ResParameterList> primary_list(list->mPtr);
    botw::GuestLocal<ResParameterList> empty_list(nullptr);
    botw::abi::call<void>(kApplyResParameterListImpl, this, false, primary_list.ptr(),
                          empty_list.ptr(), 0.0f);
}

BOTW_EXPORT(0x03ad4148, &setParameterListName);
BOTW_EXPORT(0x03ad41f4, &IParameterList::addList);
BOTW_EXPORT(0x03ad425c, &IParameterList::addObj);
BOTW_EXPORT(0x03ad42bc, &IParameterList::clearList);
BOTW_EXPORT(0x03ad42f0, &IParameterList::clearObj);
BOTW_EXPORT(0x03ad4390, &IParameterList::removeObj);
BOTW_EXPORT(0x03ad44ac, &IParameterList::searchResParameterObj_);
BOTW_EXPORT(0x03ad465c, &IParameterList::searchResParameterList_);
BOTW_EXPORT(0x03ad4c78, &IParameterList::applyResParameterList);

} // namespace agl::utl
