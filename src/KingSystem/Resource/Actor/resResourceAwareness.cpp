// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/Resource/Actor/resResourceAwareness.h"

#include <cstring>

namespace ksys::res {

namespace {

[[maybe_unused]] void initTempFixedSafeString32(sead::FixedSafeString<32>* dst, const char* str) {
#if BOTW_GUEST_LAYOUT
    dst->mStringTop = dst->mBuffer;
    dst->mVtable = gptr<const void>::from_raw(0x10263950u);
    dst->mBufferSize = 32;
    botw::abi::call<void>(0x030b0fbcu, dst);
    const u8 nul = *botw::guest_to_host<u8>(0x10263a00u);
    const char* s = str;
    s32 len = 0;
    if (static_cast<u8>(*s) != nul) {
        while (true) {
            ++len;
            if (len > 0x80000) {
                len = 0;
                break;
            }
            ++s;
            if (static_cast<u8>(*s) == nul)
                break;
        }
    }
    if (len >= 32)
        len = 31;
    botw::abi::call<void>(0x04004fd0u, dst->mBuffer, str, static_cast<u32>(len), 0u);
    dst->mBuffer[len] = static_cast<char>(nul);
    dst->mVtable = gptr<const void>::from_raw(0x1033ba0cu);
#else
    (void)dst;
    (void)str;
#endif
}

[[maybe_unused]] sead::FixedSafeString<32>*
constructAwarenessFixedStr32(sead::FixedSafeString<32>* self, const sead::SafeString* src) {
    if (!self) {
        self = botw::abi::call<sead::FixedSafeString<32>*>(
            agl::utl::kOperatorNew, static_cast<u32>(sizeof(sead::FixedSafeString<32>)));
        if (!self)
            return nullptr;
    }
#if BOTW_GUEST_LAYOUT
    self->mStringTop = self->mBuffer;
    self->mVtable = gptr<const void>::from_raw(0x10263950u);
    self->mBufferSize = 32;
    botw::abi::call<void>(0x030b0fbcu, self);
    self->mVtable = gptr<const void>::from_raw(0x1033b9dcu);
    u32 assure_fn = *botw::guest_to_host<be<u32>>(src->mVtable.raw() + 0x1cu);
    botw::abi::call<void>(assure_fn, src);
    const char* src_top = src->cstr();
    char* dst_top = const_cast<char*>(self->cstr());
    if (dst_top != src_top) {
        u32 assure_fn2 = *botw::guest_to_host<be<u32>>(src->mVtable.raw() + 0x1cu);
        botw::abi::call<void>(assure_fn2, src);
        const char* s = src->cstr();
        const u8 nul = *botw::guest_to_host<u8>(0x10263a00u);
        s32 len = 0;
        if (static_cast<u8>(*s) != nul) {
            while (true) {
                ++len;
                if (len > 0x80000) {
                    len = 0;
                    break;
                }
                ++s;
                if (static_cast<u8>(*s) == nul)
                    break;
            }
        }
        const s32 buf_size = static_cast<s32>(self->mBufferSize);
        if (len >= buf_size)
            len = buf_size - 1;
        botw::abi::call<void>(0x04004fd0u, dst_top, src_top, static_cast<u32>(len), 0u);
        dst_top[len] = static_cast<char>(nul);
    }
    self->mVtable = gptr<const void>::from_raw(0x1033ba0cu);
#else
    (void)src;
#endif
    return self;
}

[[maybe_unused]] void destroyAwarenessSafeString(sead::SafeString* self, u32 flags) {
    if (self && (flags & 1u) != 0u)
        botw::abi::tail_call<void>(agl::utl::kOperatorDelete, self);
}

[[maybe_unused]] sead::SafeString* constructAwarenessSafeString(sead::SafeString* self,
                                                                const char* str) {
    if (!self) {
        self = botw::abi::call<sead::SafeString*>(agl::utl::kOperatorNew,
                                                  static_cast<u32>(sizeof(sead::SafeString)));
        if (!self)
            return nullptr;
    }
    self->mStringTop = str;
#if BOTW_GUEST_LAYOUT
    self->mVtable = gptr<const void>::from_raw(sead::SafeString::kWiiUVtable);
#endif
    return self;
}

template <typename T>
void initAwarenessScalarParam(agl::utl::Parameter<T>* self, const be<T>* value,
                              const sead::SafeString* name, const sead::SafeString* label,
                              agl::utl::IParameterObj* obj) {
    botw::GuestLocal<sead::SafeString> meta(botw::guest_rodata_cstr(""));
    self->initializeListNode(*name, *label, *meta, obj);
    if constexpr (std::is_same_v<T, bool>) {
        u8 raw{};
        std::memcpy(&raw, value, 1);
        std::memcpy(&self->mValue, &raw, 1);
    } else if constexpr (std::is_same_v<T, f32>) {
        self->mValue = static_cast<f32>(static_cast<f64>(static_cast<f32>(*value)));
    } else {
        self->mValue = static_cast<T>(*value);
    }
}

[[maybe_unused]] void
initAwarenessFixedStr32Param(agl::utl::Parameter<sead::FixedSafeString<32>>* self,
                             const sead::FixedSafeString<32>* value, const sead::SafeString* name,
                             const sead::SafeString* label, agl::utl::IParameterObj* obj) {
    botw::GuestLocal<sead::SafeString> meta(botw::guest_rodata_cstr(""));
    self->initializeListNode(*name, *label, *meta, obj);
#if BOTW_GUEST_LAYOUT
    u32 assure_fn = *botw::guest_to_host<be<u32>>(value->mVtable.raw() + 0x1cu);
    botw::abi::call<void>(assure_fn, value);
    const char* src_top = value->cstr();
    char* dst_top = const_cast<char*>(self->mValue.cstr());
    if (dst_top == src_top)
        return;
    u32 assure_fn2 = *botw::guest_to_host<be<u32>>(value->mVtable.raw() + 0x1cu);
    botw::abi::call<void>(assure_fn2, value);
    const char* s = value->cstr();
    const u8 nul = *botw::guest_to_host<u8>(0x10263a00u);
    s32 len = 0;
    if (static_cast<u8>(*s) != nul) {
        while (true) {
            ++len;
            if (len > 0x80000) {
                len = 0;
                break;
            }
            ++s;
            if (static_cast<u8>(*s) == nul)
                break;
        }
    }
    const s32 buf_size = static_cast<s32>(self->mValue.mBufferSize);
    if (len >= buf_size)
        len = buf_size - 1;
    botw::abi::call<void>(0x04004fd0u, dst_top, src_top, static_cast<u32>(len), 0u);
    dst_top[len] = static_cast<char>(nul);
#else
    (void)value;
#endif
}

[[maybe_unused]] f32 degToRad(f32 deg) { return deg * 0.01745329238474369f; }

} // namespace

bool Awareness::parse_(u8* data, u32, void*) {
    auto add_obj = [this](agl::utl::IParameterObj* obj, const char* name) {
        botw::GuestLocal<sead::SafeString> ss(botw::guest_rodata_cstr(name));
        addObj(obj, *ss);
    };

    auto init_str32 = [](agl::utl::Parameter<sead::FixedSafeString<32>>& param, u32 val_addr,
                         const char* val, const char* name, agl::utl::IParameterObj* obj) {
#if BOTW_GUEST_LAYOUT
        (void)val;
        botw::GuestLocal<sead::SafeString> src(botw::guest_to_host<const char>(val_addr));
#else
        (void)val_addr;
        botw::GuestLocal<sead::SafeString> src(val);
#endif
        botw::GuestLocal<sead::FixedSafeString<32>> tmp;
        constructAwarenessFixedStr32(tmp.ptr(), src.ptr());
        param.init(*tmp, name, "", obj);
    };

    add_obj(&mBasisObj, "Basis");
    add_obj(&mSightObj, "Sight");
    add_obj(&mHearingObj, "Hearing");
    add_obj(&mSenseObj, "Sense");
    add_obj(&mWorryObj, "Worry");

    contactpoint_num.init(64, "contactpoint_num", "", &mBasisObj);
    init_str32(base_node_name, 0x1033bae4u, "", "base_node_name", &mBasisObj);
    is_bind_rot.init(false, "is_bind_rot", "", &mBasisObj);
    is_bind_pos.init(false, "is_bind_pos", "", &mBasisObj);
    base_offset.init(sead::Vector3f::zero(), "base_offset", "", &mBasisObj);
    base_dir.init(2, "base_dir", "", &mBasisObj);
    up_dir.init(6, "up_dir", "", &mBasisObj);
    init_str32(awareness_target, 0x1033bce8u, "\xe4\xb8\x80\xe8\x88\xac\xe6\x95\xb5",
               "awareness_target", &mBasisObj);
    interest_lv1_radius.init(5.0f, "interest_lv1_radius", "", &mBasisObj);
    system_radius.init(0.0f, "system_radius", "", &mBasisObj);
    invalidate_wheather_ratio.init(false, "invalidate_wheather_ratio", "", &mBasisObj);

    sight_buffer_num.init(32, "sight_buffer_num", "", &mSightObj);
    sight_radius.init(15.0f, "sight_radius", "", &mSightObj);
    sight_angle.init(degToRad(60.0f), "sight_angle", "", &mSightObj);
    sight_height_max.init(4.0f, "sight_height_max", "", &mSightObj);
    sight_height_min.init(-2.0f, "sight_height_min", "", &mSightObj);
    sight_height_near_max.init(4.0f, "sight_height_near_max", "", &mSightObj);
    sight_height_near_min.init(-2.0f, "sight_height_near_min", "", &mSightObj);
    sight_alert_radius.init(0.0f, "sight_alert_radius", "", &mSightObj);
    sight_alert_angle.init(0.0f, "sight_alert_angle", "", &mSightObj);
    sight_alert_height_max.init(0.0f, "sight_alert_height_max", "", &mSightObj);
    sight_alert_height_min.init(0.0f, "sight_alert_height_min", "", &mSightObj);
    sight_alert_height_near_max.init(0.0f, "sight_alert_height_near_max", "", &mSightObj);
    sight_alert_height_near_min.init(0.0f, "sight_alert_height_near_min", "", &mSightObj);
    sight_ignore_grass_radius.init(2.0f, "sight_ignore_grass_radius", "", &mSightObj);
    sight_delay_time_max.init(0, "sight_delay_time_max", "", &mSightObj);
    sight_ray_check_range_max.init(-1.0f, "sight_ray_check_range_max", "", &mSightObj);
    init_str32(sight_base_node_name, 0x1033bae4u, "", "sight_base_node_name", &mSightObj);
    sight_far_use.init(false, "sight_far_use", "", &mSightObj);
    sight_radius_far.init(0.0f, "sight_radius_far", "", &mSightObj);
    sight_angle_far.init(degToRad(60.0f), "sight_angle_far", "", &mSightObj);

    hearing_buffer_num.init(32, "hearing_buffer_num", "", &mHearingObj);
    hearing_radius.init(15.0f, "hearing_radius", "", &mHearingObj);
    hearing_notice_level.init(1.0f, "hearing_notice_level", "", &mHearingObj);
    hearing_alert_level.init(0.4f, "hearing_alert_level", "", &mHearingObj);
    hearing_blind_angle.init(0.0f, "hearing_blind_angle", "", &mHearingObj);
    hearing_blind_margin_angle.init(0.0f, "hearing_blind_margin_angle", "", &mHearingObj);
    hearing_reduce_ratio.init(0.0f, "hearing_reduce_ratio", "", &mHearingObj);
    hearing_delay_time_max.init(0, "hearing_delay_time_max", "", &mHearingObj);
    init_str32(hearing_base_node_name, 0x1033bae4u, "", "hearing_base_node_name", &mHearingObj);

    sense_buffer_num.init(32, "sense_buffer_num", "", &mSenseObj);
    init_str32(sense_target, 0x1033badcu, "Enemy", "sense_target", &mSenseObj);
    sense_radius_offset.init(0.0f, "sense_radius_offset", "", &mSenseObj);
    sense_angle.init(3.14159274101f, "sense_angle", "", &mSenseObj);
    sense_delay_time_max.init(0, "sense_delay_time_max", "", &mSenseObj);
    init_str32(sense_base_node_name, 0x1033bae4u, "", "sense_base_node_name", &mSenseObj);

    worry_buffer_num.init(0, "worry_buffer_num", "", &mWorryObj);
    worry_radius.init(0.0f, "worry_radius", "", &mWorryObj);
    worry_delay_time_max.init(0, "worry_delay_time_max", "", &mWorryObj);
    init_str32(worry_base_node_name, 0x1033bae4u, "", "worry_base_node_name", &mWorryObj);

    if (data) {
        botw::GuestLocal<agl::utl::ResParameterArchive> archive;
        auto* arc_ret = botw::abi::call<agl::utl::ResParameterArchive*>(
            agl::utl::kResParameterArchiveCtor, archive.ptr(), data);
        botw::GuestLocal<agl::utl::ResParameterArchive> archive_copy;
        archive_copy->mData = arc_ret->mData;
        applyResParameterArchiveVirtual(*archive_copy);
    }

    return true;
}

BOTW_EXPORT(0x03934648, &Awareness::parse_);
BOTW_EXPORT(0x03935cf0, &destroyAwarenessSafeString);
BOTW_EXPORT(0x03935e98, &constructAwarenessSafeString);
BOTW_EXPORT(0x03935ee8, &destroyAwarenessSafeString);
BOTW_EXPORT(0x03935efc, &initAwarenessScalarParam<s32>);
BOTW_EXPORT(0x03935f60, &initAwarenessFixedStr32Param);
BOTW_EXPORT(0x03936058, &constructAwarenessFixedStr32);
BOTW_EXPORT(0x039361d0, &initAwarenessScalarParam<bool>);
BOTW_EXPORT(0x03936234, &initAwarenessScalarParam<f32>);
BOTW_EXPORT(0x03936298, &degToRad);

} // namespace ksys::res
