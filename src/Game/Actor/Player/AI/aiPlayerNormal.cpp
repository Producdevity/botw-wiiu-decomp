// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/AI/aiPlayerNormal.h"

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

#include <array>
#include <bit>
#include <cmath>
#include <cstring>
#include <type_traits>
#include <utility>

namespace uking::ai {

namespace {

#if BOTW_GUEST_LAYOUT
constexpr u32 kNullCharAddr = 0x10263a00u;
constexpr u32 kBlockMove = 0x04004fd0u;

void initVec3(void* base, u32 offset, f32 x, f32 y, f32 z) {
    fieldAt<be<f32>>(base, offset) = x;
    fieldAt<be<f32>>(base, offset + 4u) = y;
    fieldAt<be<f32>>(base, offset + 8u) = z;
}

void initSub20(void* base, u32 offset, u32 vtable) {
    fieldAt<be<u32>>(base, offset) = 0u;
    fieldAt<be<u32>>(base, offset + 4u) = 0u;
    fieldAt<be<u32>>(base, offset + 8u) = 0u;
    fieldAt<be<u32>>(base, offset + 12u) = 0u;
    fieldAt<be<u32>>(base, offset + 16u) = vtable;
}
#endif

template <typename R, typename... Args>
R vcallOff(const void* obj, u32 vptr_off, u32 fn_off, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    const u32 vtbl = fieldAt<be<u32>>(obj, vptr_off);
    const u32 fn = *botw::guest_to_host<be<u32>>(vtbl + fn_off);
    return botw::abi::call<R>(fn, obj, std::forward<Args>(args)...);
#else
    (void)obj;
    (void)vptr_off;
    (void)fn_off;
    ((void)args, ...);
    if constexpr (!std::is_void_v<R>)
        return R{};
#endif
}

u32 readGuestBits(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u32>(*botw::guest_to_host<const be<u32>>(addr));
#else
    (void)addr;
    return 0u;
#endif
}

u8* readGuestPtr(u32 addr) {
#if BOTW_GUEST_LAYOUT
    const u32 raw = readGuestBits(addr);
    return raw ? botw::guest_to_host<u8>(raw) : nullptr;
#else
    (void)addr;
    return nullptr;
#endif
}

const char* guestCStr(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return botw::guest_to_host<const char>(addr);
#else
    (void)addr;
    return "";
#endif
}

bool safeStringEqual(const sead::SafeString& lhs, const sead::SafeString& rhs) {
#if BOTW_GUEST_LAYOUT
    lhs.callAssureTermination();
    lhs.callAssureTermination();
    const u32 lhs_raw = lhs.mStringTop.raw();
    rhs.callAssureTermination();
    const u32 rhs_raw = rhs.mStringTop.raw();
    if (lhs_raw == rhs_raw)
        return true;
    const u8 nul = *botw::guest_to_host<const u8>(kNullCharAddr);
    const auto* a = botw::guest_to_host<const u8>(lhs.mStringTop.raw());
    const auto* b = botw::guest_to_host<const u8>(rhs_raw);
    for (s32 i = 0; i <= sead::SafeString::kMaxLength; ++i) {
        if (a[i] != b[i])
            return false;
        if (a[i] == nul)
            return true;
    }
    return false;
#else
    return lhs.isEqual(rhs);
#endif
}

void copySafeString(sead::BufferedSafeString& dst, const sead::SafeString& src) {
#if BOTW_GUEST_LAYOUT
    const u32 dst_addr = dst.mStringTop.raw();
    src.callAssureTermination();
    const u32 src_addr = src.mStringTop.raw();
    if (dst_addr == src_addr)
        return;
    src.callAssureTermination();
    const u8 nul = *botw::guest_to_host<const u8>(kNullCharAddr);
    const auto* scan = botw::guest_to_host<const u8>(src_addr);
    s32 len = 0;
    if (*scan != nul) {
        while (true) {
            ++len;
            if (len > sead::SafeString::kMaxLength) {
                len = 0;
                break;
            }
            ++scan;
            if (*scan == nul)
                break;
        }
    }
    const s32 buf_size = static_cast<s32>(dst.mBufferSize);
    if (len >= buf_size)
        len = static_cast<s32>(static_cast<u32>(buf_size) - 1u);
    botw::abi::call<void>(kBlockMove, dst_addr, src_addr, static_cast<u32>(len), 0u);
    *botw::guest_to_host<u8>(dst_addr + static_cast<u32>(len)) = nul;
#else
    dst.assignCopy(src);
#endif
}

void setBitsU32(void* base, u32 offset, u32 clear_mask, u32 set_mask) {
    const u32 val = static_cast<u32>(fieldAt<be<u32>>(base, offset));
    fieldAt<be<u32>>(base, offset) = (val & ~clear_mask) | set_mask;
}

using HorseActorNode = sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x101e12e8u>;
using RideSub414Node = sead::RuntimeTypeInfo::TypeNode<0x10487000u, 0x10487e94u, 0x101e1338u>;

u8* findRiddenHorseActor(u8* player_actor) {
    auto* sub = vcallOff<be<u32>*>(player_actor, 0xe8u, 0x414u);
    u8* found = botw::abi::call<u8*>(0x0378de50u, sub + 2, 0u, static_cast<u32>(*sub));
    return dynamicCast<HorseActorNode>(found, 0xe8u);
}

[[maybe_unused]] bool playerRideHorse_isFinished(ksys::act::ai::Ai* self) {
    u8* child = vcallOff<u8*>(self, 0x0cu, 0xd4u);
    if (vcallOff<s32>(child, 0x0cu, 0x2cu) != 0 || vcallOff<s32>(child, 0x0cu, 0x24u) != 0) {
        botw::GuestLocal<sead::SafeString> wait_key(
            rodataStr<0x101e1610u>("\xe3\x82\xa4\xe3\x83\x99\xe3\x83\xb3\xe3\x83\x88"
                                   "\xe9\x96\x8b\xe5\xa7\x8b\xe5\xbe\x85\xe3\x81\xa1"));
        if (botw::abi::call<u32>(kAiIsCurrentChild, self, wait_key.ptr()) != 1u)
            return true;
    }

    u8* actor = reinterpret_cast<u8*>(rawPtr(self->mActor));
    u8* horse = findRiddenHorseActor(actor);
    if (!horse)
        return false;

    u8* sub = vcallOff<u8*>(horse, 0xe8u, 0x41cu);
    if (!sub)
        return false;
    if (((static_cast<u32>(fieldAt<be<u32>>(sub, 0x100u)) >> 10) & 1u) == 0u)
        return false;
    if (botw::abi::call<s32>(0x0331e3d0u, sub + 0x100u) != 8)
        return false;

    u8* as_ctrl = rawPtr(fieldAt<gptr<u8>>(actor, 0x394u));
    auto* cur_as = botw::abi::call<sead::SafeString*>(0x0370e458u, as_ctrl, 1u, 1u);
    botw::GuestLocal<sead::SafeString> finish_key(rodataStr<0x101e162cu>("CutRodeoFinish"));
    if (safeStringEqual(*cur_as, *finish_key.ptr())) {
        return botw::abi::call<s32>(0x0370e3bcu, rawPtr(fieldAt<gptr<u8>>(actor, 0x394u)), 1u,
                                    1u) != 0;
    }

    const s32 cut_num = botw::abi::call<s32>(0x02b3ca30u, horse);
    const s32 target_cut_num = static_cast<s32>(*rawPtr(fieldAt<gptr<const be<s32>>>(self, 0x20u)));
    return cut_num >= target_cut_num;
}

[[maybe_unused]] bool playerRideHorse_isFailed(ksys::act::ai::Ai* self) {
    u8* actor = reinterpret_cast<u8*>(rawPtr(self->mActor));
    u8* horse = findRiddenHorseActor(actor);
    if (!horse) {
        return !aiIsCurrentChildRaw(self,
                                    rodataStr<0x101e164cu>("\xe9\x99\x8d\xe3\x82\x8a\xe3\x82\x8b"));
    }

    u8* sub41c = vcallOff<u8*>(horse, 0xe8u, 0x41cu);
    if (sub41c && ((static_cast<u32>(fieldAt<be<u32>>(sub41c, 0x100u)) >> 10) & 1u) != 0u)
        return false;

    bool check_moto = true;
    if (!aiIsCurrentChildRaw(
            self, rodataStr<0x101e1658u>("\xe3\x82\xa4\xe3\x83\x99\xe3\x83\xb3\xe3\x83\x88"
                                         "\xe9\x96\x8b\xe5\xa7\x8b\xe5\xbe\x85\xe3\x81\xa1"))) {
        if (!aiIsCurrentChildRaw(self, rodataStr<0x101e1644u>("\xe9\xa8\x8e\xe4\xb9\x97")) ||
            vcallOff<s32>(vcallOff<u8*>(self, 0x0cu, 0xd4u), 0x0cu, 0x34u) != 0) {
            check_moto = false;
        }
    }

    if (check_moto) {
        if (u8* mgr = readGuestPtr(0x104637c0u)) {
            if (fieldAt<u8>(mgr, 0xffu) != 0u &&
                botw::abi::call<s32>(0x02a32e08u, mgr, actor) != 0) {
                return true;
            }
        }
    }

    u8* sub414 = vcallOff<u8*>(actor, 0xe8u, 0x414u);
    if (u8* ride_sub = dynamicCast<RideSub414Node>(sub414, 0x1cu)) {
        if (botw::abi::call<s32>(0x02d47078u, ride_sub) != 0)
            return true;
    }

    u8* sub844 = vcallOff<u8*>(actor, 0xe8u, 0x844u);
    if (!sub844)
        return false;

    if (sub41c && ((static_cast<u32>(fieldAt<be<u32>>(sub41c, 0x00u)) >> 2) & 1u) != 0u)
        return false;

    if (!botw::abi::call<u8*>(0x037966a8u, horse))
        return false;
    u8* rb_a = botw::abi::call<u8*>(0x037966a8u, horse);
    if (botw::abi::call<u32>(0x0344c5c4u, rb_a) == 0u)
        return false;

    u8* rb_b = botw::abi::call<u8*>(0x037966a8u, horse);
    const u32 rb_id = botw::abi::call<u32>(0x0344c5c4u, rb_b);
    botw::GuestLocal<sead::Vector3f> pos;
    botw::abi::call<void>(0x0335b8fcu, sub844, pos.ptr(), rb_id, 1.0f);

    botw::GuestLocal<sead::Vector3f> offset;
    u8* rb_c = botw::abi::call<u8*>(0x037966a8u, horse);
    if (botw::abi::call<s32>(0x0344ed2cu, rb_c, offset.ptr(), 0u) != 0) {
        u8* rb_d = botw::abi::call<u8*>(0x037966a8u, horse);
        const u32 rb_id2 = botw::abi::call<u32>(0x0344c5c4u, rb_d);
        botw::GuestLocal<std::array<be<f32>, 4>> quat;
        botw::abi::call<void>(0x03489670u, quat.ptr(), rb_id2);

        const f32 qx = static_cast<f32>((*quat)[0]);
        const f32 qy = static_cast<f32>((*quat)[1]);
        const f32 qz = static_cast<f32>((*quat)[2]);
        const f32 qw = static_cast<f32>((*quat)[3]);
        const f32 vx = static_cast<f32>(offset->x);
        const f32 vy = static_cast<f32>(offset->y);
        const f32 vz = static_cast<f32>(offset->z);

        const f32 qx_vx = qx * vx;
        const f32 qz_vy = qz * vy;
        const f32 qx_vz = qx * vz;
        const f32 qy_vx = qy * vx;
        const f32 tw = std::fmaf(-qz, vz, std::fmaf(-qy, vy, -qx_vx));
        const f32 tx = std::fmaf(qw, vx, std::fmaf(qy, vz, -qz_vy));
        const f32 ty = std::fmaf(qw, vy, std::fmaf(qz, vx, -qx_vz));
        const f32 tz = std::fmaf(qw, vz, std::fmaf(qx, vy, -qy_vx));

        const f32 out_x = std::fmaf(-tw, qx, std::fmaf(tz, qy, std::fmaf(tx, qw, -(ty * qz))));
        const f32 out_y = std::fmaf(-tw, qy, std::fmaf(-tz, qx, std::fmaf(tx, qz, ty * qw)));
        const f32 out_z = std::fmaf(-tw, qz, std::fmaf(tz, qw, std::fmaf(ty, qx, -(tx * qy))));

        pos->x = static_cast<f32>(pos->x) + out_x;
        pos->y = static_cast<f32>(pos->y) + out_y;
        pos->z = static_cast<f32>(pos->z) + out_z;
    }

    const u32 arg_18 = static_cast<u32>(fieldAt<be<u32>>(sub844, 0x18u));
    return botw::abi::call<s32>(0x0335b9f0u, sub844, pos.ptr(), 0u, arg_18, 0.5f) == 1;
}

[[maybe_unused]] bool playerRideHorse_isChangeable(ksys::act::ai::Ai* self) {
    u8* child = vcallOff<u8*>(self, 0x0cu, 0xd4u);
    if (vcallOff<s32>(child, 0x0cu, 0x34u) == 0)
        return false;

    u8* actor = reinterpret_cast<u8*>(rawPtr(self->mActor));
    u8* horse = findRiddenHorseActor(actor);
    if (!horse)
        return true;

    u8* sub = vcallOff<u8*>(horse, 0xe8u, 0x41cu);
    if (!sub)
        return true;
    if (((static_cast<u32>(fieldAt<be<u32>>(sub, 0x100u)) >> 10) & 1u) == 0u)
        return true;
    if (botw::abi::call<s32>(0x0331e3d0u, sub + 0x100u) != 8)
        return true;

    u8* as_ctrl = rawPtr(fieldAt<gptr<u8>>(actor, 0x394u));
    auto* cur_as = botw::abi::call<sead::SafeString*>(0x0370e458u, as_ctrl, 1u, 1u);
    botw::GuestLocal<sead::SafeString> rush_key(rodataStr<0x101e1674u>("CutRodeoRush"));
    if (cur_as->isEqual(*rush_key.ptr()))
        return false;

    auto* cur_as2 = botw::abi::call<sead::SafeString*>(
        0x0370e458u, rawPtr(fieldAt<gptr<u8>>(actor, 0x394u)), 1u, 1u);
    botw::GuestLocal<sead::SafeString> finish_key(rodataStr<0x101e1684u>("CutRodeoFinish"));
    return !cur_as2->isEqual(*finish_key.ptr());
}

[[maybe_unused]] void playerRideHorse_enter(ksys::act::ai::Ai* self,
                                            ksys::act::ai::InlineParamPack* params) {
    (void)params;
    fieldAt<u8>(self, 0x71u) = 0u;
    u8* actor = reinterpret_cast<u8*>(rawPtr(self->mActor));
    botw::abi::call<void>(0x02d35aa0u, actor);

    actor = reinterpret_cast<u8*>(rawPtr(self->mActor));
    botw::abi::call<void>(0x04004fd8u, actor + 0x8dcu, 0u, 0x10u);
    setBitsU32(rawPtr(self->mActor), 0x8e4u, 0u, 0x10u);
    setBitsU32(rawPtr(self->mActor), 0x8e0u, 0u, 0x200u);
    setBitsU32(rawPtr(self->mActor), 0x8dcu, 0u, 0x100000u);
    setBitsU32(rawPtr(self->mActor), 0x8e4u, 0u, 0x80000000u);

    if (botw::abi::call<s32>(0x02d33884u, rawPtr(self->mActor)) != 0) {
        setBitsU32(rawPtr(self->mActor), 0x8e8u, 0u, 0x80u);
        fieldAt<u8>(self, 0x71u) = 1u;
    }

    setBitsU32(rawPtr(self->mActor), 0x840u, 1u, 0u);
    botw::abi::call<void>(0x02d97c40u, rawPtr(self->mActor), 0u, 0u);
    botw::abi::call<void>(0x03713120u, rawPtr(fieldAt<gptr<u8>>(rawPtr(self->mActor), 0x394u)),
                          0x42u, 0x1bu, 0u, 0u);

    botw::GuestLocal<std::array<u8, 0x0c>> actor_ref{};
#if BOTW_GUEST_LAYOUT
    u8* link = readGuestPtr(0x10463f38u) + 0x40u;
    if (static_cast<s32>(fieldAt<be<s32>>(link, 0x4u)) == -1) {
        botw::abi::call<void>(0x031f9dc0u, actor_ref.ptr()->data(), nullptr);
    } else {
        u8* lock = botw::abi::call<u8*>(0x0378d87cu, rawPtr(fieldAt<gptr<u8>>(link, 0x0u)));
        u8* target = botw::abi::call<u8*>(0x0378d8dcu, rawPtr(fieldAt<gptr<u8>>(link, 0x0u)),
                                          static_cast<s32>(fieldAt<be<s32>>(link, 0x4u)),
                                          static_cast<u32>(fieldAt<u8>(link, 0x8u)));
        if (target) {
            target = dynamicCast<HorseActorNode>(target, 0xe8u);
            botw::abi::call<void>(0x031f9dc0u, actor_ref.ptr()->data(), target);
        }
        if (lock)
            botw::abi::call<void>(0x030bb69cu, lock);
    }
#endif

    const u32 horse_type = botw::abi::call<u32>(0x030e7e5cu, actor_ref.ptr()->data());
    u8* as_ctrl = rawPtr(fieldAt<gptr<u8>>(rawPtr(self->mActor), 0x394u));
#if BOTW_GUEST_LAYOUT
    auto& table_guard = botw::global_at<be<u32>, 0x104862e4u>();
    auto& table_ptr = botw::global_at<be<u32>, 0x10491270u>();
    if (static_cast<u32>(table_guard) == 0u) {
        table_ptr = 0u;
        table_guard = 1u;
    }
    if (horse_type < 12u) {
        if (static_cast<u32>(table_ptr) == 0u) {
            u8* lock = botw::abi::call<u8*>(0x030ac724u);
            botw::abi::call<void>(0x030bb668u, lock);
            if (static_cast<u32>(table_ptr) == 0u) {
                auto& str_guard = botw::global_at<be<u32>, 0x104862e8u>();
                auto* fixed_str = botw::global_ptr_at<sead::FixedSafeString<0x6b>, 0x104911c4u>();
                if (static_cast<u32>(str_guard) == 0u) {
                    fixed_str->mStringTop = fixed_str->mBuffer;
                    fixed_str->mVtable = gptr<const void>::from_raw(0x10263950u);
                    str_guard = 1u;
                    fixed_str->mBufferSize = 0x6b;
                    botw::abi::call<void>(0x030b0fbcu, fixed_str);
                    fixed_str->mVtable = gptr<const void>::from_raw(0x101e1348u);
                    botw::GuestLocal<sead::SafeString> src(rodataStr<0x101e14a4u>(
                        "Others, Horse, DecoyHorse, ZeldaHorse, Epona, BoneHorse, LargeHorse, "
                        "Donkey, Lynel, Nushi, Bear, NonAnimal"));
                    copySafeString(*fixed_str, *src.ptr());
                    fixed_str->mVtable = gptr<const void>::from_raw(0x101e1378u);
                    botw::abi::call<void>(0x0420ce6cu, botw::global_ptr_at<u8, 0x10463f2cu>());
                }
                if (fixed_str->calcLength() == 0x6a) {
                    fixed_str->callAssureTermination();
                    botw::abi::call<void>(0x030ac648u, botw::global_ptr_at<u8, 0x1049123cu>(),
                                          fixed_str->mStringTop.get(), 12u);
                }
                table_ptr = 0x1049123cu;
            }
            botw::abi::call<void>(0x030bb69cu, lock);
        }
        botw::GuestLocal<sead::SafeString> type_str;
        type_str->mStringTop = gptr<const char>::from_raw(
            readGuestBits(static_cast<u32>(table_ptr) + horse_type * 4u));
        type_str->mVtable = gptr<const void>::from_raw(0x10263910u);
        botw::abi::call<void>(0x0370ee34u, as_ctrl, 0x3du, type_str.ptr(), 0u);
    } else {
        botw::GuestLocal<sead::SafeString> type_str;
        type_str->mStringTop = nullptr;
        type_str->mVtable = gptr<const void>::from_raw(0x10263910u);
        botw::abi::call<void>(0x0370ee34u, as_ctrl, 0x3du, type_str.ptr(), 0u);
    }
#else
    static constexpr const char* kHorseTypes[12] = {
        "Others",     "Horse",  "DecoyHorse", "ZeldaHorse", "Epona", "BoneHorse",
        "LargeHorse", "Donkey", "Lynel",      "Nushi",      "Bear",  "NonAnimal",
    };
    botw::GuestLocal<sead::SafeString> type_str(horse_type < 12u ? kHorseTypes[horse_type]
                                                                 : nullptr);
    botw::abi::call<void>(0x0370ee34u, as_ctrl, 0x3du, type_str.ptr(), 0u);
#endif

    if (horse_type == 6u || horse_type == 8u) {
        botw::abi::call<void>(0x03713120u, rawPtr(fieldAt<gptr<u8>>(rawPtr(self->mActor), 0x394u)),
                              0x42u, 0x1bu, 1u, 0u);
    }

    if (u8* sub_1470 = botw::abi::call<u8*>(0x030e1470u, actor_ref.ptr()->data())) {
        if (vcallOff<u8>(sub_1470, 0x24u, 0x24u) != 0u) {
            u32* sub_13c4 = botw::abi::call<u32*>(0x030e13c4u, actor_ref.ptr()->data());
            if (sub_13c4 &&
                ((static_cast<u32>(*reinterpret_cast<be<u32>*>(sub_13c4)) >> 10) & 1u) != 0u) {
                botw::abi::call<void>(0x03713120u,
                                      rawPtr(fieldAt<gptr<u8>>(rawPtr(self->mActor), 0x394u)),
                                      0x42u, 4u, 1u, 0u);
            } else {
                botw::abi::call<void>(0x03713120u,
                                      rawPtr(fieldAt<gptr<u8>>(rawPtr(self->mActor), 0x394u)),
                                      0x42u, 4u, 0u, 0u);
            }
        }
    }

    if (botw::abi::call<s32>(0x037b7cacu, self) == 0) {
        botw::GuestLocal<std::array<u8, sizeof(ksys::act::ai::InlineParamPack)>> pack_buf{};
        auto* pack = reinterpret_cast<ksys::act::ai::InlineParamPack*>(pack_buf.ptr()->data());
        botw::abi::call<void>(0x0420cbd8u, pack, 0x20u, 0x34u, 0x02d2b574u);
        fieldAt<be<s32>>(pack, 0x680u) = 0;

        u8* sub_414 = vcallOff<u8*>(rawPtr(self->mActor), 0xe8u, 0x414u);
        botw::GuestLocal<sead::SafeString> k_horse(rodataStr<0x101e1694u>("Horse"));
        pack->addActor(*reinterpret_cast<const ksys::act::BaseProcLink*>(sub_414 + 8u),
                       *k_horse.ptr(), -1);

        botw::GuestLocal<sead::SafeString> k_reins(rodataStr<0x101e16b8u>("HorseReins"));
        pack->acquireActor(nullptr, *k_reins.ptr(), -1);

        botw::GuestLocal<sead::SafeString> k_as(rodataStr<0x101e16a4u>("HasToPlayRidingOnAS"));
        const bool play_as = *rawPtr(fieldAt<gptr<const u8>>(self, 0x54u)) != 0u;
        pack->addBool(play_as, *k_as.ptr(), -1);

        botw::abi::call<void>(0x02d225f0u, self, rodataStr<0x101e169cu>("\xe9\xa8\x8e\xe4\xb9\x97"),
                              pack);
        botw::abi::call<void>(0x0420cd64u, pack, 0x20u, 0x34u, 0x02d2b610u, 0u, 0u);
    } else {
        botw::abi::call<void>(0x037b7e9cu, self, static_cast<u32>(fieldAt<be<u16>>(self, 0x14u)),
                              0u);
    }

    actor = reinterpret_cast<u8*>(rawPtr(self->mActor));
    const auto* forbid_time_ptr = rawPtr(fieldAt<gptr<const be<f32>>>(self, 0x24u));
    std::memcpy(actor + 0x1724u, forbid_time_ptr, sizeof(u32));
    std::memcpy(actor + 0x1728u, forbid_time_ptr, sizeof(u32));
    fieldAt<be<f32>>(actor, 0x172cu) = -1.0f;
    fieldAt<u8>(self, 0x58u) = 0u;
    fieldAt<u8>(self, 0x5bu) = 0u;

    if (u8* rb = botw::abi::call<u8*>(0x037966a8u, actor)) {
        botw::abi::call<void>(0x0344a078u, rb);
        botw::abi::call<void>(0x0344ba50u, rb);
    }

    if (u8* sub83c = vcallOff<u8*>(rawPtr(self->mActor), 0xe8u, 0x83cu)) {
        botw::abi::call<void>(0x0335d6a0u, sub83c);
    }

    fieldAt<u8>(self, 0x59u) = 0u;
    fieldAt<u8>(self, 0x70u) = 0u;
    fieldAt<be<f32>>(self, 0x6cu) = 0.0f;
    fieldAt<be<f32>>(self, 0x68u) = 0.0f;
    botw::abi::call<void>(0x031f9d70u, actor_ref.ptr()->data(), 2u);
}

} // namespace

PlayerNormal* PlayerNormal::construct(PlayerNormal* self, const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<PlayerNormal*>(kOperatorNew, 0x158u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(kAiCtor, self, arg);
    self->mVtable = gptr<const void>::from_raw(0x101e115cu);

    initVec3(self, 0x20u, 0.0f, 0.0f, -1.0f);
    initVec3(self, 0x2cu, 0.0f, 0.0f, -1.0f);
    initVec3(self, 0x38u, 0.0f, 0.0f, -1.0f);

    for (u32 off = 0x44u; off <= 0x98u; off += 4u)
        fieldAt<be<u32>>(self, off) = 0u;

    fieldAt<be<u32>>(self, 0xbcu) = 0x101dfe94u;
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x9cu);
    fieldAt<be<u32>>(self, 0xa8u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0xacu) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0xb0u) = 0u;
    fieldAt<be<u32>>(self, 0xb4u) = 0u;
    fieldAt<u8>(self, 0xb8u) = 0u;
    fieldAt<be<u32>>(self, 0xbcu) = 0x101ad020u;
    fieldAt<be<u32>>(self, 0xc0u) = 0x01800004u;
    fieldAt<u8>(self, 0xc4u) = 0u;
    fieldAt<be<u32>>(self, 0xbcu) = 0x101ad3d8u;

