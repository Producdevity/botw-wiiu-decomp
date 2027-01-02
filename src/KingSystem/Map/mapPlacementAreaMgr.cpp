// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/Map/mapPlacementAreaMgr.h"

#include <cstring>

namespace ksys::map {

namespace {

#if BOTW_GUEST_LAYOUT
constexpr u32 kMatrix34MakeR = 0x020225b4u;
constexpr u32 kBufferedFormat = 0x030b0e10u;
constexpr u32 kDestroyTrivialObject = 0x030fe29cu;
constexpr u32 kConstructSafeString = 0x030fe2b0u;
constexpr u32 kSafeStringInclude = 0x030fe300u;
constexpr u32 kSafeStringEquals = 0x030fe4bcu;
constexpr u32 kBufferedCopy = 0x030fe5a4u;
constexpr u32 kVec3Ctor = 0x030fe6dcu;
constexpr u32 kVec3Copy = 0x030fe80cu;
constexpr u32 kVec3MulMtxInPlace = 0x030fe888u;
constexpr u32 kVec3Add = 0x030fe898u;
constexpr u32 kVec3Sub = 0x030fe8dcu;
constexpr u32 kVec3AddAssign = 0x030fe920u;
constexpr u32 kBoundBoxSet = 0x030fea58u;
constexpr u32 kSafeArrayAt16x92 = 0x030ff3d0u;
constexpr u32 kSrtCtor = 0x030ff3e4u;
constexpr u32 kSafeArrayAt6x12 = 0x030ff468u;
constexpr u32 kMubinIterCtor = 0x03420860u;
constexpr u32 kMubinIterTryGetUInt8 = 0x03420a3cu;
constexpr u32 kMubinIterTryGetInt = 0x03420b1cu;
constexpr u32 kMubinIterTryGetUInt = 0x03420c1cu;
constexpr u32 kMubinIterTryGetFloat = 0x03420d1cu;
constexpr u32 kMubinIterTryGetBool = 0x03420e1cu;
constexpr u32 kMubinIterTryGetString = 0x03420f1cu;
constexpr u32 kMubinIterTryGetIterByIndex = 0x0342101cu;
constexpr u32 kMubinIterTryGetIterByKey = 0x03421020u;
constexpr u32 kMubinIterGetSize = 0x03421120u;
constexpr u32 kMubinIterGetSRT = 0x03421628u;
constexpr u32 kMtx34RotateVec = 0x03c6fe08u;

constexpr u32 kNpcCountAddr = 0x1046ca60u;
constexpr u32 kMatrix34IdentAddr = 0x10549864u;
constexpr u32 kVec3ZeroAddr = 0x10549dd0u;
constexpr u32 kVec3OnesAddr = 0x10549e00u;
constexpr u32 kUnkFlagAddr = 0x1054b028u;
constexpr u32 kNulCharAddr = 0x10263a00u;

constexpr u32 kStrAreaInnerHide = 0x1027e6f0u;
constexpr u32 kStrHideOutSide = 0x1027e6c4u;
constexpr u32 kStrCullingOption = 0x1027e708u;
constexpr u32 kStrIsConnectNeighborArea = 0x1027e718u;
constexpr u32 kStrHideRoomNum = 0x1027e6d0u;
constexpr u32 kStrCalcMarginXPlus = 0x1027e664u;
constexpr u32 kStrCalcMarginXMinus = 0x1027e798u;
constexpr u32 kStrCalcMarginYPlus = 0x1027e674u;
constexpr u32 kStrCalcMarginYMinus = 0x1027e7acu;
constexpr u32 kStrCalcMarginZPlus = 0x1027e684u;
constexpr u32 kStrCalcMarginZMinus = 0x1027e7c0u;
constexpr u32 kStrLoadMarginXPlus = 0x1027e694u;
constexpr u32 kStrLoadMarginXMinus = 0x1027e7d4u;
constexpr u32 kStrLoadMarginYPlus = 0x1027e6a4u;
constexpr u32 kStrLoadMarginYMinus = 0x1027e7e8u;
constexpr u32 kStrLoadMarginZPlus = 0x1027e6b4u;
constexpr u32 kStrLoadMarginZMinus = 0x1027e7fcu;
constexpr u32 kStrAreaOuterNpc = 0x1027e730u;
constexpr u32 kStrAreaTwinsHide = 0x1027e750u;
constexpr u32 kStrAlpha = 0x1027e64cu;
constexpr u32 kStrOmega = 0x1027e654u;
constexpr u32 kStrAreaJudgeArea = 0x1027e768u;
constexpr u32 kStrLinksToObj = 0x1027e810u;
constexpr u32 kStrDestUnitHashId = 0x1027e81cu;
constexpr u32 kStrAreaPrefix = 0x1027e82cu;
constexpr u32 kStrHashId = 0x1027e65cu;
constexpr u32 kStrUniqueName = 0x1027e83cu;
constexpr u32 kStrLoadOpt = 0x1027e644u;
constexpr u32 kStrDemo102 = 0x1027e780u;
constexpr u32 kStrFarModelCullingArea = 0x1027e6dcu;
constexpr u32 kStrAreaFmt = 0x1027e78cu;

struct PlacementSrt {
    sead::Vector3f scale;
    sead::Vector3f rotate;
    sead::Vector3f translate;
};
BOTW_CHECK_SIZE(PlacementSrt, 0x24);

struct PlacementMatrix34f {
    be<f32> m[3][4];
};
BOTW_CHECK_SIZE(PlacementMatrix34f, 0x30);

inline f32 fselMax(f32 a, f32 b) {
    const f32 diff = a - b;
    return (diff >= 0.0f) ? a : b;
}

inline void initSrtInline(PlacementSrt& srt) {
    srt.scale = *botw::guest_to_host<const sead::Vector3f>(kVec3OnesAddr);
    const sead::Vector3f& zero = *botw::guest_to_host<const sead::Vector3f>(kVec3ZeroAddr);
    srt.rotate = zero;
    srt.translate = zero;
}

inline void initIdentityMatrix(PlacementMatrix34f& mtx) {
    std::memcpy(&mtx, botw::guest_to_host<const void>(kMatrix34IdentAddr), sizeof(mtx));
}

inline sead::Vector3f addVec3(const sead::Vector3f& a, const sead::Vector3f& b) {
    sead::Vector3f out;
    out.x = static_cast<f32>(a.x) + static_cast<f32>(b.x);
    out.y = static_cast<f32>(a.y) + static_cast<f32>(b.y);
    out.z = static_cast<f32>(a.z) + static_cast<f32>(b.z);
    return out;
}

inline sead::Vector3f subVec3(const sead::Vector3f& a, const sead::Vector3f& b) {
    sead::Vector3f out;
    out.x = static_cast<f32>(a.x) - static_cast<f32>(b.x);
    out.y = static_cast<f32>(a.y) - static_cast<f32>(b.y);
    out.z = static_cast<f32>(a.z) - static_cast<f32>(b.z);
    return out;
}

inline s32 calcSafeStringLen(const sead::SafeString& str, u8 nul) {
    str.callAssureTermination();
    const u32 raw = str.mStringTop.raw();
    if (*botw::guest_to_host<const u8>(raw) == nul)
        return 0;
    s32 len = 0;
    for (;;) {
        ++len;
        if (len > sead::SafeString::kMaxLength)
            return 0;
        if (*botw::guest_to_host<const u8>(raw + static_cast<u32>(len)) == nul)
            return len;
    }
}

inline bool isEqualInline(const sead::SafeString& lhs, u32 rhs_rodata_addr, u8& nul_out) {
    botw::GuestLocal<sead::SafeString> rhs(sead::SafeString::fromGuestAddr(rhs_rodata_addr));
    lhs.callAssureTermination();
    lhs.callAssureTermination();
    const u32 lhs_raw = lhs.mStringTop.raw();
    rhs->callAssureTermination();
    const u32 rhs_raw = rhs->mStringTop.raw();
    if (lhs_raw == rhs_raw)
        return true;

    nul_out = *botw::guest_to_host<const u8>(kNulCharAddr);
    const u32 cmp_lhs = lhs.mStringTop.raw();
    const u32 cmp_rhs = rhs->mStringTop.raw();
    for (s32 i = 0; i <= sead::SafeString::kMaxLength; ++i) {
        const u8 c1 = *botw::guest_to_host<const u8>(cmp_lhs + static_cast<u32>(i));
        const u8 c2 = *botw::guest_to_host<const u8>(cmp_rhs + static_cast<u32>(i));
        if (c1 != c2)
            return false;
        if (c1 == nul_out)
            return true;
    }
    return false;
}

inline bool includeInline(const sead::SafeString& str, sead::SafeString& sub, u8 nul) {
    const s32 str_len = calcSafeStringLen(str, nul);
    const s32 sub_len = calcSafeStringLen(sub, nul);
    const s32 max_idx = str_len - sub_len;
    if (max_idx < 0)
        return false;

    botw::GuestLocal<sead::SafeString> slice(sead::SafeString::NoInitTag{});
    for (s32 i = 0; i <= max_idx; ++i) {
        slice->mStringTop = gptr<const char>::from_raw(str.mStringTop.raw() + static_cast<u32>(i));
        slice->mVtable = gptr<const void>::from_raw(sead::SafeString::kWiiUVtable);
        slice->callAssureTermination();
        slice->callAssureTermination();
        const u32 slice_raw = slice->mStringTop.raw();
        sub.callAssureTermination();
        const u32 sub_raw = sub.mStringTop.raw();
        bool matched = true;
        if (slice_raw != sub_raw && sub_len > 0) {
            const u32 cmp_sub = sub.mStringTop.raw();
            const u32 cmp_slice = slice->mStringTop.raw();
            for (s32 k = 0; k < sub_len; ++k) {
                const u8 c1 = *botw::guest_to_host<const u8>(cmp_slice + static_cast<u32>(k));
                const u8 c2 = *botw::guest_to_host<const u8>(cmp_sub + static_cast<u32>(k));
                if (c1 != c2) {
                    matched = false;
                    break;
                }
                if (c1 == nul)
                    break;
            }
        }
        if (matched)
            return true;
    }
    return false;
}

inline void tryGetMarginFloat(const MubinIter& obj_iter, botw::GuestLocal<be<f32>>& out,
                              u32 key_addr) {
    *out = -1.0f;
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(key_addr));
    botw::abi::call<bool>(kMubinIterTryGetFloat, &obj_iter, out.ptr(), key.ptr());
}

void initTwinsAxisNormals(PlacementAreaMgr::Axis& axis) {
    botw::GuestLocal<sead::Vector3f> tmp;
    const auto* v0 = botw::abi::call<const sead::Vector3f*>(kVec3Ctor, tmp.ptr(), 1.0f, 0.0f, 0.0f);
    axis[0] = *v0;

    const auto* v1 =
        botw::abi::call<const sead::Vector3f*>(kVec3Ctor, tmp.ptr(), -1.0f, 0.0f, 0.0f);
    auto* dst1 = botw::abi::call<sead::Vector3f*>(kSafeArrayAt6x12, &axis, 1u);
    botw::abi::call<void>(kVec3Copy, dst1, v1);

    const auto* v4 = botw::abi::call<const sead::Vector3f*>(kVec3Ctor, tmp.ptr(), 0.0f, 1.0f, 0.0f);
    axis[4] = *v4;

    const auto* v5 =
        botw::abi::call<const sead::Vector3f*>(kVec3Ctor, tmp.ptr(), 0.0f, -1.0f, 0.0f);
    auto* dst5 = botw::abi::call<sead::Vector3f*>(kSafeArrayAt6x12, &axis, 5u);
    botw::abi::call<void>(kVec3Copy, dst5, v5);

    const auto* v2 = botw::abi::call<const sead::Vector3f*>(kVec3Ctor, tmp.ptr(), 0.0f, 0.0f, 1.0f);
    axis[2] = *v2;

    const auto* v3 =
        botw::abi::call<const sead::Vector3f*>(kVec3Ctor, tmp.ptr(), 0.0f, 0.0f, -1.0f);
    botw::abi::call<void>(kVec3Copy, &axis[3], v3);
}

void parseTwinsHideArea(PlacementAreaMgr::CullingArea& area, const MubinIter& obj_iter) {
    botw::GuestLocal<PlacementSrt> srt;
    botw::abi::call<void>(kSrtCtor, srt.ptr());
    botw::abi::call<void>(kMubinIterGetSRT, &obj_iter, srt.ptr());
    botw::abi::call<void>(kVec3Copy, &area.translate, &srt->translate);

    const auto* zero = botw::guest_to_host<const sead::Vector3f>(kVec3ZeroAddr);
    for (u32 i = 0; i < 6u; ++i) {
        auto* base_dst = botw::abi::call<sead::Vector3f*>(kSafeArrayAt6x12, &area.base, i);
        botw::abi::call<void>(kVec3Copy, base_dst, zero);
        auto* calc_dst = botw::abi::call<sead::Vector3f*>(kSafeArrayAt6x12, &area.calc, i);
        botw::abi::call<void>(kVec3Copy, calc_dst, zero);
        botw::abi::call<void>(kVec3Copy, &area.load[i], zero);
    }

    area.base[0].x = static_cast<f32>(area.base[0].x) - static_cast<f32>(srt->scale.x);
    area.base[1].x = static_cast<f32>(area.base[1].x) + static_cast<f32>(srt->scale.x);
    area.base[4].y = static_cast<f32>(area.base[4].y) - static_cast<f32>(srt->scale.y);
    auto* base5 = botw::abi::call<sead::Vector3f*>(kSafeArrayAt6x12, &area.base, 5u);
    base5->y = static_cast<f32>(base5->y) + static_cast<f32>(srt->scale.y);
    area.base[2].z = static_cast<f32>(area.base[2].z) - static_cast<f32>(srt->scale.z);
    area.base[3].z = static_cast<f32>(area.base[3].z) + static_cast<f32>(srt->scale.z);

    area.calc[0].x = static_cast<f32>(area.calc[0].x) - static_cast<f32>(srt->scale.x);
    auto* calc1 = botw::abi::call<sead::Vector3f*>(kSafeArrayAt6x12, &area.calc, 1u);
    calc1->x = static_cast<f32>(calc1->x) + static_cast<f32>(srt->scale.x);
    area.calc[4].y = static_cast<f32>(area.calc[4].y) - static_cast<f32>(srt->scale.y);
    area.calc[5].y = static_cast<f32>(area.calc[5].y) + static_cast<f32>(srt->scale.y);
    area.calc[2].z = static_cast<f32>(area.calc[2].z) - static_cast<f32>(srt->scale.z);
    auto* calc3 = botw::abi::call<sead::Vector3f*>(kSafeArrayAt6x12, &area.calc, 3u);
    calc3->z = static_cast<f32>(calc3->z) + static_cast<f32>(srt->scale.z);

    initTwinsAxisNormals(area.load);
    initTwinsAxisNormals(area.normals);

    botw::GuestLocal<PlacementMatrix34f> rot_mtx;
    initIdentityMatrix(*rot_mtx);
    botw::abi::call<void>(kMatrix34MakeR, rot_mtx.ptr(), &srt->rotate);

    for (u32 i = 0; i < 6u; ++i) {
        botw::abi::call<void>(kMtx34RotateVec, rot_mtx.ptr(), &area.base[i], &area.base[i]);
        botw::abi::call<void>(kVec3AddAssign, &area.base[i], &srt->translate);
        botw::abi::call<void>(kVec3MulMtxInPlace, &area.calc[i], rot_mtx.ptr());
        auto* calc_i = botw::abi::call<sead::Vector3f*>(kSafeArrayAt6x12, &area.calc, i);
        botw::abi::call<void>(kVec3AddAssign, calc_i, &srt->translate);
        botw::abi::call<void>(kMtx34RotateVec, rot_mtx.ptr(), &area.load[i], &area.load[i]);
        auto* norm_i = botw::abi::call<sead::Vector3f*>(kSafeArrayAt6x12, &area.normals, i);
        botw::abi::call<void>(kVec3MulMtxInPlace, norm_i, rot_mtx.ptr());
    }

    auto* unk_flag = botw::guest_to_host<u8>(kUnkFlagAddr);
    *unk_flag = static_cast<u8>(*unk_flag | 0x40u);
}
#endif

} // namespace

