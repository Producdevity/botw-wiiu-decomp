// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/Physics/System/physParamSet.h"

#include <new>

#include "KingSystem/Physics/Cloth/physClothParam.h"
#include "KingSystem/Physics/Ragdoll/physRagdollParam.h"
#include "KingSystem/Physics/RigidBody/physRigidBodySetParam.h"

namespace ksys::phys {

ParamSet::ParamSet()
    : use_rigid_body_set_num(0, "use_rigid_body_set_num", "use_rigid_body_set_num", "", &obj,
                             kParamS32Vtable),
      use_character_controller(false, "use_character_controller", "use_character_controller", "",
                               &obj, kParamBoolVtable),
      use_ragdoll(false, "use_ragdoll", "use_ragdoll", "", &obj, kParamBoolVtable),
      use_support_bone(false, "use_support_bone", "use_support_bone", "", &obj, kParamBoolVtable),
      use_cloth(false, "use_cloth", "use_cloth", "", &obj, kParamBoolVtable),
      use_contact_info(false, "use_contact_info", "use_contact_info", "", &obj, kParamBoolVtable),
      use_system_group_handler(true, "use_system_group_handler", "use_system_group_handler", "",
                               &obj, kParamBoolVtable),
      use_edge_rigid_body_num(0, "use_edge_rigid_body_num", "use_edge_rigid_body_num", "", &obj,
                              kParamS32Vtable) {
#if BOTW_GUEST_LAYOUT
    mVtable = gptr<const void>::from_raw(kVtable);
#endif
    rigid_body_sets.mBuffer = nullptr;
    rigid_body_sets.mSize = 0;
}

ParamSet* ParamSet::construct(ParamSet* self) {
    if (!self) {
#if BOTW_GUEST_LAYOUT
        self =
            botw::abi::call<ParamSet*>(agl::utl::kOperatorNew, static_cast<u32>(sizeof(ParamSet)));
        if (!self)
            return nullptr;
#else
        return new ParamSet();
#endif
    }
    new (self) ParamSet;
    return self;
}

RigidBodySetParam* ParamSet::getRigidBodySet(s32 idx) {
    return &rigid_body_sets[static_cast<u32>(idx)];
}

bool ParamSet::doParse(agl::utl::IParameterList* parent,
                       const agl::utl::ResParameterArchive& archive, sead::Heap* heap) {
#if BOTW_GUEST_LAYOUT
    const auto* arc_data = static_cast<const u8*>(archive.mData.get());
    const s32 root_off = *reinterpret_cast<const be<s32>*>(arc_data + 0x14);
    const u8* root_hdr = arc_data + root_off;
    const u16 extra_words = *reinterpret_cast<const be<u16>*>(root_hdr + 0x36);
    auto* root_list_data = reinterpret_cast<agl::utl::ResParameterListData*>(
        const_cast<u8*>(root_hdr) + 0x30 + static_cast<u32>(extra_words) * 4u);
    botw::GuestLocal<agl::utl::ResParameterList> root_list(root_list_data);
    if (root_list_data->getNumObjects() == 0)
        return false;

    auto* obj_data = reinterpret_cast<agl::utl::ResParameterObjData*>(
        reinterpret_cast<u8*>(root_list_data) + root_list_data->getObjectsOffset());
    botw::GuestLocal<agl::utl::ResParameterObj> param_obj(obj_data);
    botw::GuestLocal<agl::utl::ResParameterObj> empty_obj(nullptr);
    const f32 blend = *botw::guest_to_host<const be<f32>>(0x102ccc64u);
    botw::abi::call<void>(0x03ad51fcu, &obj, false, param_obj.ptr(), empty_obj.ptr(), nullptr,
                          blend);

    const auto searchList = [&](u32 key_addr) -> agl::utl::ResParameterListData* {
        botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(key_addr));
        const u32 hash = botw::abi::call<u32>(agl::utl::ParameterBase::kCalcHash, key.ptr());
        // Clear mVtable so reused guest stack slots are not misread as SafeString.
        key->mVtable = nullptr;
        const s32 idx = botw::abi::call<s32>(0x03adf278u, root_list.ptr(), hash);
        if (idx == -1)
            return nullptr;
        return reinterpret_cast<agl::utl::ResParameterListData*>(
            reinterpret_cast<u8*>(root_list_data) + root_list_data->getListsOffset() +
            static_cast<u32>(idx) * 0xcu);
    };

