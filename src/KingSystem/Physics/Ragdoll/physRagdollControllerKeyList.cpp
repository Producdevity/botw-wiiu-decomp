// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/Physics/Ragdoll/physRagdollControllerKeyList.h"

#include "utility/aglParameterIO.h"

namespace ksys::phys {

namespace {

template <typename T, u32 VtableAddr> T* constructRagdollKeyObj(T* self) {
    if (!self) {
        self = botw::abi::call<T*>(agl::utl::kOperatorNew, static_cast<u32>(sizeof(T)));
        if (!self)
            return nullptr;
    }
    new (self) T;
#if BOTW_GUEST_LAYOUT
    self->mVtable = gptr<const void>::from_raw(VtableAddr);
#else
    (void)VtableAddr;
#endif
    return self;
}

} // namespace

RagdollControllerKey::RagdollControllerKey()
    : key("", "key", "", "", this, kParamStrVtable),
      hierarchy_gain(0.0f, "hierarchy_gain", "", "", this, kParamF32Vtable),
      velocity_damping(0.0f, "velocity_damping", "", "", this, kParamF32Vtable),
      acceleration_gain(0.0f, "acceleration_gain", "", "", this, kParamF32Vtable),
      velocity_gain(0.0f, "velocity_gain", "", "", this, kParamF32Vtable),
      position_gain(0.0f, "position_gain", "", "", this, kParamF32Vtable),
      position_max_linear_velocity(0.0f, "position_max_linear_velocity", "", "", this,
                                   kParamF32Vtable),
      position_max_angular_velocity(0.0f, "position_max_angular_velocity", "", "", this,
                                    kParamF32Vtable),
      snap_gain(0.0f, "snap_gain", "", "", this, kParamF32Vtable),
      snap_max_linear_velocity(0.0f, "snap_max_linear_velocity", "", "", this, kParamF32Vtable),
      snap_max_angular_velocity(0.0f, "snap_max_angular_velocity", "", "", this, kParamF32Vtable),
      snap_max_linear_distance(0.0f, "snap_max_linear_distance", "", "", this, kParamF32Vtable),
      snap_max_angular_distance(0.0f, "snap_max_angular_distance", "", "", this, kParamF32Vtable) {
#if BOTW_GUEST_LAYOUT
    key.mValue.mStringTop = botw::guest_to_host<sead::SafeString>(0x10549fecu)->mStringTop;
#endif
}

bool RagdollControllerKeyList::parse_(const void* data, u32 size, sead::Heap* heap) {
    (void)size;
#if BOTW_GUEST_LAYOUT
    if (data == nullptr)
        return false;

    botw::GuestLocal<agl::utl::ResParameterArchive> archive;
    botw::abi::call<void>(agl::utl::kResParameterArchiveCtor, archive.ptr(), data);

    const auto* arc_data = static_cast<const u8*>(archive->mData.get());
    const s32 root_off = *reinterpret_cast<const be<s32>*>(arc_data + 0x14);
    auto* root_list_data = reinterpret_cast<agl::utl::ResParameterListData*>(
        const_cast<u8*>(arc_data) + root_off + 0x30);
    botw::GuestLocal<agl::utl::ResParameterList> root_list(root_list_data);

    botw::GuestLocal<sead::SafeString> key_name(sead::SafeString::fromGuestAddr(0x10332e2cu));
    const u32 hash = botw::abi::call<u32>(agl::utl::ParameterBase::kCalcHash, key_name.ptr());
    const s32 idx = botw::abi::call<s32>(0x03adf278u, root_list.ptr(), hash);
    if (idx == -1)
        return false;

    auto* list_data = reinterpret_cast<agl::utl::ResParameterListData*>(
        reinterpret_cast<u8*>(root_list_data) + root_list_data->getListsOffset() +
        static_cast<u32>(idx) * 0xcu);
    if (list_data == nullptr)
        return false;

    const u32 num_objs = static_cast<u32>(list_data->getNumObjects());
    if (num_objs == 0u)
        return false;

    sead::Heap* alloc_heap = heap;
    if (alloc_heap == nullptr) {
        void* heap_mgr = botw::global_at<gptr<void>, 0x1046c8b0u>();
        alloc_heap = botw::abi::call<sead::Heap*>(0x030aa1acu, heap_mgr);
    }

    const u32 vtbl = *botw::guest_to_host<const be<u32>>(botw::host_to_guest(alloc_heap) + 0x0cu);
    const u32 try_alloc_fn = *botw::guest_to_host<const be<u32>>(vtbl + 0x34u);
    auto* raw_buf =
        botw::abi::call<RagdollControllerKey*>(try_alloc_fn, alloc_heap, num_objs * 0xf0u, 4u);
    if (raw_buf != nullptr) {
        for (u32 i = 0u; i < num_objs; ++i) {
            constructRagdollKeyObj<RagdollControllerKey, RagdollControllerKey::kObjVtable>(raw_buf +
                                                                                           i);
        }
        mKeys.mSize = static_cast<s32>(num_objs);
        mKeys.mBuffer = raw_buf;
    }

    const f32 blend = *botw::guest_to_host<const be<f32>>(0x10332d10u);
    auto* objs = reinterpret_cast<agl::utl::ResParameterObjData*>(reinterpret_cast<u8*>(list_data) +
                                                                  list_data->getObjectsOffset());
    for (u32 i = 0u; i < num_objs; ++i) {
        RagdollControllerKey* base = mKeys.mBuffer.get();
        RagdollControllerKey* key =
            (i < static_cast<u32>(static_cast<s32>(mKeys.mSize))) ? (base + i) : base;
        botw::GuestLocal<agl::utl::ResParameterObj> param_obj(&objs[i]);
        botw::GuestLocal<agl::utl::ResParameterObj> empty_obj(nullptr);
        botw::abi::call<void>(0x03ad51fcu, key, false, param_obj.ptr(), empty_obj.ptr(), nullptr,
                              blend);
    }
    return true;
#else
    (void)data;
    (void)heap;
    return false;
#endif
}

BOTW_EXPORT(0x038d3fdc,
            &constructRagdollKeyObj<RagdollControllerKey, RagdollControllerKey::kObjVtable>);
BOTW_EXPORT(0x038d450c, &RagdollControllerKeyList::parse_);

} // namespace ksys::phys
