// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/Resource/Actor/resResourceActorCapture.h"

namespace ksys::res {

ActorCapture* ActorCapture::construct(ActorCapture* self) {
#if BOTW_GUEST_LAYOUT
    constexpr u32 kOperatorNew = 0x0308e578u;
    constexpr u32 kIParamIOCtor = 0x03ad3140u;
    constexpr u32 kBufferedSafeStringInit = 0x030b0fbcu;
    constexpr u32 kResourceCtor = 0x037e591cu;
    constexpr u32 kAddObj = 0x03ad425cu;
    constexpr u32 kOSBlockMove = 0x04004fd0u;

    constexpr u32 kParamVec3Vtable = 0x102ecca4u;
    constexpr u32 kParamF32Vtable = 0x102ecc14u;
    constexpr u32 kParamBoolVtable = 0x102ecb84u;
    constexpr u32 kParamFixedStr32Vtable = 0x102ecd34u;

    if (!self) {
        self = botw::abi::call<ActorCapture*>(kOperatorNew, static_cast<u32>(sizeof(ActorCapture)));
        if (!self)
            return nullptr;
    }

    {
        botw::GuestLocal<sead::SafeString> ext(sead::SafeString::fromGuestAddr(0x102ecf5cu));
        botw::abi::call<void>(kIParamIOCtor, self, ext.ptr(), 0u);
    }
    self->mParamIOVtable = gptr<const void>::from_raw(0x102ece0cu);
    self->mParamIOBaseVtable = gptr<const void>::from_raw(0x102ecadcu);
    self->mParamIOIndex = 28;

    self->mParamIOName.mStringTop = self->mParamIOName.mBuffer;
    self->mParamIOName.mVtable = gptr<const void>::from_raw(0x10263950u);
    self->mParamIOName.mBufferSize = 128;
    botw::abi::call<void>(kBufferedSafeStringInit, &self->mParamIOName);
    self->mParamIOName.mVtable = gptr<const void>::from_raw(0x102ecaecu);
    const u8 nul = *botw::guest_to_host<const u8>(0x10263a00u);
    *botw::guest_to_host<u8>(self->mParamIOName.mStringTop.raw()) = nul;
    self->mParamIOName.mVtable = gptr<const void>::from_raw(0x102ecb1cu);

    botw::abi::call<void>(kResourceCtor, self->mResourceBase);
    self->mParamIOVtable = gptr<const void>::from_raw(0x102ed15cu);
    self->mParamIOBaseVtable = gptr<const void>::from_raw(0x102ed1f4u);
    *reinterpret_cast<gptr<const void>*>(self->mResourceBase) =
        gptr<const void>::from_raw(0x102ed214u);
    self->mResourceVtable = gptr<const void>::from_raw(0x102ed204u);

    botw::abi::call<void>(agl::utl::kIParameterObjCtor, &self->mCameraInfoObj);
    self->mCameraInfoObj.mVtable = gptr<const void>::from_raw(0x102ece7cu);
    self->mCameraInfoObj.position.constructBase(kParamVec3Vtable);
    self->mCameraInfoObj.direction.constructBase(kParamVec3Vtable);
    self->mCameraInfoObj.fov.constructBase(kParamF32Vtable);
    self->mCameraInfoObj.tilt.constructBase(kParamF32Vtable);

    botw::abi::call<void>(agl::utl::kIParameterObjCtor, &self->mActorInfoObj);
    self->mActorInfoObj.mVtable = gptr<const void>::from_raw(0x102ecec4u);
    self->mActorInfoObj.position.constructBase(kParamVec3Vtable);
    self->mActorInfoObj.rotation.constructBase(kParamVec3Vtable);
    self->mActorInfoObj.as_name.constructBase(kParamFixedStr32Vtable);
    {
        auto& s = self->mActorInfoObj.as_name.mValue;
        s.mStringTop = s.mBuffer;
        s.mVtable = gptr<const void>::from_raw(0x10263950u);
        s.mBufferSize = 32;
        botw::abi::call<void>(kBufferedSafeStringInit, &s);
        s.mVtable = gptr<const void>::from_raw(0x102eca74u);
        *botw::guest_to_host<u8>(s.mStringTop.raw()) = nul;
        s.mVtable = gptr<const void>::from_raw(0x102ecaa4u);
    }
    self->mActorInfoObj.apply_skel_anim.constructBase(kParamBoolVtable);
    self->mActorInfoObj.frame.constructBase(kParamF32Vtable);
    self->mActorInfoObj.bounding_adjustment.constructBase(kParamBoolVtable);
    self->mActorInfoObj.force_idle.constructBase(kParamBoolVtable);
    self->mActorInfoObj.disable_cloth.constructBase(kParamBoolVtable);

    botw::abi::call<void>(agl::utl::kIParameterObjCtor, &self->mLightInfoObj);
    self->mLightInfoObj.mVtable = gptr<const void>::from_raw(0x102ecf0cu);
    self->mLightInfoObj.direction.constructBase(kParamVec3Vtable);

    auto add_obj = [self](agl::utl::IParameterObj* obj, u32 name_addr) {
        botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(name_addr));
        botw::abi::call<void>(kAddObj, self, obj, key.ptr());
    };
    auto init_node = [](agl::utl::ParameterBase* p, u32 name_addr, u32 label_addr, u32 meta_addr,
                        agl::utl::IParameterObj* obj) {
        botw::GuestLocal<sead::SafeString> name(sead::SafeString::fromGuestAddr(name_addr));
        botw::GuestLocal<sead::SafeString> label(sead::SafeString::fromGuestAddr(label_addr));
        botw::GuestLocal<sead::SafeString> meta(sead::SafeString::fromGuestAddr(meta_addr));
        p->initializeListNode(*name, *label, *meta, obj);
    };
    auto copy_vec3 = [](sead::Vector3f& dst, u32 src_addr) {
        dst.x = static_cast<f32>(*botw::guest_to_host<const be<f32>>(src_addr));
        dst.y = static_cast<f32>(*botw::guest_to_host<const be<f32>>(src_addr + 4u));
        dst.z = static_cast<f32>(*botw::guest_to_host<const be<f32>>(src_addr + 8u));
    };