    const s32 rb_set_num = static_cast<s32>(use_rigid_body_set_num.mValue);
    if (rb_set_num > 0) {
        sead::Heap* alloc_heap = heap;
        if (!alloc_heap) {
            void* heap_mgr = botw::global_at<gptr<void>, 0x1046c8b0u>();
            alloc_heap = botw::abi::call<sead::Heap*>(0x030aa1acu, heap_mgr);
        }
        const u32 vtbl =
            *botw::guest_to_host<const be<u32>>(botw::host_to_guest(alloc_heap) + 0x0cu);
        const u32 try_alloc_fn = *botw::guest_to_host<const be<u32>>(vtbl + 0x34u);
        u8* buf = botw::abi::call<u8*>(try_alloc_fn, alloc_heap,
                                       static_cast<u32>(rb_set_num) * 0x98u, 4u);
        if (buf) {
            for (s32 i = 0; i < rb_set_num; ++i)
                botw::abi::call<void>(0x038da704u, buf + static_cast<u32>(i) * 0x98u);
            rigid_body_sets.mBuffer = reinterpret_cast<RigidBodySetParam*>(buf);
            rigid_body_sets.mSize = rb_set_num;
        }

        auto* rb_list_data = searchList(0x102ccca8u);
        if (!rb_list_data)
            return false;

        const u32 num_lists = rb_list_data->getNumLists();
        if (num_lists != 0u) {
            u8* child_list = reinterpret_cast<u8*>(rb_list_data) + rb_list_data->getListsOffset();
            for (u32 i = 0; i < num_lists; ++i) {
                auto* rb_buf = reinterpret_cast<u8*>(rigid_body_sets.mBuffer.get());
                u8* elem = (i < static_cast<u32>(static_cast<s32>(rigid_body_sets.mSize)))
                               ? (rb_buf + i * 0x98u)
                               : rb_buf;
                botw::GuestLocal<agl::utl::ResParameterList> child_res(
                    reinterpret_cast<agl::utl::ResParameterListData*>(child_list + i * 0xcu));
                if (botw::abi::call<u32>(0x038daa48u, elem, child_res.ptr(), heap) == 0u)
                    return false;
            }
        }
    }

    if (static_cast<u8>(use_character_controller.mValue) != 0) {
        void* raw = botw::abi::call<void*>(0x0308e5a0u, 0x300u, heap, 4u);
        auto* cc = raw ? botw::abi::call<CharacterControllerParam*>(0x03896190u, raw) : nullptr;
        character_controller = cc;
        botw::GuestLocal<agl::utl::ResParameterList> cc_res(searchList(0x102ccc78u));
        if (botw::abi::call<u32>(0x03897c38u, cc, cc_res.ptr(), heap) != 1u)
            return false;
    }

    if (static_cast<u8>(use_contact_info.mValue) != 0) {
        void* raw = botw::abi::call<void*>(0x0308e5a0u, 0x70u, heap, 4u);
        auto* ci = raw ? botw::abi::call<ContactInfoParam*>(0x038995e0u, raw) : nullptr;
        contact_info = ci;
        botw::GuestLocal<agl::utl::ResParameterList> ci_res(searchList(0x102cccb8u));
        if (botw::abi::call<u32>(0x0389a2d4u, ci, ci_res.ptr(), heap) != 1u)
            return false;
    }

