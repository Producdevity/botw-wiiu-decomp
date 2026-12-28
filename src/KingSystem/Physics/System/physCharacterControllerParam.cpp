// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/Physics/System/physCharacterControllerParam.h"

#include "KingSystem/Physics/RigidBody/Shape/physShapeParamObj.h"
#include "KingSystem/Physics/System/physParamParse.h"

namespace ksys::phys {

CharacterControllerParam::Form* CharacterControllerParam::Form::construct(Form* self) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<Form*>(agl::utl::kOperatorNew, static_cast<u32>(sizeof(Form)));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(agl::utl::kIParameterListCtor, self);
    self->mVtable = gptr<const void>::from_raw(kVtable);

    botw::abi::call<void>(agl::utl::kIParameterObjCtor, &self->form_header_obj);
    self->form_header_obj.mVtable = gptr<const void>::from_raw(kHeaderObjVtable);

    {
        botw::GuestLocal<sead::SafeString> name(sead::SafeString::fromGuestAddr(0x1032eb8cu));
        botw::GuestLocal<sead::SafeString> meta(sead::SafeString::fromGuestAddr(0x1032e321u));
        botw::abi::call<void>(agl::utl::kParameterBaseCtor, &self->shape_num);
        self->shape_num.mVtable = gptr<const void>::from_raw(kParamS32Vtable);
        botw::abi::call<void>(agl::utl::kParameterBaseInitListNode, &self->shape_num, name.ptr(),
                              name.ptr(), meta.ptr(), &self->form_header_obj);
        self->shape_num.mValue = 0;
    }

    {
        botw::GuestLocal<sead::FixedSafeString<32>> default_str;
        default_str->mStringTop = default_str->mBuffer;
        default_str->mVtable = gptr<const void>::from_raw(0x10263950u);
        default_str->mBufferSize = 32;
        botw::abi::call<void>(0x030b0fbcu, default_str.ptr());
        default_str->mVtable = gptr<const void>::from_raw(kTempFixedStrVtable);

        const auto* empty = botw::guest_to_host<const sead::SafeString>(0x10549fecu);
        empty->callAssureTermination();
        const char* src = empty->mStringTop.get();
        if (default_str->mStringTop.get() != src) {
            empty->callAssureTermination();
            detail::copyTerminated(default_str.ptr(), src);
        }

        botw::GuestLocal<sead::SafeString> name(sead::SafeString::fromGuestAddr(0x1032eb98u));
        botw::GuestLocal<sead::SafeString> meta(sead::SafeString::fromGuestAddr(0x1032e324u));
        default_str->mVtable = gptr<const void>::from_raw(kValueFixedStrVtable);

        botw::abi::call<void>(agl::utl::kParameterBaseCtor, &self->form_type);
        self->form_type.mVtable = gptr<const void>::from_raw(kParamFixedStrVtable);
        auto& str = self->form_type.mValue;
        str.mStringTop = str.mBuffer;
        str.mVtable = gptr<const void>::from_raw(0x10263950u);
        str.mBufferSize = 32;
        botw::abi::call<void>(0x030b0fbcu, &str);
        str.mVtable = gptr<const void>::from_raw(kTempFixedStrVtable);
        str.mBuffer[0] = *botw::guest_to_host<const char>(0x10263a00u);
        str.mVtable = gptr<const void>::from_raw(kValueFixedStrVtable);

        botw::abi::call<void>(agl::utl::kParameterBaseInitListNode, &self->form_type, name.ptr(),
                              name.ptr(), meta.ptr(), &self->form_header_obj);
        default_str->callAssureTermination();
        const char* copy_src = default_str->mStringTop.get();
        if (str.mStringTop.get() != copy_src) {
            default_str->callAssureTermination();
            detail::copyTerminated(&str, copy_src);
        }
    }

    self->shape_params.mSize = 0;
    self->shape_params.mBuffer = nullptr;

