// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/Physics/RigidBody/physRigidBodySetParam.h"

#include "KingSystem/Physics/System/physParamParse.h"

namespace ksys::phys {

RigidBodySetParam* RigidBodySetParam::construct(RigidBodySetParam* self) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<RigidBodySetParam*>(kCtor, self);
#else
    return self;
#endif
}

s32 RigidBodySetParam::getNumRigidBodies() const { return num_val; }

bool RigidBodySetParam::parse(const agl::utl::ResParameterList* res_list, sead::Heap* heap) {
#if BOTW_GUEST_LAYOUT
    agl::utl::ResParameterListData* list_data = res_list->mPtr;
    if (!list_data)
        return false;

    detail::applyResObj(&obj, detail::getObjects(list_data));

    botw::GuestLocal<sead::SafeString> from_shape_type(
        sead::SafeString::fromGuestAddr(0x10333600u));
    type_val = type.mValue.isEqual(*from_shape_type) ? 1 : 2;

    const s32 count = getNumRigidBodies();
    if (count == 0 || list_data->getNumLists() != static_cast<u32>(count))
        return false;

    if (count > 0) {
        auto* buf = detail::tryAllocArray<RigidBodyParam>(detail::heapOrCurrent(heap), count);
        if (buf) {
            for (s32 i = 0; i < count; ++i)
                botw::abi::call<void>(kRigidBodyParamCtor, &buf[i]);
            rigid_bodies.mBuffer = buf;
            rigid_bodies.mSize = count;
        }
    }

    auto* lists = detail::getLists(list_data);
    for (s32 i = 0; i < count; ++i) {
        botw::GuestLocal<agl::utl::ResParameterList> child_list(&lists[i]);
        botw::abi::call<bool>(kRigidBodyParamParse, &rigid_bodies[static_cast<u32>(i)],
                              child_list.ptr(), heap);
    }
    return true;
#else
    (void)res_list;
    (void)heap;
    return false;
#endif
}

BOTW_EXPORT(0x038daa48, &RigidBodySetParam::parse);

} // namespace ksys::phys
