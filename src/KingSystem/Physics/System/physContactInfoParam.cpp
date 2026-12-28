// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/Physics/System/physContactInfoParam.h"

#include "KingSystem/Physics/System/physParamParse.h"
#include "prim/seadSafeString.h"

namespace ksys::phys {

ContactInfoParam* ContactInfoParam::construct(ContactInfoParam* self) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<ContactInfoParam*>(kCtor, self);
#else
    return self;
#endif
}

bool ContactInfoParam::parse(const agl::utl::ResParameterList* res_list, sead::Heap* heap) {
#if BOTW_GUEST_LAYOUT
    agl::utl::ResParameterListData* list_data = res_list->mPtr;
    if (!list_data || list_data->getNumObjects() < 1)
        return false;

    detail::applyResObj(&obj, detail::getObjects(list_data));

    const s32 cp_num = static_cast<s32>(contact_point_info_num);
    const s32 col_num = static_cast<s32>(collision_info_num);

    if (cp_num > 0) {
        auto* buf =
            detail::tryAllocArray<ContactPointInfoParam>(detail::heapOrCurrent(heap), cp_num);
        if (buf) {
            for (s32 i = 0; i < cp_num; ++i)
                botw::abi::call<void>(kContactPointInfoCtor, &buf[i]);
            contact_point_info.mBuffer = buf;
            contact_point_info.mSize = cp_num;
        }
        for (s32 i = 0; i < cp_num; ++i) {
            botw::GuestLocal<sead::FixedSafeString<32>> name;
            const auto* fmt_str = botw::abi::call<const sead::SafeString*>(
                kFormatFixedStrFn, name.ptr(), botw::guest_to_host<const char>(0x1032ef9cu), i);
            botw::abi::call<void>(agl::utl::kIParameterListAddObj, this,
                                  &contact_point_info[static_cast<u32>(i)], fmt_str);
        }
    }

    if (col_num > 0) {
        auto* buf = detail::tryAllocArray<CollisionInfoParam>(detail::heapOrCurrent(heap), col_num);
        if (buf) {
            for (s32 i = 0; i < col_num; ++i)
                botw::abi::call<void>(kCollisionInfoCtor, &buf[i]);
            collision_info.mBuffer = buf;
            collision_info.mSize = col_num;
        }
        for (s32 i = 0; i < col_num; ++i) {
            botw::GuestLocal<sead::FixedSafeString<32>> name;
            const auto* fmt_str = botw::abi::call<const sead::SafeString*>(
                kFormatFixedStrFn, name.ptr(), botw::guest_to_host<const char>(0x1032efb0u), i);
            botw::abi::call<void>(agl::utl::kIParameterListAddObj, this,
                                  &collision_info[static_cast<u32>(i)], fmt_str);
        }
    }

    applyResParameterList(res_list);
    return true;
#else
    (void)res_list;
    (void)heap;
    return false;
#endif
}

BOTW_EXPORT(0x0389a2d4, &ContactInfoParam::parse);

} // namespace ksys::phys
