// Adapted from open-ead/agl (see CREDITS.md) and verified against Wii U v208.
#include "utility/aglParameter.h"

#include "botw/abi.h"

namespace agl::utl {

namespace {
#if BOTW_GUEST_LAYOUT
constexpr u32 kSearchParameter = 0x03ad5088u;
#endif
constexpr u32 kApplyResParameterObjImpl = 0x03ad51fcu;
} // namespace

void IParameterObj::pushBackListNode(ParameterBase* node) {
    ParameterBase* tail = mParamListTail;
    if (tail != nullptr)
        tail->mNext = node;
    else
        mParamListHead = node;
    mParamListTail = node;
    mParamListSize = static_cast<s32>(mParamListSize) + 1;
}

void IParameterObj::copy_(ParameterBase* first, ParameterBase* last, const ParameterBase* src_first,
                          const ParameterBase* src_last) {
    ParameterBase* target = first;
    const ParameterBase* source = src_first;
    while (target != last && source != src_last) {
#if BOTW_GUEST_LAYOUT
        const u32 copy_fn = *botw::guest_to_host<be<u32>>(target->mVtable.raw() + 0x14u);
        botw::abi::call<bool>(copy_fn, target, source);
#endif
        source = source->mNext;
        target = target->mNext;
    }
}

void IParameterObj::copyLerp_(ParameterBase* first, ParameterBase* last,
                              const ParameterBase* src1_first, const ParameterBase* src1_last,
                              const ParameterBase* src2_first, const ParameterBase* src2_last,
                              f32 t) {
    ParameterBase* target = first;
    const ParameterBase* src1 = src1_first;
    const ParameterBase* src2 = src2_first;
    while (target != last && src1 != src1_last && src2 != src2_last) {
#if BOTW_GUEST_LAYOUT
        const u32 copy_lerp_fn = *botw::guest_to_host<be<u32>>(target->mVtable.raw() + 0x24u);
        botw::abi::call<bool>(copy_lerp_fn, target, src1, src2, t);
#else
        (void)t;
#endif
        src1 = src1->mNext;
        target = target->mNext;
        src2 = src2->mNext;
    }
}

ParameterBase* IParameterObj::searchParameter_(u32 hash) const {
    for (ParameterBase* param = mParamListHead; param != nullptr; param = param->mNext) {
        if (static_cast<u32>(param->mNameHash) == hash)
            return param;
    }
    return nullptr;
}

void IParameterObj::copy(const IParameterObj& obj) {
#if BOTW_GUEST_LAYOUT
    const u32 pre_copy_fn = *botw::guest_to_host<be<u32>>(mVtable.raw() + 0x34u);
    if (!botw::abi::call<bool>(pre_copy_fn, this))
        return;
#endif
    ParameterBase* head = mParamListHead;
#if BOTW_GUEST_LAYOUT
    ParameterBase* src =
        botw::abi::call<ParameterBase*>(kSearchParameter, &obj, static_cast<u32>(head->mNameHash));
#else
    ParameterBase* src = obj.searchParameter_(static_cast<u32>(head->mNameHash));
#endif
    copy_(head, nullptr, src, nullptr);
#if BOTW_GUEST_LAYOUT
    const u32 post_copy_fn = *botw::guest_to_host<be<u32>>(mVtable.raw() + 0x3cu);
    botw::abi::call<void>(post_copy_fn, this);
#endif
}

void IParameterObj::copyLerp(const IParameterObj& obj1, const IParameterObj& obj2, f32 t) {
#if BOTW_GUEST_LAYOUT
    const u32 pre_copy_fn = *botw::guest_to_host<be<u32>>(mVtable.raw() + 0x34u);
    if (!botw::abi::call<bool>(pre_copy_fn, this))
        return;
#endif
    ParameterBase* head = mParamListHead;
    const u32 hash = static_cast<u32>(head->mNameHash);
#if BOTW_GUEST_LAYOUT
    ParameterBase* it1 = botw::abi::call<ParameterBase*>(kSearchParameter, &obj1, hash);
    ParameterBase* it2 = botw::abi::call<ParameterBase*>(kSearchParameter, &obj2, hash);
#else
    ParameterBase* it1 = obj1.searchParameter_(hash);
    ParameterBase* it2 = obj2.searchParameter_(hash);
#endif
    copyLerp_(head, nullptr, it1, nullptr, it2, nullptr, t);
#if BOTW_GUEST_LAYOUT
    const u32 post_copy_fn = *botw::guest_to_host<be<u32>>(mVtable.raw() + 0x3cu);
    botw::abi::call<void>(post_copy_fn, this);
#endif
}

void IParameterObj::applyResParameterObj(const ResParameterObj* obj1, const ResParameterObj* obj2,
                                         f32 t, IParameterList* list) {
    ResParameterObjData* p1 = obj1->mPtr;
    ResParameterObjData* p2 = obj2->mPtr;
    if (t <= 0.0f && p1 != nullptr) {
        botw::GuestLocal<ResParameterObj> primary_obj(p1);
        botw::GuestLocal<ResParameterObj> empty_obj(nullptr);
        botw::abi::call<void>(kApplyResParameterObjImpl, this, false, primary_obj.ptr(),
                              empty_obj.ptr(), list, 0.0f);
        return;
    }
    if (t >= 1.0f && p2 != nullptr) {
        botw::GuestLocal<ResParameterObj> primary_obj(p2);
        botw::GuestLocal<ResParameterObj> empty_obj(nullptr);
        botw::abi::call<void>(kApplyResParameterObjImpl, this, false, primary_obj.ptr(),
                              empty_obj.ptr(), list, 0.0f);
        return;
    }
    botw::GuestLocal<ResParameterObj> first_obj(p1);
    botw::GuestLocal<ResParameterObj> second_obj(p2);
    botw::abi::call<void>(kApplyResParameterObjImpl, this, true, first_obj.ptr(), second_obj.ptr(),
                          list, t);
}

bool IParameterObj::isApply_(const ResParameterObj* res) const {
    return res->getParameterObjNameHash() == static_cast<u32>(mNameHash);
}

BOTW_EXPORT(0x0349e2c8, &IParameterObj::isApply_);
BOTW_EXPORT(0x03814c94, &IParameterObj::isApply_);
BOTW_EXPORT(0x03ad4f2c, &IParameterObj::pushBackListNode);
BOTW_EXPORT(0x03ad4f68, &IParameterObj::copy_);
BOTW_EXPORT(0x03ad4fe8, &IParameterObj::copyLerp_);
BOTW_EXPORT(0x03ad5650, &IParameterObj::applyResParameterObj);

} // namespace agl::utl