    add_obj(&self->mCameraInfoObj, 0x102ed008u);
    init_node(&self->mCameraInfoObj.position, 0x102ecf6cu, 0x102ecf90u, 0x102eca42u,
              &self->mCameraInfoObj);
    copy_vec3(self->mCameraInfoObj.position.mValue, 0x1055817cu);

    init_node(&self->mCameraInfoObj.direction, 0x102ecf7cu, 0x102ed094u, 0x102eca42u,
              &self->mCameraInfoObj);
    copy_vec3(self->mCameraInfoObj.direction.mValue, 0x10558188u);

    init_node(&self->mCameraInfoObj.fov, 0x102ecf80u, 0x102ecfa0u, 0x102eca41u,
              &self->mCameraInfoObj);
    self->mCameraInfoObj.fov.mValue =
        static_cast<f32>(*botw::guest_to_host<const be<f32>>(0x102ecf54u));

    init_node(&self->mCameraInfoObj.tilt, 0x102ecf74u, 0x102ed0a8u, 0x102eca41u,
              &self->mCameraInfoObj);
    const f32 zero_f = static_cast<f32>(*botw::guest_to_host<const be<f32>>(0x102ecf58u));
    self->mCameraInfoObj.tilt.mValue = zero_f;

    add_obj(&self->mActorInfoObj, 0x102ed0bcu);
    init_node(&self->mActorInfoObj.position, 0x102ecf6cu, 0x102ecfb0u, 0x102eca42u,
              &self->mActorInfoObj);
    copy_vec3(self->mActorInfoObj.position.mValue, 0x10558194u);

    init_node(&self->mActorInfoObj.rotation, 0x102ecf88u, 0x102ecfc0u, 0x102eca42u,
              &self->mActorInfoObj);
    copy_vec3(self->mActorInfoObj.rotation.mValue, 0x105581a0u);

