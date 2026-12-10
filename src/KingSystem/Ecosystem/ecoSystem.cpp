// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"

namespace ksys::eco {

struct EcoTrait {
    be<s32> type;
    be<s32> param;
    be<s32> min;
    be<s32> max;
};
BOTW_CHECK_SIZE(EcoTrait, 0x10);

struct EcoTraitsResult {
    EcoTrait traits[3];
    be<u32> count;
};
BOTW_CHECK_OFFSET(EcoTraitsResult, count, 0x30);

class Ecosystem {
  public:
    void getEcoTraitsByNum(s32 area_num, EcoTraitsResult* out) const;

    BOTW_PAD(0x000, 0x104);
    gptr<void> mFieldMapAreaIter;
    be<s32> mFieldMapAreaCount;
};
BOTW_CHECK_OFFSET(Ecosystem, mFieldMapAreaIter, 0x104);
BOTW_CHECK_OFFSET(Ecosystem, mFieldMapAreaCount, 0x108);

void Ecosystem::getEcoTraitsByNum(s32 area_num, EcoTraitsResult* out) const {
#if BOTW_GUEST_LAYOUT
    constexpr u32 kByamlIterCtor = 0x0396bd98u;
    constexpr u32 kByamlTryGetIterByIndex = 0x0396c904u;
    constexpr u32 kByamlTryGetIterByKey = 0x0396c2bcu;
    constexpr u32 kByamlGetSize = 0x0396ce3cu;
    constexpr u32 kByamlTryGetIntByKey = 0x0396c450u;

    out->count = 0;
    if (area_num < 0 || area_num >= static_cast<s32>(mFieldMapAreaCount))
        return;

    struct ByamlIterStorage {
        u8 data[0x08];
    };
    botw::GuestLocal<ByamlIterStorage> area_iter;
    botw::abi::call<void>(kByamlIterCtor, area_iter.ptr());
    if (botw::abi::call<u32>(kByamlTryGetIterByIndex, mFieldMapAreaIter.get(), area_iter.ptr(),
                             area_num) == 0) {
        return;
    }

    botw::GuestLocal<ByamlIterStorage> traits_iter;
    botw::abi::call<void>(kByamlIterCtor, traits_iter.ptr());
    if (botw::abi::call<u32>(kByamlTryGetIterByKey, area_iter.ptr(), traits_iter.ptr(),
                             botw::guest_to_host<const char>(0x102a4528u)) == 0) {
        return;
    }

    const s32 num_traits = botw::abi::call<s32>(kByamlGetSize, traits_iter.ptr());
    for (s32 i = 0; i < num_traits; ++i) {
        botw::GuestLocal<ByamlIterStorage> entry_iter;
        botw::abi::call<void>(kByamlIterCtor, entry_iter.ptr());
        if (botw::abi::call<u32>(kByamlTryGetIterByIndex, traits_iter.ptr(), entry_iter.ptr(), i) ==
            0) {
            continue;
        }

        const u32 idx = static_cast<u32>(out->count);
        out->count = idx + 1u;
        EcoTrait* dst = idx < 3u ? &out->traits[idx] : &out->traits[0];
        dst->type = -1;
        dst->param = -1;
        dst->min = -1;
        dst->max = -1;

        botw::abi::call<u32>(kByamlTryGetIntByKey, entry_iter.ptr(), &dst->type,
                             botw::guest_to_host<const char>(0x102a4534u));
        botw::abi::call<u32>(kByamlTryGetIntByKey, entry_iter.ptr(), &dst->param,
                             botw::guest_to_host<const char>(0x102a4548u));
        botw::abi::call<u32>(kByamlTryGetIntByKey, entry_iter.ptr(), &dst->min,
                             botw::guest_to_host<const char>(0x102a4514u));
        botw::abi::call<u32>(kByamlTryGetIntByKey, entry_iter.ptr(), &dst->max,
                             botw::guest_to_host<const char>(0x102a451cu));
    }
#else
    (void)area_num;
    (void)out;
#endif
}

BOTW_EXPORT(0x032af454, &Ecosystem::getEcoTraitsByNum);

} // namespace ksys::eco