    fieldAt<be<u32>>(self, 0xe8u) = 0x101dfe94u;
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0xc8u);
    fieldAt<be<u32>>(self, 0xd4u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0xd8u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0xdcu) = 0u;
    fieldAt<be<u32>>(self, 0xe0u) = 0u;
    fieldAt<u8>(self, 0xe4u) = 0u;
    fieldAt<be<u32>>(self, 0xe8u) = 0x101ad6b8u;
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0xecu);
    fieldAt<sead::Vector3f>(self, 0xf8u) = botw::global_at<sead::Vector3f, 0x10549dd0u>();
    fieldAt<be<u32>>(self, 0x104u) = 0u;

    fieldAt<u8>(self, 0x108u) = 0u;
    fieldAt<u8>(self, 0x109u) = 0u;

    initSub20(self, 0x118u, 0x101e4170u);
    initSub20(self, 0x12cu, 0x101b1c0cu);
    initSub20(self, 0x140u, 0x101b2014u);

    initVec3(self, 0x10cu, 0.0f, 0.0f, -1.0f);
    fieldAt<be<f32>>(self, 0x154u) = -1.0f;
    return self;
#else
    (void)arg;
    return self;
#endif
}

bool PlayerNormal::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490224u, 0x104911bcu, 0x101dfe3cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101dfe2cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101dfdb4u>>(type);
}