    auto copy_buffered = [&](sead::FixedSafeString<32>& dst, const sead::SafeString* src) {
        const u32 src_vtbl = src->mVtable.raw();
        const u32 assure_fn = *botw::guest_to_host<const be<u32>>(src_vtbl + 0x1cu);
        const u32 dst_addr = dst.mStringTop.raw();
        botw::abi::call<void>(assure_fn, src);
        const u32 src_addr = src->mStringTop.raw();
        if (dst_addr != src_addr) {
            const u32 src_vtbl2 = src->mVtable.raw();
            const u32 assure_fn2 = *botw::guest_to_host<const be<u32>>(src_vtbl2 + 0x1cu);
            botw::abi::call<void>(assure_fn2, src);
            const u32 cur_src = src->mStringTop.raw();
            const u8 term = *botw::guest_to_host<const u8>(0x10263a00u);
            s32 len = 0;
            if (*botw::guest_to_host<const u8>(cur_src) != term) {
                while (true) {
                    ++len;
                    if (len > 0x80000) {
                        len = 0;
                        break;
                    }
                    if (*botw::guest_to_host<const u8>(cur_src + static_cast<u32>(len)) == term)
                        break;
                }
            }
            const s32 buf_sz = static_cast<s32>(dst.mBufferSize);
            if (len >= buf_sz)
                len = buf_sz - 1;
            botw::abi::call<void>(kOSBlockMove, botw::guest_to_host<void>(dst_addr),
                                  botw::guest_to_host<const void>(src_addr), static_cast<u32>(len),
                                  0u);
            *botw::guest_to_host<u8>(dst_addr + static_cast<u32>(len)) = term;
        }
    };

    {
        botw::GuestLocal<sead::FixedSafeString<32>> tmp(sead::SafeString::NoInitTag{});
        tmp->mStringTop = tmp->mBuffer;
        tmp->mVtable = gptr<const void>::from_raw(0x10263950u);
        tmp->mBufferSize = 32;
        botw::abi::call<void>(kBufferedSafeStringInit, tmp.ptr());
        tmp->mVtable = gptr<const void>::from_raw(0x102eca74u);
        copy_buffered(*tmp, botw::guest_to_host<const sead::SafeString>(0x10549fecu));
        tmp->mVtable = gptr<const void>::from_raw(0x102ecaa4u);

        init_node(&self->mActorInfoObj.as_name, 0x102ecf64u, 0x102ecfd0u, 0x102eca43u,
                  &self->mActorInfoObj);
        copy_buffered(self->mActorInfoObj.as_name.mValue, tmp.ptr());
    }

    init_node(&self->mActorInfoObj.apply_skel_anim, 0x102ed0c8u, 0x102ed048u, 0x102eca40u,
              &self->mActorInfoObj);
    self->mActorInfoObj.apply_skel_anim.mValue = false;

    init_node(&self->mActorInfoObj.frame, 0x102ed0d8u, 0x102ed0e4u, 0x102eca41u,
              &self->mActorInfoObj);
    self->mActorInfoObj.frame.mValue = zero_f;

    init_node(&self->mActorInfoObj.bounding_adjustment, 0x102ecfe8u, 0x102ed014u, 0x102eca40u,
              &self->mActorInfoObj);
    self->mActorInfoObj.bounding_adjustment.mValue = false;

    init_node(&self->mActorInfoObj.force_idle, 0x102ed10cu, 0x102ed118u, 0x102eca40u,
              &self->mActorInfoObj);
    self->mActorInfoObj.force_idle.mValue = false;

    init_node(&self->mActorInfoObj.disable_cloth, 0x102ed084u, 0x102ed128u, 0x102eca40u,
              &self->mActorInfoObj);
    self->mActorInfoObj.disable_cloth.mValue = false;

    add_obj(&self->mLightInfoObj, 0x102ed13cu);
    init_node(&self->mLightInfoObj.direction, 0x102ecf70u, 0x102ecff8u, 0x102eca42u,
              &self->mLightInfoObj);
    copy_vec3(self->mLightInfoObj.direction.mValue, 0x105581acu);

    return self;
#else
    return self;
#endif
}

BOTW_EXPORT(0x035d46b8, &ActorCapture::construct);

} // namespace ksys::res