    if (static_cast<u8>(use_support_bone.mValue) != 0) {
        void* raw = botw::abi::call<void*>(0x0308e5a0u, 0x34u, heap, 4u);
        auto* sb = raw ? botw::abi::call<SupportBoneParam*>(0x0381b63cu, raw) : nullptr;
        support_bone = sb;
        botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x102ccc8cu));
        addObj(reinterpret_cast<agl::utl::IParameterObj*>(sb), *key);
        key->mVtable = nullptr;
    }

    if (static_cast<u8>(use_ragdoll.mValue) != 0) {
        void* raw = botw::abi::call<void*>(0x0308e5a0u, 0x84u, heap, 4u);
        RagdollParam* rd = raw ? constructRagdollParam(static_cast<RagdollParam*>(raw)) : nullptr;
        ragdoll = rd;
        botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x102ccc68u));
        addObj(rd, *key);
        key->mVtable = nullptr;
    }

    if (static_cast<u8>(use_cloth.mValue) != 0) {
        void* raw = botw::abi::call<void*>(0x0308e5a0u, 0x10cu, heap, 4u);
        auto* cs = raw ? botw::abi::call<ClothSetParam*>(0x0380a3e0u, raw) : nullptr;
        cloth_set = cs;
        if (auto* cs_list = searchList(0x102ccc70u); cs_list != nullptr) {
            botw::GuestLocal<agl::utl::ResParameterList> cs_res(cs_list);
            botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x102ccc70u));
            addList(cs, *key);
            key->mVtable = nullptr;
            if (botw::abi::call<u32>(0x0380a680u, cs, cs_res.ptr(), heap) == 0u)
                return false;
        }
    }

    const s32 edge_num = static_cast<s32>(use_edge_rigid_body_num.mValue);
    if (edge_num > 0) {
        void* raw = botw::abi::call<void*>(0x0308e5a0u, 0x2cu, heap, 4u);
        auto* edge = raw ? botw::abi::call<EdgeRigidBodySetParam*>(0x038d5ad4u, raw) : nullptr;
        edge_rigid_body_set = edge;
        botw::abi::call<void>(0x038d5c2cu, edge, edge_num, heap);
        botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x102ccc98u));
        addList(reinterpret_cast<agl::utl::IParameterList*>(edge), *key);
        key->mVtable = nullptr;
    }

    applyResParameterList(root_list.ptr());

    num_rigid_bodies_with_link_matrix = 0;
    const u8 nul = *botw::guest_to_host<const u8>(0x10263a00u);
    for (s32 i = 0; i < rb_set_num; ++i) {
        void* rb_set = botw::abi::call<void*>(0x034c8f7cu, this, i);
        const s32 rb_num = botw::abi::call<s32>(0x038daa40u, rb_set);
        for (s32 j = 0; j < rb_num; ++j) {
            const u32 rb_buf_ea = static_cast<u32>(
                *botw::guest_to_host<const be<u32>>(botw::host_to_guest(rb_set) + 0x94u));
            const u32 rb_cap = static_cast<u32>(
                *botw::guest_to_host<const be<u32>>(botw::host_to_guest(rb_set) + 0x90u));
            const u32 rb_ea =
                rb_buf_ea + ((static_cast<u32>(j) < rb_cap) ? (static_cast<u32>(j) * 0x338u) : 0u);
            const u32 str_ea =
                static_cast<u32>(*botw::guest_to_host<const be<u32>>(rb_ea + 0x2d4u));
            if (*botw::guest_to_host<const u8>(str_ea) != nul) {
                num_rigid_bodies_with_link_matrix =
                    static_cast<s32>(num_rigid_bodies_with_link_matrix) + 1;
            }
        }
    }

    botw::GuestLocal<sead::SafeString> list_name(sead::SafeString::fromGuestAddr(0x102cccccu));
    parent->addList(this, *list_name);
    return true;
#else
    (void)parent;
    (void)archive;
    (void)heap;
    return false;
#endif
}

BOTW_EXPORT(0x034c89e4, &ParamSet::construct);
BOTW_EXPORT(0x034c8f98, &ParamSet::doParse);

} // namespace ksys::phys