bool PlacementAreaMgr::parseAreas(const sead::SafeString& unit_config_name,
                                  const MubinIter& obj_iter) {
#if BOTW_GUEST_LAYOUT
    u8 nul = 0u;
    if (isEqualInline(unit_config_name, kStrAreaInnerHide, nul)) {
        const u32 idx = static_cast<u32>(static_cast<s32>(mInnerHideCount));
        mInnerHideCount = static_cast<s32>(idx + 1u);
        CullingArea& area = (idx < 512u) ? mInnerHide[idx] : mInnerHide[0];

        botw::GuestLocal<PlacementSrt> srt;
        initSrtInline(*srt);
        botw::abi::call<void>(kMubinIterGetSRT, &obj_iter, srt.ptr());

        botw::GuestLocal<u8> bool_param(1u);
        {
            botw::GuestLocal<sead::SafeString> key(
                sead::SafeString::fromGuestAddr(kStrHideOutSide));
            botw::abi::call<bool>(kMubinIterTryGetBool, &obj_iter, bool_param.ptr(), key.ptr());
        }
        {
            u16 p = static_cast<u16>(area.params);
            if (*bool_param != 0u)
                p = static_cast<u16>(p | CullingArea::kHideOutSideMask);
            else
                p = static_cast<u16>(p & ~CullingArea::kHideOutSideMask);
            area.params = p;
        }

        botw::GuestLocal<be<s32>> culling_opt(0);
        {
            botw::GuestLocal<sead::SafeString> key(
                sead::SafeString::fromGuestAddr(kStrCullingOption));
            botw::abi::call<bool>(kMubinIterTryGetInt, &obj_iter, culling_opt.ptr(), key.ptr());
        }
        static constexpr u8 kCullingTypes[13] = {
            0x00u, 0x01u, 0x03u, 0x0fu, 0x1fu, 0x33u, 0x3bu,
            0x1bu, 0x18u, 0x10u, 0x13u, 0x43u, 0x9bu,
        };
        const u32 opt = static_cast<u32>(static_cast<s32>(*culling_opt));
        if (opt <= 12u) {
            u16 p = static_cast<u16>(area.params);
            p = static_cast<u16>(
                (p & ~CullingArea::kCullingMask) |
                (static_cast<u16>(kCullingTypes[opt]) << CullingArea::kCullingShift));
            area.params = p;
        }

        {
            botw::GuestLocal<sead::SafeString> key(
                sead::SafeString::fromGuestAddr(kStrIsConnectNeighborArea));
            botw::abi::call<bool>(kMubinIterTryGetBool, &obj_iter, bool_param.ptr(), key.ptr());
        }
        {
            u16 p = static_cast<u16>(area.params);
            if (*bool_param != 0u)
                p = static_cast<u16>(p | CullingArea::kConnectNeighborMask);
            else
                p = static_cast<u16>(p & ~CullingArea::kConnectNeighborMask);
            area.params = p;
        }

        area.hide_room_num = 0xffu;
        {
            botw::GuestLocal<sead::SafeString> key(
                sead::SafeString::fromGuestAddr(kStrHideRoomNum));
            botw::abi::call<bool>(kMubinIterTryGetUInt8, &obj_iter, &area.hide_room_num, key.ptr());
        }

        bool is_special_area = false;
        if (static_cast<f32>(srt->translate.x) > -440.0f &&
            static_cast<f32>(srt->translate.x) < -436.0f &&
            static_cast<f32>(srt->translate.z) > -1036.0f &&
            static_cast<f32>(srt->translate.z) < -1032.0f) {
            srt->scale.x = 27.863f;
            srt->translate.z = -1033.431f;
            srt->scale.z = 40.908f;
            is_special_area = true;
            srt->translate.x = -439.244f;
        }

        area.translate = srt->translate;

        const f32 sx = static_cast<f32>(srt->scale.x);
        const f32 sy = static_cast<f32>(srt->scale.y);
        const f32 sz = static_cast<f32>(srt->scale.z);
        const f32 max_scale = fselMax(sz, fselMax(sy, sx));
        const f32 calc_max_size = fselMax(max_scale * 0.5f, 4.0f);
        const f32 load_max_size = max_scale * 1.75f;

        botw::GuestLocal<be<f32>> calc_x_plus;
        botw::GuestLocal<be<f32>> calc_x_minus;
        botw::GuestLocal<be<f32>> calc_y_plus;
        botw::GuestLocal<be<f32>> calc_y_minus;
        botw::GuestLocal<be<f32>> calc_z_plus;
        botw::GuestLocal<be<f32>> calc_z_minus;
        tryGetMarginFloat(obj_iter, calc_x_plus, kStrCalcMarginXPlus);
        tryGetMarginFloat(obj_iter, calc_x_minus, kStrCalcMarginXMinus);
        tryGetMarginFloat(obj_iter, calc_y_plus, kStrCalcMarginYPlus);
        tryGetMarginFloat(obj_iter, calc_y_minus, kStrCalcMarginYMinus);
        tryGetMarginFloat(obj_iter, calc_z_plus, kStrCalcMarginZPlus);
        tryGetMarginFloat(obj_iter, calc_z_minus, kStrCalcMarginZMinus);

        if (is_special_area)
            *calc_x_minus = 3.0f;

        if (static_cast<f32>(*calc_x_plus) < 0.0f)
            *calc_x_plus = calc_max_size;
        if (static_cast<f32>(*calc_x_minus) < 0.0f)
            *calc_x_minus = calc_max_size;
        if (static_cast<f32>(*calc_y_plus) < 0.0f)
            *calc_y_plus = calc_max_size;
        if (static_cast<f32>(*calc_y_minus) < 0.0f)
            *calc_y_minus = calc_max_size;
        if (static_cast<f32>(*calc_z_plus) < 0.0f)
            *calc_z_plus = calc_max_size;
        if (static_cast<f32>(*calc_z_minus) < 0.0f)
            *calc_z_minus = calc_max_size;

        botw::GuestLocal<be<f32>> load_x_plus;
        botw::GuestLocal<be<f32>> load_x_minus;
        botw::GuestLocal<be<f32>> load_y_plus;
        botw::GuestLocal<be<f32>> load_y_minus;
        botw::GuestLocal<be<f32>> load_z_plus;
        botw::GuestLocal<be<f32>> load_z_minus;
        tryGetMarginFloat(obj_iter, load_x_plus, kStrLoadMarginXPlus);
        tryGetMarginFloat(obj_iter, load_x_minus, kStrLoadMarginXMinus);
        tryGetMarginFloat(obj_iter, load_y_plus, kStrLoadMarginYPlus);
        tryGetMarginFloat(obj_iter, load_y_minus, kStrLoadMarginYMinus);
        tryGetMarginFloat(obj_iter, load_z_plus, kStrLoadMarginZPlus);
        tryGetMarginFloat(obj_iter, load_z_minus, kStrLoadMarginZMinus);

        if (static_cast<f32>(*load_x_plus) < 0.0f)
            *load_x_plus = load_max_size;
        if (static_cast<f32>(*load_x_minus) < 0.0f)
            *load_x_minus = load_max_size;
        if (static_cast<f32>(*load_y_plus) < 0.0f)
            *load_y_plus = load_max_size;
        if (static_cast<f32>(*load_y_minus) < 0.0f)
            *load_y_minus = load_max_size;
        if (static_cast<f32>(*load_z_plus) < 0.0f)
            *load_z_plus = load_max_size;
        if (static_cast<f32>(*load_z_minus) < 0.0f)
            *load_z_minus = load_max_size;

        const sead::Vector3f& zero = *botw::guest_to_host<const sead::Vector3f>(kVec3ZeroAddr);
        for (u32 i = 0; i < 6u; ++i) {
            area.base[i] = zero;
            area.calc[i] = zero;
            area.load[i] = zero;
        }

        area.base[0].x = static_cast<f32>(area.base[0].x) - static_cast<f32>(srt->scale.x);
        area.base[1].x = static_cast<f32>(area.base[1].x) + static_cast<f32>(srt->scale.x);
        area.base[4].y = static_cast<f32>(area.base[4].y) - static_cast<f32>(srt->scale.y);
        area.base[5].y = static_cast<f32>(area.base[5].y) + static_cast<f32>(srt->scale.y);
        area.base[2].z = static_cast<f32>(area.base[2].z) - static_cast<f32>(srt->scale.z);
        area.base[3].z = static_cast<f32>(area.base[3].z) + static_cast<f32>(srt->scale.z);

        area.calc[0].x = static_cast<f32>(area.calc[0].x) -
                         (static_cast<f32>(srt->scale.x) + static_cast<f32>(*calc_x_minus));
        area.calc[1].x = static_cast<f32>(area.calc[1].x) +
                         (static_cast<f32>(srt->scale.x) + static_cast<f32>(*calc_x_plus));
        area.calc[4].y = static_cast<f32>(area.calc[4].y) -
                         (static_cast<f32>(srt->scale.y) + static_cast<f32>(*calc_y_minus));
        area.calc[5].y = static_cast<f32>(area.calc[5].y) +
                         (static_cast<f32>(srt->scale.y) + static_cast<f32>(*calc_y_plus));
        area.calc[2].z = static_cast<f32>(area.calc[2].z) -
                         (static_cast<f32>(srt->scale.z) + static_cast<f32>(*calc_z_minus));
        area.calc[3].z = static_cast<f32>(area.calc[3].z) +
                         (static_cast<f32>(srt->scale.z) + static_cast<f32>(*calc_z_plus));

        area.load[0].x = static_cast<f32>(area.load[0].x) -
                         (static_cast<f32>(srt->scale.x) + static_cast<f32>(*load_x_minus));
        area.load[1].x = static_cast<f32>(area.load[1].x) +
                         (static_cast<f32>(srt->scale.x) + static_cast<f32>(*load_x_plus));
        area.load[4].y = static_cast<f32>(area.load[4].y) -
                         (static_cast<f32>(srt->scale.y) + static_cast<f32>(*load_y_minus));
        area.load[5].y = static_cast<f32>(area.load[5].y) +
                         (static_cast<f32>(srt->scale.y) + static_cast<f32>(*load_y_plus));
        area.load[2].z = static_cast<f32>(area.load[2].z) -
                         (static_cast<f32>(srt->scale.z) + static_cast<f32>(*load_z_minus));
        area.load[3].z = static_cast<f32>(area.load[3].z) +
                         (static_cast<f32>(srt->scale.z) + static_cast<f32>(*load_z_plus));

        area.normals[0] = {1.0f, 0.0f, 0.0f};
        area.normals[1] = {-1.0f, 0.0f, 0.0f};
        area.normals[2] = {0.0f, 0.0f, 1.0f};
        area.normals[3] = {0.0f, 0.0f, -1.0f};
        area.normals[4] = {0.0f, 1.0f, 0.0f};
        area.normals[5] = {0.0f, -1.0f, 0.0f};

        botw::GuestLocal<PlacementMatrix34f> rot_mtx;
        initIdentityMatrix(*rot_mtx);
        botw::abi::call<void>(kMatrix34MakeR, rot_mtx.ptr(), &srt->rotate);

        for (u32 i = 0; i < 6u; ++i) {
            botw::abi::call<void>(kMtx34RotateVec, rot_mtx.ptr(), &area.base[i], &area.base[i]);
            area.base[i] = addVec3(area.base[i], srt->translate);
            botw::abi::call<void>(kMtx34RotateVec, rot_mtx.ptr(), &area.calc[i], &area.calc[i]);
            area.calc[i] = addVec3(area.calc[i], srt->translate);
            botw::abi::call<void>(kMtx34RotateVec, rot_mtx.ptr(), &area.load[i], &area.load[i]);
            area.load[i] = addVec3(area.load[i], srt->translate);
            botw::abi::call<void>(kMtx34RotateVec, rot_mtx.ptr(), &area.normals[i],
                                  &area.normals[i]);
        }

        return true;
    }

    if (isEqualInline(unit_config_name, kStrAreaOuterNpc, nul)) {
        auto* npc_count = botw::guest_to_host<be<s32>>(kNpcCountAddr);
        const s32 count = static_cast<s32>(*npc_count);
        if (count > 25) {
            *npc_count = count + 1;
            return true;
        }
        const u32 idx = static_cast<u32>(count);
        *npc_count = count + 1;
        OuterNPCMementary& area = (idx < 26u) ? mNpc[idx] : mNpc[0];

        botw::GuestLocal<PlacementSrt> srt;
        initSrtInline(*srt);
        botw::abi::call<void>(kMubinIterGetSRT, &obj_iter, srt.ptr());
        area.translate = srt->translate;
        area.scale = srt->scale.x;
        return true;
    }

    {
        botw::GuestLocal<sead::SafeString> twins_sub(
            sead::SafeString::fromGuestAddr(kStrAreaTwinsHide));
        if (includeInline(unit_config_name, *twins_sub, nul)) {
            botw::GuestLocal<sead::SafeString> alpha_sub(
                sead::SafeString::fromGuestAddr(kStrAlpha));
            if (includeInline(unit_config_name, *alpha_sub, nul)) {
                parseTwinsHideArea(mAlpha, obj_iter);
                return true;
            }
            botw::GuestLocal<sead::SafeString> omega_sub(
                sead::SafeString::fromGuestAddr(kStrOmega));
            const bool is_omega = includeInline(unit_config_name, *omega_sub, nul);
            botw::abi::call<void>(kDestroyTrivialObject, omega_sub.ptr(), 2u);
            if (!is_omega)
                return true;
            parseTwinsHideArea(mOmega, obj_iter);
            return true;
        }
    }

    {
        botw::GuestLocal<sead::SafeString> judge_str(
            sead::SafeString::fromGuestAddr(kStrAreaJudgeArea));
        if (botw::abi::call<bool>(kSafeStringEquals, &unit_config_name, judge_str.ptr())) {
            const u32 idx = static_cast<u32>(static_cast<s32>(mJudgeAreaCount));
            mJudgeAreaCount = static_cast<s32>(idx + 1u);
            JudgeArea& area = (idx < 16u) ? mJudgeArea[idx] : mJudgeArea[0];

            botw::GuestLocal<PlacementSrt> srt;
            botw::abi::call<void>(kSrtCtor, srt.ptr());
            botw::abi::call<void>(kMubinIterGetSRT, &obj_iter, srt.ptr());

            const sead::Vector3f bb_min = subVec3(srt->translate, srt->scale);
            botw::GuestLocal<sead::Vector3f> bb_max;
            botw::abi::call<void>(kVec3Add, bb_max.ptr(), &srt->translate, &srt->scale);
            area.bb.mMin = bb_min;
            area.bb.mMax = *bb_max;
            area.parent_count = 0;

            botw::GuestLocal<MubinIter> links;
            botw::abi::call<void>(kMubinIterCtor, links.ptr());
            {
                botw::GuestLocal<sead::SafeString> key(
                    sead::SafeString::fromGuestAddr(kStrLinksToObj));
                if (!botw::abi::call<bool>(kMubinIterTryGetIterByKey, &obj_iter, links.ptr(),
                                           key.ptr())) {
                    return true;
                }
            }

            for (s32 i = 0; i < botw::abi::call<s32>(kMubinIterGetSize, links.ptr()); ++i) {
                botw::GuestLocal<MubinIter> entry;
                botw::abi::call<void>(kMubinIterCtor, entry.ptr());
                if (botw::abi::call<bool>(kMubinIterTryGetIterByIndex, links.ptr(), entry.ptr(),
                                          i)) {
                    botw::GuestLocal<be<u32>> hash_id(0u);
                    botw::GuestLocal<sead::SafeString> key(
                        sead::SafeString::fromGuestAddr(kStrDestUnitHashId));
                    if (botw::abi::call<bool>(kMubinIterTryGetUInt, entry.ptr(), hash_id.ptr(),
                                              key.ptr())) {
                        const u32 p_idx = static_cast<u32>(static_cast<s32>(area.parent_count));
                        area.parent_count = static_cast<s32>(p_idx + 1u);
                        be<u32>& slot = (p_idx < 8u) ? area.parent_ids[p_idx] : area.parent_ids[0];
                        slot = *hash_id;
                    }
                }
            }

            return true;
        }
    }

    {
        botw::GuestLocal<sead::SafeString> prefix_str(
            sead::SafeString::fromGuestAddr(kStrAreaPrefix));
        if (botw::abi::call<bool>(kSafeStringInclude, &unit_config_name, prefix_str.ptr())) {
            const u32 idx = static_cast<u32>(static_cast<s32>(mGeneralAreasCount));
            mGeneralAreasCount = static_cast<s32>(idx + 1u);
            GeneralArea& area = (idx < 64u) ? mGeneralAreas[idx] : mGeneralAreas[0];

            botw::GuestLocal<PlacementSrt> srt;
            initSrtInline(*srt);
            botw::abi::call<void>(kMubinIterGetSRT, &obj_iter, srt.ptr());

            botw::GuestLocal<sead::Vector3f> bb_min;
            botw::abi::call<void>(kVec3Sub, bb_min.ptr(), &srt->translate, &srt->scale);
            botw::GuestLocal<sead::Vector3f> bb_max(addVec3(srt->translate, srt->scale));
            botw::abi::call<void>(kBoundBoxSet, &area.bb, bb_min.ptr(), bb_max.ptr());

            botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(kStrHashId));
            botw::abi::call<bool>(kMubinIterTryGetUInt, &obj_iter, &area.id, key.ptr());

            area.loaded = 0u;
            area.type = GeneralArea::Type::None;

            botw::GuestLocal<gptr<const char>> unique_name(nullptr);
            auto* unique_key = botw::abi::call<sead::SafeString*>(
                kConstructSafeString, key.ptr(), botw::guest_to_host<const char>(kStrUniqueName));
            if (botw::abi::call<bool>(kMubinIterTryGetString, &obj_iter, unique_name.ptr(),
                                      unique_key)) {
                botw::GuestLocal<sead::SafeString> actual(sead::SafeString::NoInitTag{});
                actual->mStringTop = *unique_name;
                actual->mVtable = gptr<const void>::from_raw(sead::SafeString::kWiiUVtable);
                botw::GuestLocal<sead::SafeString> load_opt_buf(sead::SafeString::NoInitTag{});
                auto* load_opt = botw::abi::call<sead::SafeString*>(
                    kConstructSafeString, load_opt_buf.ptr(),
                    botw::guest_to_host<const char>(kStrLoadOpt));
                if (botw::abi::call<bool>(kSafeStringEquals, actual.ptr(), load_opt))
                    area.type = GeneralArea::Type::LoadOpt;
            }

            if (area.type == GeneralArea::Type::LoadOpt) {
                const u32 opt_idx = static_cast<u32>(static_cast<s32>(mOptAreasCount));
                mOptAreasCount = static_cast<s32>(opt_idx + 1u);
                OptArea& opt = (opt_idx < 4u) ? mOptAreas[opt_idx] : mOptAreas[0];
                opt.parent_area = &area;
                botw::GuestLocal<sead::SafeString> demo_str(
                    sead::SafeString::fromGuestAddr(kStrDemo102));
                botw::abi::call<void>(kBufferedCopy, &opt.id, demo_str.ptr(), -1);
            } else {
                const u32 j_idx = static_cast<u32>(static_cast<s32>(mJudgeAreaCount));
                mJudgeAreaCount = static_cast<s32>(j_idx + 1u);
                auto* judge = botw::abi::call<JudgeArea*>(kSafeArrayAt16x92, &mJudgeArea, j_idx);

                botw::GuestLocal<sead::Vector3f> diff(subVec3(srt->translate, srt->scale));
                botw::GuestLocal<sead::Vector3f> off1_buf;
                const auto* off1 = botw::abi::call<const sead::Vector3f*>(kVec3Ctor, off1_buf.ptr(),
                                                                          20.0f, 0.0f, 20.0f);
                botw::GuestLocal<sead::Vector3f> judge_min;
                botw::abi::call<void>(kVec3Sub, judge_min.ptr(), diff.ptr(), off1);

                botw::GuestLocal<sead::Vector3f> sum(addVec3(srt->translate, srt->scale));
                botw::GuestLocal<sead::Vector3f> off2_buf;
                const auto* off2 = botw::abi::call<const sead::Vector3f*>(kVec3Ctor, off2_buf.ptr(),
                                                                          20.0f, 0.0f, 20.0f);
                botw::GuestLocal<sead::Vector3f> judge_max;
                botw::abi::call<void>(kVec3Add, judge_max.ptr(), sum.ptr(), off2);

                judge->bb.mMin = *judge_min;
                judge->bb.mMax = *judge_max;
                judge->parent_ids[0] = 0u;
                judge->parent_count = 1;
                judge->parent_areas[0] = &area;
            }

            return true;
        }

        auto* far_model_str = botw::abi::call<sead::SafeString*>(
            kConstructSafeString, prefix_str.ptr(),
            botw::guest_to_host<const char>(kStrFarModelCullingArea));
        if (botw::abi::call<bool>(kSafeStringEquals, &unit_config_name, far_model_str)) {
            const u32 idx = static_cast<u32>(static_cast<s32>(mFarModelsCount));
            mFarModelsCount = static_cast<s32>(idx + 1u);
            FarModel& model = (idx < 128u) ? mFarModels[idx] : mFarModels[0];

            botw::GuestLocal<PlacementSrt> srt;
            botw::abi::call<void>(kSrtCtor, srt.ptr());
            botw::abi::call<void>(kMubinIterGetSRT, &obj_iter, srt.ptr());

            model.translate = srt->translate;
            model.rotate = srt->rotate;
            model.scale = srt->scale;

            const s32 count = static_cast<s32>(mFarModelsCount);
            botw::abi::call<void>(kBufferedFormat, &model.id,
                                  botw::guest_to_host<const char>(kStrAreaFmt), count - 1);
            return true;
        }
    }

    return false;
#else
    (void)unit_config_name;
    (void)obj_iter;
    return false;
#endif
}

BOTW_EXPORT(0x030f2ed4, &PlacementAreaMgr::parseAreas);

} // namespace ksys::map
