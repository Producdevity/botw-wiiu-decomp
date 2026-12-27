// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionExpandSensorSlowly.h"

#include <cmath>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"
#include "Game/Actor/Action/actionMath.h"

namespace uking::action {

namespace {

constexpr u32 kGetAtkGroupName = 0x02c1960cu;
constexpr u32 kGetAtkMgr = 0x02c199c0u;
constexpr u32 kSetAtkParam = 0x02c14f90u;
constexpr u32 kSetActorFlag2c1b4fc = 0x02c1b4fcu;
#if BOTW_GUEST_LAYOUT
constexpr u32 kGetStageName = 0x02c4fe90u;
#endif
constexpr u32 kFindSensor = 0x037a7f44u;
constexpr u32 kSensorCheck3485c18 = 0x03485c18u;
constexpr u32 kSensorBind3486cd4 = 0x03486cd4u;
constexpr u32 kPhysCheck348609c = 0x0348609cu;
constexpr u32 kPhysGetMtx3488a30 = 0x03488a30u;
constexpr u32 kGetActorMtx = 0x037985e0u;
constexpr u32 kGetSensorRadius = 0x03491480u;
constexpr u32 kApplySubResPos = 0x0362ab0cu;
constexpr u32 kApplySubResRadius = 0x0362abc0u;
constexpr u32 kApplySubResLength = 0x0362ac60u;
constexpr u32 kVec3Length = 0x03c6fcf0u;
constexpr u32 kMtx34Invert = 0x03c6ff74u;
constexpr u32 kMtx34MulVec3 = 0x03c6fe08u;
constexpr u32 kRaycastWorldLayerB = 0x02b677bcu;
constexpr u32 kActionHelperEnter = 0x020793d8u;
constexpr u32 kActionHelperLeave = 0x0207971cu;
constexpr u32 kActionHelperUpdate = 0x020797d8u;
constexpr u32 kActionHelperApplyScale = 0x02079894u;

constexpr u32 kSensorRttiInitFlag = 0x10486ce0u;
constexpr u32 kSensorRttiType = 0x10486cdcu;
constexpr u32 kEmptyStrAddr = 0x1000d83cu;
constexpr u32 kAtkBodyStrAddr = 0x1000d870u;
constexpr u32 kAtkBodyCalcStrAddr = 0x1000d890u;
#if BOTW_GUEST_LAYOUT
constexpr u32 kDungeon132StrAddr = 0x1000d898u;
constexpr u32 kSafeStringVtable = 0x10263910u;
constexpr u32 kNullCharAddr = 0x10263a00u;
#endif
constexpr u32 kAtkAttrTableAddr = 0x1000d878u;

inline void ensureSensorRtti() {
    if (detail::readGlobal<u32>(kSensorRttiInitFlag) == 0u) {
        detail::writeGlobal<u32>(kSensorRttiInitFlag, 1u);
        detail::writeGlobal<u32>(kSensorRttiType, kEmptyStrAddr);
    }
}

inline void copyVec3Words(void* dst, const void* src) {
    detail::writeField<u32>(dst, 0x0, detail::readField<u32>(src, 0x0));
    detail::writeField<u32>(dst, 0x4, detail::readField<u32>(src, 0x4));
    detail::writeField<u32>(dst, 0x8, detail::readField<u32>(src, 0x8));
}

inline void readVec3(const void* src, f32& x, f32& y, f32& z) {
    x = detail::readField<f32>(src, 0x0);
    y = detail::readField<f32>(src, 0x4);
    z = detail::readField<f32>(src, 0x8);
}

inline void writeVec3(void* dst, f32 x, f32 y, f32 z) {
    detail::writeField<f32>(dst, 0x0, x);
    detail::writeField<f32>(dst, 0x4, y);
    detail::writeField<f32>(dst, 0x8, z);
}

inline void scaleNormalizedAxis(f32& x, f32& y, f32& z, f32 scale) {
    const f32 len_sq = std::fmaf(z, z, std::fmaf(x, x, y * y));
    if (len_sq > 0.0f) {
        const f32 inv = detail::invSqrt(len_sq);
        x *= inv;
        y *= inv;
        z *= inv;
    }
    x *= scale;
    y *= scale;
    z *= scale;
}

#if BOTW_GUEST_LAYOUT
inline bool isStageDungeon132() {
    botw::GuestLocal<detail::LocalStorage<0x8u>> dungeon_name{};
    detail::writeField<u32>(dungeon_name.ptr(), 0x0, kDungeon132StrAddr);
    detail::writeField<u32>(dungeon_name.ptr(), 0x4, kSafeStringVtable);

    void* cur_map = botw::abi::call<void*>(kGetStageName);
    detail::vcallAt<void>(cur_map, 0x04, 0x1c);
    detail::vcallAt<void>(cur_map, 0x04, 0x1c);
    const u32 a_addr = detail::readField<u32>(cur_map, 0x0);
    detail::vcallAt<void>(dungeon_name.ptr(), 0x04, 0x1c);
    const u32 b_addr = detail::readField<u32>(dungeon_name.ptr(), 0x0);
    if (a_addr == b_addr)
        return true;

    const u8 term = detail::readGlobal<u8>(kNullCharAddr);
    for (u32 i = 0; i < 0x80001u; ++i) {
        const u8 ca = detail::readGuest<u8>(a_addr + i);
        const u8 cb = detail::readGuest<u8>(b_addr + i);
        if (ca != cb)
            return false;
        if (ca == term)
            return true;
    }
    return false;
}
#endif

inline u32 readAtkEntryField(const void* param_sub, s32 field_offset) {
    const u32 count = detail::readField<u32>(param_sub, 0x240);
    void* buf = detail::readPtr(param_sub, 0x244);
    if (count > 8u)
        buf = detail::addOffset(buf, 0x20);
    return detail::readField<u32>(detail::readPtr(buf, 0x0), field_offset);
}

} // namespace

bool ExpandSensorSlowly::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10486f18u, 0x10486f14u, 0x1000d81cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1000d80cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1000d7fcu>>(type);
}