bool PlayerNormal::init_(sead::Heap* heap) { return true; }

void PlayerNormal::leave_() {
    ksys::act::Actor* const actor = rawPtr(mActor);
    if (u8* ctrl = vcallOff<u8*>(actor, 0xe8u, 0x3fcu)) {
        vcallOff<void>(ctrl, 0x1cu, 0x64u, reinterpret_cast<u8*>(this) + 0x118u);
        vcallOff<void>(ctrl, 0x1cu, 0x64u, reinterpret_cast<u8*>(this) + 0x12cu);
        vcallOff<void>(ctrl, 0x1cu, 0x64u, reinterpret_cast<u8*>(this) + 0x140u);
    }

    botw::abi::call<void>(0x02c1b4c0u, actor, reinterpret_cast<u8*>(actor) + 0x2318u);
    botw::abi::call<void>(0x0294f828u, actor, reinterpret_cast<u8*>(actor) + 0x232cu);

    if (botw::abi::call<s32>(0x02d33698u, actor) == 0 || fieldAt<u8>(actor, 0x54u) == 3u) {
        return;
    }

    const u32 c_101e0114 = readGuestBits(0x101e0114u);
    const f32 c_101e0118 = std::bit_cast<f32>(readGuestBits(0x101e0118u));

    u8* sub = vcallOff<u8*>(actor, 0xe8u, 0x30cu);
    fieldAt<be<u32>>(sub, 0x114u) = c_101e0114;
    botw::abi::call<void>(0x02d4b72cu, actor, c_101e0118);

    {
        u8* player = reinterpret_cast<u8*>(actor);
        auto* src = botw::abi::call<sead::SafeString*>(0x02d331b4u, player, 0u);
        copySafeString(*reinterpret_cast<sead::BufferedSafeString*>(player + 0x948u), *src);
    }

    u8* const state_mgr = botw::abi::call<u8*>(0x031cb9ecu, readGuestPtr(0x1046d3acu));
    if ((static_cast<u32>(fieldAt<be<u32>>(state_mgr, 0x27cu)) & 0x20000000u) == 0u &&
        (static_cast<u32>(fieldAt<be<u32>>(actor, 0x848u)) & 0x10u) == 0u &&
        vcallOff<s32>(actor, 0xe8u, 0x834u) != 0 && vcallOff<s32>(actor, 0xe8u, 0xbb4u) == 0) {
        botw::abi::call<void>(0x02d9a938u, actor);
    }

    if ((static_cast<u32>(fieldAt<be<u32>>(actor, 0x8dcu)) & 0x20000u) != 0u) {
        u8* player = reinterpret_cast<u8*>(actor);
        auto* other = botw::abi::call<sead::SafeString*>(0x02d331b4u, player, 3u);
        if (safeStringEqual(*reinterpret_cast<const sead::SafeString*>(player + 0x91cu), *other))
            botw::abi::call<void>(0x02d9a348u, actor);
    }

    if ((static_cast<u32>(fieldAt<be<u32>>(state_mgr, 0x278u)) & 1u) == 0u) {
        if (vcallOff<s32>(actor, 0xe8u, 0x63cu) != 0)
            botw::abi::call<void>(0x02d4ad40u, actor, guestCStr(0x101e0f60u), 1u, c_101e0118);
        setBitsU32(actor, 0x8dcu, 0x4u, 0u);
    }

    if (vcallOff<s32>(actor, 0xe8u, 0x59cu) != 0) {
        botw::abi::call<void>(0x02d8b0a8u, actor);
        if ((static_cast<u32>(fieldAt<be<u32>>(state_mgr, 0x27cu)) & 0x20000000u) == 0u) {
            const u32 idx = botw::abi::call<u32>(0x02d8d0e4u, actor);
            if (botw::abi::call<s32>(0x0294d88cu, actor, idx) != 0) {
                const u32 idx2 = botw::abi::call<u32>(0x02d8d0e4u, actor);
                const u32 c_101e011c = readGuestBits(0x101e011cu);
                botw::GuestLocal<std::array<u8, 0x40>> param_buf;
                u8* buf = param_buf.ptr()->data();
                fieldAt<be<u32>>(buf, 0x00u) = 0xffffffffu;
                fieldAt<be<u32>>(buf, 0x04u) = 0u;
                fieldAt<be<u32>>(buf, 0x08u) = c_101e0114;
                fieldAt<be<u32>>(buf, 0x0cu) = c_101e0114;
                fieldAt<be<u32>>(buf, 0x10u) = c_101e0114;
                fieldAt<be<u32>>(buf, 0x14u) = c_101e0114;
                fieldAt<be<u32>>(buf, 0x18u) = c_101e0114;
                fieldAt<be<u32>>(buf, 0x1cu) = c_101e0114;
                botw::abi::call<void>(0x0378dca0u, buf + 0x20u);
                fieldAt<be<u32>>(buf, 0x2cu) = c_101e011c;
                fieldAt<be<u32>>(buf, 0x30u) = c_101e011c;
                fieldAt<be<u32>>(buf, 0x34u) = 0xffffffffu;
                fieldAt<u8>(buf, 0x38u) = 0u;
                fieldAt<be<u32>>(buf, 0x3cu) = 0u;
                fieldAt<be<u32>>(buf, 0x00u) = 5u;
                botw::abi::call<void>(0x0294caa0u, actor, idx2, buf);
                botw::abi::call<void>(0x0378da14u, buf + 0x20u);
            }
        }
    }

    const bool bit_40 = (static_cast<u32>(fieldAt<be<u32>>(state_mgr, 0x27cu)) & 0x40000000u) != 0u;
    if (!bit_40 || fieldAt<u8>(actor, 0x901u) == 0u) {
        if (fieldAt<u8>(actor, 0x901u) != 0u) {
            if (botw::abi::call<s32>(0x02d94010u, actor) != 0 &&
                (static_cast<u32>(fieldAt<be<u32>>(actor, 0x848u)) & 0x10u) == 0u) {
                botw::abi::call<void>(0x02d9a348u, actor);
            }
            if (fieldAt<u8>(actor, 0x903u) != 0u) {
                botw::abi::call<void>(0x02a2c548u, readGuestPtr(0x10463798u), 1u);
            } else if (fieldAt<u8>(actor, 0x902u) != 0u) {
                botw::abi::call<void>(0x02a2c548u, readGuestPtr(0x10463798u), 0u);
            }
        }
        botw::abi::call<void>(0x02d4b3d4u, actor, 1u);
    }

    botw::abi::call<void>(0x02d4b63cu, actor, c_101e0118);
    botw::abi::call<void>(0x02da33b0u, actor);

    if ((static_cast<u32>(fieldAt<be<u32>>(actor, 0x8e0u)) & 0x100u) == 0u) {
        u8* sub_ctrl = reinterpret_cast<u8*>(actor) + 0x1e7cu;
        for (u32 i = 0; i < 12u; ++i)
            vcallOff<void>(sub_ctrl, 0x0cu, 0x6cu, i);
    }

    setBitsU32(actor, 0x840u, 0x8000u, 0u);
    setBitsU32(actor, 0x844u, 0x00800000u, 0u);
    botw::abi::call<void>(0x02a2d570u, readGuestPtr(0x10463798u), actor);
    botw::abi::call<void>(0x02a2d650u, readGuestPtr(0x10463798u), actor);

    if (u8* rb = botw::abi::call<u8*>(0x037966a8u, actor)) {
        if (botw::abi::call<s32>(0x02d82148u, actor) != 0 &&
            (static_cast<u32>(fieldAt<be<u32>>(actor, 0x8dcu)) & 0x80000000u) == 0u) {
            botw::abi::call<void>(0x0344ae90u, rb,
                                  botw::global_ptr_at<const sead::Vector3f, 0x10549dd0u>());
        }
        botw::abi::call<void>(0x0344afc8u, rb,
                              botw::global_ptr_at<const sead::Vector3f, 0x10549dd0u>());
        fieldAt<be<u32>>(this, 0x154u) = static_cast<u32>(fieldAt<be<u32>>(rb, 0x120u));
        fieldAt<be<u32>>(rb, 0x120u) = c_101e0114;
        botw::abi::call<void>(0x03448a5cu, rb, 0u);
    }
}