    botw::GuestLocal<sead::SafeString> header_name(sead::SafeString::fromGuestAddr(0x1032eba4u));
    botw::abi::call<void>(agl::utl::kIParameterListAddObj, self, &self->form_header_obj,
                          header_name.ptr());
    return self;
#else
    return self;
#endif
}

bool CharacterControllerParam::Form::parse(const agl::utl::ResParameterList* res_list,
                                           sead::Heap* heap) {
#if BOTW_GUEST_LAYOUT
    agl::utl::ResParameterListData* list_data = res_list->mPtr;
    if (!list_data || list_data->getNumObjects() < 2)
        return false;

    auto* objects = detail::getObjects(list_data);
    detail::applyResObj(&form_header_obj, objects);

    const s32 num_shapes = static_cast<s32>(shape_num.mValue);
    if (num_shapes > 0) {
        sead::Heap* alloc_heap = detail::heapOrCurrent(heap);
        auto* buf = detail::tryAllocArray<ShapeParamObj>(alloc_heap, num_shapes);
        if (buf) {
            for (s32 i = 0; i < num_shapes; ++i)
                ShapeParamObj::construct(&buf[i]);
            shape_params.mBuffer = buf;
            shape_params.mSize = num_shapes;
        }
    }

    for (s32 i = 0; i < num_shapes; ++i) {
        ShapeParamObj& shape = shape_params[static_cast<u32>(i)];
        botw::GuestLocal<agl::utl::ResParameterObj> shape_obj(&objects[i + 1]);
        if (!shape.parse(*shape_obj, heap))
            return false;

        botw::GuestLocal<sead::FixedSafeString<32>> name;
        const auto* fmt_str = botw::abi::call<const sead::SafeString*>(
            kFormatFixedStrFn, name.ptr(), botw::guest_to_host<const char>(0x1032ebb0u), i);
        botw::abi::call<void>(agl::utl::kIParameterListAddObj, this, &shape, fmt_str);
    }
    return true;
#else
    (void)res_list;
    (void)heap;
    return false;
#endif
}

CharacterControllerParam* CharacterControllerParam::construct(CharacterControllerParam* self) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<CharacterControllerParam*>(kCtor, self);
#else
    return self;
#endif
}

bool CharacterControllerParam::parse(const agl::utl::ResParameterList* res_list, sead::Heap* heap) {
#if BOTW_GUEST_LAYOUT
    agl::utl::ResParameterListData* list_data = res_list->mPtr;
    if (!list_data || list_data->getNumObjects() < 1)
        return false;

    detail::applyResObj(&obj, detail::getObjects(list_data));

    const s32 num_forms = static_cast<s32>(form_num);
    if (num_forms < 0)
        return false;

    if (num_forms > 0) {
        sead::Heap* alloc_heap = detail::heapOrCurrent(heap);
        auto* buf = detail::tryAllocArray<Form>(alloc_heap, num_forms);
        if (buf) {
            for (s32 i = 0; i < num_forms; ++i)
                Form::construct(&buf[i]);
            forms.mBuffer = buf;
            forms.mSize = num_forms;
        }
    }

    auto* lists = detail::getLists(list_data);
    for (s32 i = 0; i < num_forms; ++i) {
        Form& form = forms[static_cast<u32>(i)];
        botw::GuestLocal<agl::utl::ResParameterList> child_list(&lists[i]);
        if (!form.parse(child_list.ptr(), heap))
            return false;

        botw::GuestLocal<sead::FixedSafeString<32>> name;
        const auto* fmt_str = botw::abi::call<const sead::SafeString*>(
            kFormatFixedStrFn, name.ptr(), botw::guest_to_host<const char>(0x1032ebc0u), i);
        botw::abi::call<void>(agl::utl::kIParameterListAddList, this, &form, fmt_str);
    }
    return true;
#else
    (void)res_list;
    (void)heap;
    return false;
#endif
}

BOTW_EXPORT(0x038976f8, &CharacterControllerParam::Form::construct);
BOTW_EXPORT(0x03897a7c, &CharacterControllerParam::Form::parse);
BOTW_EXPORT(0x03897c38, &CharacterControllerParam::parse);

} // namespace ksys::phys