void ExpandSensorSlowly::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    void* actor = detail::ptrOf(mActor);
    void* group_key = botw::abi::call<void*>(kGetAtkGroupName);
    detail::vcallAt<void>(group_key, 0x04, 0x1c);
    void* sensor = botw::abi::call<void*>(kFindSensor, actor, detail::readPtr(group_key, 0x0),
                                          detail::globalPtr(kAtkBodyStrAddr));
    if (sensor != nullptr) {
        if (botw::abi::call<u32>(kSensorCheck3485c18, sensor) == 0u) {
            botw::abi::call<void>(kSensorBind3486cd4, sensor, detail::addOffset(actor, 0x1f8), 1u);
        }

        const u32 atk_type = detail::readField<u32>(detail::ptrOf(mAtkType_s), 0x0);
        const u32 atk_attr_idx = detail::readField<u32>(detail::ptrOf(mAtkAttrType_s), 0x0);
        u32 atk_type_mask = 0x1f01fu;
        if (atk_type < 1u) {
            atk_type_mask = 0x800u;
        } else if (atk_type == 1u) {
            atk_type_mask = 0x1u;
        }
        u32 atk_attr = 1u;
        if (atk_attr_idx <= 2u) {
            atk_attr = detail::readGlobal<u8>(kAtkAttrTableAddr + atk_attr_idx);
        }
        atk_attr |= 0x48u;

        void* atk_mgr = botw::abi::call<void*>(kGetAtkMgr, actor);
        void* param_holder = detail::readPtr(actor, 0x39c);
        void* param_sub = detail::readPtr(param_holder, 0x78);
        const u32 val2c = readAtkEntryField(param_sub, 0x2c);
        const u32 val4c = readAtkEntryField(param_sub, 0x4c);
        const u32 val6c = readAtkEntryField(param_sub, 0x6c);
        botw::abi::call<void>(kSetAtkParam, atk_mgr, atk_type_mask, atk_attr, val2c, val4c, val6c,
                              0u, 0xffffffffu, 0u, 1u, 0xffffffffu,
                              detail::readGlobal<f32>(0x1000d86cu));

        ensureSensorRtti();
        if (detail::vcallAt<u32>(sensor, 0x0c, 0x14, detail::globalPtr(kSensorRttiType)) != 0u) {
            botw::GuestLocal<sead::Vector3f> diff{};
            writeVec3(diff.ptr(),
                      detail::readField<f32>(this, 0x84) - detail::readField<f32>(this, 0x78),
                      detail::readField<f32>(this, 0x88) - detail::readField<f32>(this, 0x7c),
                      detail::readField<f32>(this, 0x8c) - detail::readField<f32>(this, 0x80));
            const f32 len = botw::abi::call<f32>(kVec3Length, diff.ptr());
            detail::writeField<f32>(this, 0x9c, len);

            botw::GuestLocal<detail::LocalStorage<0x30u>> mtx{};
            botw::abi::call<void>(kGetActorMtx, actor, mtx.ptr());
            botw::abi::call<void>(kApplySubResPos, detail::fieldPtr(this, 0x24), mtx.ptr());
            const f32 radius = botw::abi::call<f32>(kGetSensorRadius, sensor);
            botw::abi::call<void>(kApplySubResRadius, detail::fieldPtr(this, 0x24), radius);
            botw::abi::call<void>(kApplySubResLength, detail::fieldPtr(this, 0x24),
                                  detail::readField<f32>(this, 0x9c));
        }
        botw::abi::call<void>(kActionHelperEnter, this);
    }

    const f32 one = detail::readGlobal<f32>(0x1000d84cu);
    detail::writeField<f32>(this, 0xa4, one);
    detail::writeField<f32>(this, 0xa0, one);
    botw::abi::call<void>(kSetActorFlag2c1b4fc, actor, 1u);
    mFlags.set(Flag_Changeable);
}