void PlayerNormal::loadParams_() {
    getStaticParam(&mEquipNoiseValue_s, "EquipNoiseValue");
    getStaticParam(&mAttackNoiseValue_s, "AttackNoiseValue");
    getStaticParam(&mArrowReadyNoiseValue_s, "ArrowReadyNoiseValue");
    getStaticParam(&mParashawlInvalidHeight_s, "ParashawlInvalidHeight");
    getStaticParam(&mParashawlInvalidHeightSurfing_s, "ParashawlInvalidHeightSurfing");
    getStaticParam(&mForceSlipSpeed_s, "ForceSlipSpeed");
    getStaticParam(&mDoForbidTime_s, "DoForbidTime");
    getStaticParam(&mNoRideJumpDiffY_s, "NoRideJumpDiffY");
    getStaticParam(&mDashUpEnableSpeed_s, "DashUpEnableSpeed");
    getStaticParam(&mEnergyPerChargeLv_s, "EnergyPerChargeLv");
    getStaticParam(&mEnergyChargeStart_s, "EnergyChargeStart");
    getStaticParam(&mWallSlipEnableSpeed_s, "WallSlipEnableSpeed");
    getStaticParam(&mCutAddSpeedRate_s, "CutAddSpeedRate");
    getStaticParam(&mCutAddSpeedMax_s, "CutAddSpeedMax");
    getStaticParam(&mCutAddSpeedDec_s, "CutAddSpeedDec");
    getStaticParam(&mHorseCallTime_s, "HorseCallTime");
    getStaticParam(&mSwordSearchAngle_s, "SwordSearchAngle");
    getStaticParam(&mDoClimbForbidTime_s, "DoClimbForbidTime");
    getStaticParam(&mDoClimbForbidAngVel_s, "DoClimbForbidAngVel");
    getStaticParam(&mInWaterTimeForRagdoll_s, "InWaterTimeForRagdoll");
    getStaticParam(&mToFallHeightForJustRush_s, "ToFallHeightForJustRush");
}

