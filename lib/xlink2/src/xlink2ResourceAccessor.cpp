// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "xlink2/xlink2ResourceAccessor.h"

#include <bit>

#include "prim/seadSafeString.h"

namespace xlink2 {

namespace {

struct ResAssetCallTableLayout {
    gptr<const char> keyName;
    be<u16> assetId;
    be<u16> flag;
    BOTW_PAD(0x08, 0x10);
    gptr<const void> paramStartPos;
};
BOTW_CHECK_OFFSET(ResAssetCallTableLayout, flag, 0x06);
BOTW_CHECK_OFFSET(ResAssetCallTableLayout, paramStartPos, 0x18);

struct ResContainerParamLayout {
    be<u32> type;
};

struct CommonResourceParamLayout {
    BOTW_PAD(0x00, 0x34);
    gptr<const be<u32>> directValueTable;
    gptr<const u8> randomCallTable;
    gptr<const u8> curveCallTable;
    BOTW_PAD(0x40, 0x0c);
    gptr<const char> nameTable;
};
BOTW_CHECK_OFFSET(CommonResourceParamLayout, directValueTable, 0x34);
BOTW_CHECK_OFFSET(CommonResourceParamLayout, randomCallTable, 0x38);
BOTW_CHECK_OFFSET(CommonResourceParamLayout, curveCallTable, 0x3c);
BOTW_CHECK_OFFSET(CommonResourceParamLayout, nameTable, 0x4c);

struct UserResourceParamLayout {
    gptr<const CommonResourceParamLayout> pCommonResourceParam;
};

struct UserResourceLayout {
    BOTW_PAD(0x00, 0x04);
    be<u32> mResMode;
    gptr<const UserResourceParamLayout> mParams[2];
};

struct ResourceAccessorLayout {
    BOTW_PAD(0x00, 0x04);
    gptr<const UserResourceLayout> mpUserResource;
};

struct ResParamLayout {
    be<u32> raw;
};

const CommonResourceParamLayout* getCommonResourceParam(const ResourceAccessor* self) {
    const auto* acc = reinterpret_cast<const ResourceAccessorLayout*>(self);
    const UserResourceLayout* res = acc->mpUserResource;
    const u32 mode = res->mResMode;
    const UserResourceParamLayout* param = (mode < 2u) ? res->mParams[mode] : res->mParams[0];
    return param->pCommonResourceParam;
}

[[maybe_unused]] const char* getKeyName(const ResourceAccessor*,
                                        const ResAssetCallTableLayout* asset_ctb) {
    return asset_ctb->keyName;
}

[[maybe_unused]] bool isContainer(const ResourceAccessor*,
                                  const ResAssetCallTableLayout* asset_ctb) {
    return (static_cast<u16>(asset_ctb->flag) & 1u) != 0u;
}

[[maybe_unused]] const ResContainerParamLayout*
getContainer(const ResourceAccessor* self, const ResAssetCallTableLayout* asset_ctb) {
    if (isContainer(self, asset_ctb))
        return reinterpret_cast<const ResContainerParamLayout*>(
            static_cast<const void*>(asset_ctb->paramStartPos));
    return nullptr;
}

[[maybe_unused]] const sead::SafeString*
getCallTableTypeName(const ResourceAccessor* self, const ResAssetCallTableLayout* asset_ctb) {
#if BOTW_GUEST_LAYOUT
    auto* table = botw::guest_to_host<const sead::SafeString>(0x10597e44u);
#else
    static const sead::SafeString table[6]{};
#endif
    const ResContainerParamLayout* container = getContainer(self, asset_ctb);
    if (!container)
        return &table[5];

    const u32 type = container->type;
    switch (type) {
    case 0:
        return &table[0];
    case 1:
        return &table[1];
    case 2:
        return &table[2];
    case 3:
        return &table[3];
    case 4:
        return &table[4];
    default:
#if BOTW_GUEST_LAYOUT
        botw::abi::call<void>(0x03b9779cu, self, botw::guest_to_host<const char>(0x103c682cu),
                              static_cast<const char*>(asset_ctb->keyName), type);
#endif
        return &table[5];
    }
}

[[maybe_unused]] const u8* getResRandomCallTable(const ResourceAccessor* self,
                                                 const ResParamLayout* res_param) {
    const CommonResourceParamLayout* common = getCommonResourceParam(self);
    const u8* table = common->randomCallTable;
    if (!table)
        return nullptr;
    const u32 idx = static_cast<u32>(res_param->raw) & 0x00ffffffu;
    return table + (idx * 8u);
}

[[maybe_unused]] f32 getResParamValueFloat(const ResourceAccessor* self,
                                           const ResParamLayout* res_param,
                                           const UserInstance* user_instance) {
    const u32 raw = res_param->raw;
    const u32 ref_type = raw >> 24;
    switch (ref_type) {
    case 0: {
        const u32 bits = botw::abi::call<u32>(0x03b9806cu, self, res_param);
        const f32 val = std::bit_cast<f32>(bits);
        return static_cast<f32>(static_cast<f64>(val));
    }
    case 2: {
        const CommonResourceParamLayout* common = getCommonResourceParam(self);
        const u32 idx = raw & 0x00ffffffu;
        const u8* curve_base = common->curveCallTable;
        const u8* curve = curve_base + (idx * 20u);
        if (curve != nullptr)
            return botw::abi::call<f32>(0x03b9849cu, self, curve, user_instance);
        return 0.0f;
    }
    case 3: {
        const u8* rnd = getResRandomCallTable(self, res_param);
        if (rnd)
            return botw::abi::call<f32>(0x03b986c4u, self, rnd);
        return 0.0f;
    }
    case 6:
    case 7:
    case 8:
    case 9: {
        static constexpr f32 kPows[4] = {2.0f, 3.0f, 4.0f, 1.5f};
        const u8* rnd = getResRandomCallTable(self, res_param);
        if (rnd)
            return botw::abi::call<f32>(0x03b98744u, self, rnd, kPows[ref_type - 6u]);
        return 0.0f;
    }
    case 10:
    case 11:
    case 12:
    case 13: {
        static constexpr f32 kPows[4] = {2.0f, 3.0f, 4.0f, 1.5f};
        const u8* rnd = getResRandomCallTable(self, res_param);
        if (rnd)
            return botw::abi::call<f32>(0x03b98838u, self, rnd, kPows[ref_type - 10u]);
        return 0.0f;
    }
    case 14:
    case 15:
    case 16:
    case 17: {
        static constexpr f32 kPows[4] = {2.0f, 3.0f, 4.0f, 1.5f};
        const u8* rnd = getResRandomCallTable(self, res_param);
        if (rnd)
            return botw::abi::call<f32>(0x03b988d8u, self, rnd, kPows[ref_type - 14u]);
        return 0.0f;
    }
    default:
#if BOTW_GUEST_LAYOUT
        botw::abi::call<void>(0x03b9779cu, self, botw::guest_to_host<const char>(0x103c699cu),
                              ref_type);
#endif
        return 0.0f;
    }
}

} // namespace

BOTW_EXPORT(0x03b979d4, &getKeyName);
BOTW_EXPORT(0x03b979dc, &isContainer);
BOTW_EXPORT(0x03b979e8, &getContainer);

} // namespace xlink2