void ExpandSensorSlowly::calc_() {
    void* actor = detail::ptrOf(mActor);
    void* phys = detail::readPtr(actor, 0xf4);
    botw::GuestLocal<detail::LocalStorage<0x30u>> mtx{};
    botw::GuestLocal<detail::LocalStorage<0x30u>> inv_mtx{};
    if (phys != nullptr && botw::abi::call<u32>(kPhysCheck348609c, phys) == 0u) {
        botw::abi::call<void>(kPhysGetMtx3488a30, phys, mtx.ptr());
    } else {
        botw::abi::call<void>(kGetActorMtx, actor, mtx.ptr());
    }
    botw::abi::call<void>(kMtx34Invert, mtx.ptr(), inv_mtx.ptr());

    const f32 zero = detail::readGlobal<f32>(0x1000d86cu);
    const f32 col3_x = detail::readField<f32>(mtx.ptr(), 0x0c);
    const f32 col3_y = detail::readField<f32>(mtx.ptr(), 0x1c);
    const f32 col3_z = detail::readField<f32>(mtx.ptr(), 0x2c);

    botw::GuestLocal<sead::Vector3f> offset_vec{};
    writeVec3(offset_vec.ptr(), zero, detail::readGlobal<f32>(0x1000d884u), zero);
    botw::abi::call<void>(kMtx34MulVec3, mtx.ptr(), offset_vec.ptr(), offset_vec.ptr());
    const f32 origin_x = col3_x + detail::readField<f32>(offset_vec.ptr(), 0x0);
    const f32 origin_y = col3_y + detail::readField<f32>(offset_vec.ptr(), 0x4);
    const f32 origin_z = col3_z + detail::readField<f32>(offset_vec.ptr(), 0x8);

    void* group_key = botw::abi::call<void*>(kGetAtkGroupName);
    detail::vcallAt<void>(group_key, 0x04, 0x1c);
    void* sensor = botw::abi::call<void*>(kFindSensor, actor, detail::readPtr(group_key, 0x0),
                                          detail::globalPtr(kAtkBodyCalcStrAddr));
    ensureSensorRtti();
    if (sensor == nullptr ||
        detail::vcallAt<u32>(sensor, 0x0c, 0x14, detail::globalPtr(kSensorRttiType)) == 0u) {
        return;
    }

    const f32 radius = botw::abi::call<f32>(kGetSensorRadius, sensor);
    botw::GuestLocal<sead::Vector3f> p0{};
    botw::GuestLocal<sead::Vector3f> p1{};
    copyVec3Words(p0.ptr(), detail::fieldPtr(this, 0x78));
    detail::writeField<u32>(p1.ptr(), 0x0, detail::readField<u32>(this, 0x84));
    detail::writeField<f32>(p1.ptr(), 0x4, detail::readField<f32>(this, 0x88) + radius);
    detail::writeField<u32>(p1.ptr(), 0x8, detail::readField<u32>(this, 0x8c));
    botw::abi::call<void>(kMtx34MulVec3, mtx.ptr(), p0.ptr(), p0.ptr());
    botw::abi::call<void>(kMtx34MulVec3, mtx.ptr(), p1.ptr(), p1.ptr());

    botw::GuestLocal<sead::Vector3f> ray_start{};
    botw::GuestLocal<sead::Vector3f> ray_end{};
    writeVec3(ray_start.ptr(), origin_x + detail::readField<f32>(p0.ptr(), 0x0),
              origin_y + detail::readField<f32>(p0.ptr(), 0x4),
              origin_z + detail::readField<f32>(p0.ptr(), 0x8));
    writeVec3(ray_end.ptr(), origin_x + detail::readField<f32>(p1.ptr(), 0x0),
              origin_y + detail::readField<f32>(p1.ptr(), 0x4),
              origin_z + detail::readField<f32>(p1.ptr(), 0x8));

    botw::GuestLocal<sead::Vector3f> hit_pos{};
    bool hit = false;
#if BOTW_GUEST_LAYOUT
    const bool dungeon132 = isStageDungeon132();
#else
    const bool dungeon132 = false;
#endif
    if (dungeon132) {
        const f32 half_rad = radius * detail::readGlobal<f32>(0x1000d858u);
        f32 ax0_x = detail::readField<f32>(mtx.ptr(), 0x00);
        f32 ax0_y = detail::readField<f32>(mtx.ptr(), 0x10);
        f32 ax0_z = detail::readField<f32>(mtx.ptr(), 0x20);
        scaleNormalizedAxis(ax0_x, ax0_y, ax0_z, half_rad);

        f32 ax2_x = detail::readField<f32>(mtx.ptr(), 0x08);
        f32 ax2_y = detail::readField<f32>(mtx.ptr(), 0x18);
        f32 ax2_z = detail::readField<f32>(mtx.ptr(), 0x28);
        scaleNormalizedAxis(ax2_x, ax2_y, ax2_z, half_rad);

        botw::GuestLocal<sead::Vector3f> probe_start{};
        botw::GuestLocal<sead::Vector3f> probe_end{};
        for (s32 i = 0; i < 4; ++i) {
            copyVec3Words(probe_start.ptr(), ray_start.ptr());
            copyVec3Words(probe_end.ptr(), ray_end.ptr());
            f32 ox = zero;
            f32 oy = zero;
            f32 oz = zero;
            if (i == 0) {
                ox = ax0_x;
                oy = ax0_y;
                oz = ax0_z;
            } else if (i == 1) {
                ox = ax2_x;
                oy = ax2_y;
                oz = ax2_z;
            } else if (i == 2) {
                ox = -ax0_x;
                oy = -ax0_y;
                oz = -ax0_z;
            } else {
                ox = -ax2_x;
                oy = -ax2_y;
                oz = -ax2_z;
            }
            f32 sx = 0.0f;
            f32 sy = 0.0f;
            f32 sz = 0.0f;
            f32 ex = 0.0f;
            f32 ey = 0.0f;
            f32 ez = 0.0f;
            readVec3(probe_start.ptr(), sx, sy, sz);
            readVec3(probe_end.ptr(), ex, ey, ez);
            writeVec3(probe_start.ptr(), sx + ox, sy + oy, sz + oz);
            writeVec3(probe_end.ptr(), ex + ox, ey + oy, ez + oz);
            if (botw::abi::call<u32>(kRaycastWorldLayerB, probe_start.ptr(), probe_end.ptr(), 0u,
                                     hit_pos.ptr(), 0u, 0u, zero) != 0u) {
                f32 psx = 0.0f;
                f32 psy = 0.0f;
                f32 psz = 0.0f;
                f32 pex = 0.0f;
                f32 pey = 0.0f;
                f32 pez = 0.0f;
                f32 hx = 0.0f;
                f32 hy = 0.0f;
                f32 hz = 0.0f;
                readVec3(probe_start.ptr(), psx, psy, psz);
                readVec3(probe_end.ptr(), pex, pey, pez);
                readVec3(hit_pos.ptr(), hx, hy, hz);
                botw::GuestLocal<sead::Vector3f> hit_diff{};
                botw::GuestLocal<sead::Vector3f> full_diff{};
                writeVec3(hit_diff.ptr(), hx - psx, hy - psy, hz - psz);
                writeVec3(full_diff.ptr(), pex - psx, pey - psy, pez - psz);
                const f32 hit_len = botw::abi::call<f32>(kVec3Length, hit_diff.ptr());
                const f32 full_len = botw::abi::call<f32>(kVec3Length, full_diff.ptr());
                const f32 t = hit_len / full_len;
                f32 rsx = 0.0f;
                f32 rsy = 0.0f;
                f32 rsz = 0.0f;
                f32 rex = 0.0f;
                f32 rey = 0.0f;
                f32 rez = 0.0f;
                readVec3(ray_start.ptr(), rsx, rsy, rsz);
                readVec3(ray_end.ptr(), rex, rey, rez);
                writeVec3(hit_pos.ptr(), std::fmaf(rex - rsx, t, rsx), std::fmaf(rey - rsy, t, rsy),
                          std::fmaf(rez - rsz, t, rsz));
                botw::abi::call<void>(kMtx34MulVec3, inv_mtx.ptr(), ray_start.ptr(),
                                      ray_start.ptr());
                hit = true;
                break;
            }
        }
    } else if (botw::abi::call<u32>(kRaycastWorldLayerB, ray_start.ptr(), ray_end.ptr(), 0u,
                                    hit_pos.ptr(), 0u, 0u, zero) != 0u) {
        botw::abi::call<void>(kMtx34MulVec3, inv_mtx.ptr(), ray_start.ptr(), ray_start.ptr());
        hit = true;
    }

    if (hit) {
        botw::abi::call<void>(kMtx34MulVec3, inv_mtx.ptr(), hit_pos.ptr(), hit_pos.ptr());
        botw::abi::call<void>(kMtx34MulVec3, inv_mtx.ptr(), ray_end.ptr(), ray_end.ptr());
        const f32 rs_y = detail::readField<f32>(ray_start.ptr(), 0x4);
        const f32 ratio = (detail::readField<f32>(hit_pos.ptr(), 0x4) - rs_y) /
                          (detail::readField<f32>(ray_end.ptr(), 0x4) - rs_y);
        const f32 cur_len = detail::readField<f32>(this, 0x9c) * ratio;
        detail::writeField<f32>(this, 0xa0, ratio);
        botw::abi::call<void>(kApplySubResPos, detail::fieldPtr(this, 0x24), mtx.ptr());
        botw::abi::call<void>(kApplySubResRadius, detail::fieldPtr(this, 0x24), radius);
        botw::abi::call<void>(kApplySubResLength, detail::fieldPtr(this, 0x24), cur_len);
        const f32 off_len = detail::readField<f32>(detail::ptrOf(mOffLength_s), 0x0);
        if (!(cur_len > off_len)) {
            botw::abi::call<void>(kActionHelperLeave, this);
        } else {
            const f32 on_len = detail::readField<f32>(detail::ptrOf(mOnLength_s), 0x0);
            if (!(cur_len < on_len)) {
                botw::abi::call<void>(kActionHelperEnter, this);
            }
        }
    } else {
        detail::writeField<f32>(this, 0xa0, detail::readGlobal<f32>(0x1000d84cu));
        botw::abi::call<void>(kApplySubResPos, detail::fieldPtr(this, 0x24), mtx.ptr());
        botw::abi::call<void>(kApplySubResRadius, detail::fieldPtr(this, 0x24), radius);
        botw::abi::call<void>(kApplySubResLength, detail::fieldPtr(this, 0x24),
                              detail::readField<f32>(this, 0x9c));
        botw::abi::call<void>(kActionHelperEnter, this);
    }

    botw::abi::call<void>(kActionHelperUpdate, this, sensor);
    botw::abi::call<void>(kActionHelperApplyScale, this);
}

void ExpandSensorSlowly::leave_() { botw::abi::tail_call<void>(kActionHelperLeave, this); }

void ExpandSensorSlowly::loadParams_() {
    getStaticParam(&mAtkAttrType_s, "AtkAttrType");
    getStaticParam(&mAtkType_s, "AtkType");
    getStaticParam(&mOffLength_s, "OffLength");
    getStaticParam(&mOnLength_s, "OnLength");
    getStaticParam(&mAtExpandStep_s, "AtExpandStep");
}

BOTW_EXPORT(0x0207a5c8, &ExpandSensorSlowly::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x020794a0, &ExpandSensorSlowly::enter_);
BOTW_EXPORT(0x02079984, &ExpandSensorSlowly::calc_);
BOTW_EXPORT(0x0207a3dc, &ExpandSensorSlowly::leave_);
BOTW_EXPORT(0x0207a3e0, &ExpandSensorSlowly::loadParams_);

} // namespace uking::action