bool PlayerNormal::handleMessage_(const ksys::Message* message) {
    botw::GuestLocal<sead::SafeString> key_climb(sead::SafeString::fromGuestAddr(0x101e112cu));
    if (botw::abi::call<u32>(kAiIsCurrentChild, this, key_climb.ptr()) != 1u) {
        auto* actor = rawPtr(mActor);
        if (((static_cast<u32>(fieldAt<be<u32>>(actor, 0x364u)) >> 30) & 1u) != 0u)
            return false;
        if (fieldAt<u8>(this, 0xb8u) != 0u)
            return false;
        if (botw::abi::call<u32>(0x02b35f3cu, &fieldAt<u8>(this, 0x9cu), message) != 0u) {
            botw::abi::call<void>(0x02b36050u, &fieldAt<u8>(this, 0x9cu), actor);
            return true;
        }
    }

    const u32 msg_id = msgType(*message);
    if (msg_id == 0x03000007u) {
        setBitsU32(rawPtr(mActor), 0x844u, 0u, 0x00080000u);
        u8* actor = reinterpret_cast<u8*>(rawPtr(mActor));
        u8* lock = actor + 0x898u;
        botw::abi::call<void>(0x030bb668u, lock);
        setBitsU32(actor, 0x8d4u, 0u, 8u);
        botw::abi::call<void>(0x030bb69cu, lock);
        botw::abi::call<void>(0x02d0bc94u, this);
        return true;
    }

    if (msgType(*message) == 0x03000008u) {
        fieldAt<u8>(this, 0x108u) = 1u;
        return true;
    }

    if (msgType(*message) == 0x08000016u) {
        u8* actor = reinterpret_cast<u8*>(rawPtr(mActor));
        if (((static_cast<u32>(fieldAt<be<u32>>(actor, 0x8e0u)) >> 19) & 1u) == 0u &&
            fieldAt<u8>(actor, 0x901u) != 0u) {
            botw::abi::call<void>(0x02d0a544u, this, ptrFromGuest<const char>(0x101e111cu), 0u);
            const u32 c_1110 = readGuestBits(0x101e1110u);
            const u32 c_0118 = readGuestBits(0x101e0118u);
            actor = reinterpret_cast<u8*>(rawPtr(mActor));
            fieldAt<be<u32>>(actor, 0x1304u) = c_0118;
            fieldAt<be<u32>>(actor, 0x1300u) = c_1110;
            fieldAt<be<u32>>(actor, 0x12fcu) = c_1110;
        }
        return true;
    }

    if (msgType(*message) == 0x08000025u) {
        u8* actor = reinterpret_cast<u8*>(rawPtr(mActor));
        u8* lock = actor + 0x858u;
        botw::abi::call<void>(0x030bb668u, lock);
        setBitsU32(actor, 0x894u, 0u, 0x00400000u);
        botw::abi::call<void>(0x030bb69cu, lock);
        return true;
    }

    if (msgType(*message) == 0x08000026u) {
        botw::abi::call<void>(0x02d0a544u, this, ptrFromGuest<const char>(0x101e111cu), 0u);
        return true;
    }

    if (botw::abi::call<u32>(0x02b3777cu, &fieldAt<u8>(this, 0xc8u), message) == 0u)
        return false;

    bool should_change = false;
    botw::GuestLocal<sead::SafeString> key_a(sead::SafeString::fromGuestAddr(0x101e113cu));
    if (botw::abi::call<u32>(kAiIsCurrentChild, this, key_a.ptr()) == 0u) {
        botw::GuestLocal<sead::SafeString> key_b(sead::SafeString::fromGuestAddr(0x101e1124u));
        if (botw::abi::call<u32>(kAiIsCurrentChild, this, key_b.ptr()) == 0u)
            should_change = true;
    }

    if (should_change) {
        botw::GuestLocal<std::array<u8, sizeof(ksys::act::ai::InlineParamPack)>> pack_buf{};
        auto* pack = reinterpret_cast<ksys::act::ai::InlineParamPack*>(pack_buf.ptr()->data());
        botw::abi::call<void>(0x0420cbd8u, pack, 0x20u, 0x34u, 0x02d21744u);
        fieldAt<be<s32>>(pack, 0x680u) = 0;
        botw::GuestLocal<sead::SafeString> key_vec(sead::SafeString::fromGuestAddr(0x101e1114u));
        pack->addVec3(fieldAt<sead::Vector3f>(this, 0xf8u), *key_vec.ptr(), -1);
        botw::abi::call<void>(0x02d0a544u, this, ptrFromGuest<const char>(0x101e113cu), pack);
        botw::abi::call<void>(0x0420cd64u, pack, 0x20u, 0x34u, 0x02d217e0u, 0u, 0u);
    }
    return true;
}

BOTW_EXPORT(0x02d0a120, &PlayerNormal::construct);
BOTW_EXPORT(0x02d21930, &PlayerNormal::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02d21b48, &PlayerNormal::init_);
BOTW_EXPORT(0x02d1fecc, &PlayerNormal::leave_);
BOTW_EXPORT(0x02d204ac, &PlayerNormal::loadParams_);
BOTW_EXPORT(0x02d20780, &PlayerNormal::handleMessage_);
BOTW_EXPORT(0x02d21ce0, &playerRideHorse_isFinished);
BOTW_EXPORT(0x02d21f64, &playerRideHorse_isFailed);
BOTW_EXPORT(0x02d22344, &playerRideHorse_isChangeable);

} // namespace uking::ai
