// Verified against Wii U v208.
#include <limits>

#include "basis/seadTypes.h"
#include "botw/abi.h"

namespace uking::ui {

namespace {

constexpr u32 kXLinkCalcPreAddr = 0x03b9f39cu;
constexpr u32 kXLinkCalcPostAddr = 0x03b9f3f4u;
constexpr u32 kXLinkSetAnimFrameAddr = 0x03b9fb60u;
[[maybe_unused]] constexpr u32 kXLinkStartAnimAddr = 0x03b9faecu;
constexpr u32 kXLinkStopAnimAddr = 0x03b9fbc4u;
constexpr u32 kLayoutAnimGetMaxFrameAddr = 0x03c457dcu;

struct AnimSlot {
    gptr<u8> mAnim;
    BOTW_PAD(0x04, 0x04);
    u8 mActive;
    BOTW_PAD(0x09, 0x03);
};
BOTW_CHECK_SIZE(AnimSlot, 0x0c);

struct ScreenXLinkController {
    gptr<const void> mVtable;
    BOTW_PAD(0x04, 0x04);
    gptr<void> mUserInstance;
    BOTW_PAD(0x0c, 0x0c);
    gptr<AnimSlot> mAnimSlots;
    be<u16> mAnimCount;
    BOTW_PAD(0x1e, 0x02);
};
BOTW_CHECK_OFFSET(ScreenXLinkController, mUserInstance, 0x08);
BOTW_CHECK_OFFSET(ScreenXLinkController, mAnimSlots, 0x18);
BOTW_CHECK_OFFSET(ScreenXLinkController, mAnimCount, 0x1c);

[[maybe_unused]] void calcScreenXLink(ScreenXLinkController* self) {
    void* user = self->mUserInstance;
    botw::abi::call<void>(kXLinkCalcPreAddr, user);
    botw::abi::call<void>(kXLinkCalcPostAddr, user);
}

template <u32 Name0, u32 Name1, u32 Name2>
[[maybe_unused]] const char* getScreenXLinkActionName(const void* self, s32 slot, s32 kind) {
    (void)self;
    (void)slot;
#if BOTW_GUEST_LAYOUT
    if (kind == 0)
        return botw::guest_to_host<const char>(Name0);
    if (kind != 1)
        return botw::guest_to_host<const char>(Name1);
    return botw::guest_to_host<const char>(Name2);
#else
    (void)kind;
    return nullptr;
#endif
}

// Float to integer like the game's CPU: too large values stop at the largest integer.
inline s32 toFrame(f32 value) {
    if (value >= 2147483648.0f)
        return std::numeric_limits<s32>::max();
    if (!(value >= -2147483648.0f))
        return std::numeric_limits<s32>::min();
    return static_cast<s32>(value);
}

[[maybe_unused]] void updateScreenXLinkAnims(ScreenXLinkController* self) {
    const u16 count = static_cast<u16>(self->mAnimCount);
    if (count == 0)
        return;
    AnimSlot* slot = self->mAnimSlots;
    for (u32 i = 0; i < count; ++i, ++slot) {
        u8* anim = slot->mAnim;
        if (anim == nullptr)
            continue;
        if (*(anim + 0x10) != 0) {
            const f32 speed = *reinterpret_cast<const be<f32>*>(anim + 0x2c);
            s32 frame = 0;
            if (speed < 0.0f) {
                const u32 max_frame = botw::abi::call<u32>(kLayoutAnimGetMaxFrameAddr, anim);
                const f32 cur = *reinterpret_cast<const be<f32>*>(anim + 0x0c);
                frame = toFrame(static_cast<f32>(static_cast<f64>(max_frame)) - cur);
            } else {
                const f32 cur = *reinterpret_cast<const be<f32>*>(anim + 0x0c);
                frame = toFrame(cur);
            }
            if (slot->mActive != 0) {
                botw::abi::call<void>(kXLinkSetAnimFrameAddr,
                                      static_cast<void*>(self->mUserInstance), frame, i);
            } else {
#if BOTW_GUEST_LAYOUT
                const u32 vtbl = self->mVtable.raw();
                const u32 fn = *botw::guest_to_host<const be<u32>>(vtbl + 0x5cu);
                const f32 cur_speed = *reinterpret_cast<const be<f32>*>(anim + 0x2c);
                void* action_name = botw::abi::call<void*>(fn, self, 0, cur_speed < 0.0f ? 1 : 0);
                botw::abi::call<void>(kXLinkStartAnimAddr, static_cast<void*>(self->mUserInstance),
                                      action_name, frame, i);
#endif
            }
            slot->mActive = 1;
        } else if (slot->mActive != 0) {
            botw::abi::call<void>(kXLinkStopAnimAddr, static_cast<void*>(self->mUserInstance), i);
            slot->mActive = 0;
        }
    }
}

} // namespace

BOTW_EXPORT(0x02f3a160, &calcScreenXLink);
BOTW_EXPORT(0x02f3c074, &calcScreenXLink);
BOTW_EXPORT(0x02f436c8, &calcScreenXLink);
BOTW_EXPORT(0x02f4ae6c, &calcScreenXLink);
BOTW_EXPORT(0x02f4f40c, &calcScreenXLink);
BOTW_EXPORT(0x02f5ad78, &calcScreenXLink);
BOTW_EXPORT(0x02f6d264, &calcScreenXLink);
BOTW_EXPORT(0x02f6f56c, &calcScreenXLink);
BOTW_EXPORT(0x02f793e4, &calcScreenXLink);
BOTW_EXPORT(0x02f7c054, &calcScreenXLink);
BOTW_EXPORT(0x02f7dee8, &calcScreenXLink);
BOTW_EXPORT(0x02f83098, &calcScreenXLink);
BOTW_EXPORT(0x02f84778, &calcScreenXLink);
BOTW_EXPORT(0x02f85d34, &calcScreenXLink);
BOTW_EXPORT(0x02f86e3c, &calcScreenXLink);
BOTW_EXPORT(0x02f8a078, &calcScreenXLink);
BOTW_EXPORT(0x02f8bbdc, &calcScreenXLink);
BOTW_EXPORT(0x02f8cea8, &calcScreenXLink);
BOTW_EXPORT(0x02f8e2e4, &calcScreenXLink);
BOTW_EXPORT(0x02f901d0, &calcScreenXLink);
BOTW_EXPORT(0x02f92698, &calcScreenXLink);
BOTW_EXPORT(0x02f954bc, &calcScreenXLink);
BOTW_EXPORT(0x02f964c4, &calcScreenXLink);
BOTW_EXPORT(0x02f9877c, &calcScreenXLink);
BOTW_EXPORT(0x02f9a538, &calcScreenXLink);
BOTW_EXPORT(0x02f9c124, &calcScreenXLink);
BOTW_EXPORT(0x02f9da14, &calcScreenXLink);
BOTW_EXPORT(0x02f9e814, &calcScreenXLink);
BOTW_EXPORT(0x02f9f828, &calcScreenXLink);
BOTW_EXPORT(0x02fa37f0, &calcScreenXLink);
BOTW_EXPORT(0x02fa4c38, &calcScreenXLink);
BOTW_EXPORT(0x02fa5fe8, &calcScreenXLink);
BOTW_EXPORT(0x02fa744c, &calcScreenXLink);
BOTW_EXPORT(0x02fa9174, &calcScreenXLink);
BOTW_EXPORT(0x02faa404, &calcScreenXLink);
BOTW_EXPORT(0x02fab204, &calcScreenXLink);
BOTW_EXPORT(0x02fac0c0, &calcScreenXLink);
BOTW_EXPORT(0x02fae4ec, &calcScreenXLink);
BOTW_EXPORT(0x02fb7068, &calcScreenXLink);
BOTW_EXPORT(0x02fb9184, &calcScreenXLink);
BOTW_EXPORT(0x02fba55c, &calcScreenXLink);
BOTW_EXPORT(0x02fc6068, &calcScreenXLink);
BOTW_EXPORT(0x02fcba7c, &calcScreenXLink);
BOTW_EXPORT(0x02fcde3c, &calcScreenXLink);
BOTW_EXPORT(0x02fd1ed8, &calcScreenXLink);
BOTW_EXPORT(0x02fd381c, &calcScreenXLink);
BOTW_EXPORT(0x02fd54f8, &calcScreenXLink);
BOTW_EXPORT(0x02fd7c38, &calcScreenXLink);
BOTW_EXPORT(0x02fd8ff4, &calcScreenXLink);
BOTW_EXPORT(0x02fdd7b8, &calcScreenXLink);
BOTW_EXPORT(0x02fdee54, &calcScreenXLink);
BOTW_EXPORT(0x02fdfd94, &calcScreenXLink);
BOTW_EXPORT(0x02fe7938, &calcScreenXLink);
BOTW_EXPORT(0x02fe9350, &calcScreenXLink);
BOTW_EXPORT(0x02fead90, &calcScreenXLink);
BOTW_EXPORT(0x02ff9428, &calcScreenXLink);
BOTW_EXPORT(0x02ffca8c, &calcScreenXLink);
BOTW_EXPORT(0x02ffe354, &calcScreenXLink);
BOTW_EXPORT(0x03000568, &calcScreenXLink);
BOTW_EXPORT(0x030071c0, &calcScreenXLink);
BOTW_EXPORT(0x0300c7e8, &calcScreenXLink);
BOTW_EXPORT(0x0300d714, &calcScreenXLink);
BOTW_EXPORT(0x0300e530, &calcScreenXLink);
BOTW_EXPORT(0x0300fadc, &calcScreenXLink);
BOTW_EXPORT(0x03012c14, &calcScreenXLink);
BOTW_EXPORT(0x030157b4, &calcScreenXLink);
BOTW_EXPORT(0x0301a97c, &calcScreenXLink);
BOTW_EXPORT(0x0301ed30, &calcScreenXLink);
BOTW_EXPORT(0x03020aec, &calcScreenXLink);
BOTW_EXPORT(0x03022868, &calcScreenXLink);
BOTW_EXPORT(0x030281ac, &calcScreenXLink);
BOTW_EXPORT(0x0302ed64, &calcScreenXLink);
BOTW_EXPORT(0x030311ac, &calcScreenXLink);
BOTW_EXPORT(0x03038b44, &calcScreenXLink);
BOTW_EXPORT(0x0303d25c, &calcScreenXLink);
BOTW_EXPORT(0x0303ed10, &calcScreenXLink);
BOTW_EXPORT(0x03042ffc, &calcScreenXLink);
BOTW_EXPORT(0x030443e4, &calcScreenXLink);
BOTW_EXPORT(0x03060190, &calcScreenXLink);
BOTW_EXPORT(0x035ecbe8, &calcScreenXLink);
BOTW_EXPORT(0x035ed944, &calcScreenXLink);
BOTW_EXPORT(0x035ef1e8, &calcScreenXLink);
BOTW_EXPORT(0x035f1a40, &calcScreenXLink);
BOTW_EXPORT(0x035f3168, &calcScreenXLink);
BOTW_EXPORT(0x035f5e60, &calcScreenXLink);
BOTW_EXPORT(0x035f7074, &calcScreenXLink);
BOTW_EXPORT(0x035fa260, &calcScreenXLink);
BOTW_EXPORT(0x035fc4b0, &calcScreenXLink);
BOTW_EXPORT(0x03601ca0, &calcScreenXLink);
BOTW_EXPORT(0x036049c4, &calcScreenXLink);
BOTW_EXPORT(0x036086cc, &calcScreenXLink);
BOTW_EXPORT(0x0360c024, &calcScreenXLink);
BOTW_EXPORT(0x03615a08, &calcScreenXLink);
BOTW_EXPORT(0x02f3a498, (&getScreenXLinkActionName<0x1022a9a0u, 0x1022a994u, 0x1022a980u>));
BOTW_EXPORT(0x02f3c594, (&getScreenXLinkActionName<0x1022b21cu, 0x1022b210u, 0x1022b200u>));
BOTW_EXPORT(0x02f447ac, (&getScreenXLinkActionName<0x1022ba20u, 0x1022ba14u, 0x1022ba00u>));
BOTW_EXPORT(0x02f4ba70, (&getScreenXLinkActionName<0x1022cc58u, 0x1022cc4du, 0x1022cc10u>));
BOTW_EXPORT(0x02f4f5e0, (&getScreenXLinkActionName<0x1022d924u, 0x1022d918u, 0x1022d908u>));
BOTW_EXPORT(0x02f5bf80, (&getScreenXLinkActionName<0x1022e2dcu, 0x1022e2d1u, 0x1022e2a0u>));
BOTW_EXPORT(0x02f6e308, (&getScreenXLinkActionName<0x1022f308u, 0x1022f2fcu, 0x1022f2d8u>));
BOTW_EXPORT(0x02f6f744, (&getScreenXLinkActionName<0x102307fcu, 0x102307f0u, 0x102307e0u>));
BOTW_EXPORT(0x02f7ab38, (&getScreenXLinkActionName<0x10230eccu, 0x10230ec0u, 0x10230ea8u>));
BOTW_EXPORT(0x02f7c234, (&getScreenXLinkActionName<0x1023235cu, 0x10232350u, 0x10232340u>));
BOTW_EXPORT(0x02f7e5a8, (&getScreenXLinkActionName<0x10232a7cu, 0x10232a70u, 0x10232a60u>));
BOTW_EXPORT(0x02f8393c, (&getScreenXLinkActionName<0x10233234u, 0x10233228u, 0x10233218u>));
BOTW_EXPORT(0x02f84960, (&getScreenXLinkActionName<0x10233d7cu, 0x10233d70u, 0x10233d60u>));
BOTW_EXPORT(0x02f860c0, (&getScreenXLinkActionName<0x1023441cu, 0x10234410u, 0x10234400u>));
BOTW_EXPORT(0x02f8701c, (&getScreenXLinkActionName<0x10234b5cu, 0x10234b50u, 0x10234b40u>));
BOTW_EXPORT(0x02f8a26c, (&getScreenXLinkActionName<0x10235244u, 0x10235238u, 0x10235228u>));
BOTW_EXPORT(0x02f8bfa8, (&getScreenXLinkActionName<0x10235c2cu, 0x10235c20u, 0x10235c10u>));
BOTW_EXPORT(0x02f8d3e4, (&getScreenXLinkActionName<0x102365b4u, 0x102365a8u, 0x10236598u>));
BOTW_EXPORT(0x02f8e4c8, (&getScreenXLinkActionName<0x10236d3cu, 0x10236d30u, 0x10236d20u>));
BOTW_EXPORT(0x02f90508, (&getScreenXLinkActionName<0x102373f8u, 0x102373ecu, 0x102373d8u>));
BOTW_EXPORT(0x02f92c24, (&getScreenXLinkActionName<0x10237cecu, 0x10237ce0u, 0x10237cd0u>));
BOTW_EXPORT(0x02f956ac, (&getScreenXLinkActionName<0x10238724u, 0x10238718u, 0x10238708u>));
BOTW_EXPORT(0x02f966ac, (&getScreenXLinkActionName<0x1023901cu, 0x10239010u, 0x10239000u>));
BOTW_EXPORT(0x02f9895c, (&getScreenXLinkActionName<0x102396c4u, 0x102396b8u, 0x10239698u>));
BOTW_EXPORT(0x02f9aa84, (&getScreenXLinkActionName<0x10239dccu, 0x10239dc0u, 0x10239db0u>));
BOTW_EXPORT(0x02f9c458, (&getScreenXLinkActionName<0x1023a65cu, 0x1023a650u, 0x1023a640u>));
BOTW_EXPORT(0x02f9dbf0, (&getScreenXLinkActionName<0x1023ae84u, 0x1023ae78u, 0x1023ae68u>));
BOTW_EXPORT(0x02f9ea00, (&getScreenXLinkActionName<0x1023b554u, 0x1023b548u, 0x1023b538u>));
BOTW_EXPORT(0x02f9fa10, (&getScreenXLinkActionName<0x1023bbecu, 0x1023bbe0u, 0x1023bbd0u>));
BOTW_EXPORT(0x02fa3e6c, (&getScreenXLinkActionName<0x1023c2dcu, 0x1023c2d0u, 0x1023c2c0u>));
BOTW_EXPORT(0x02fa4e18, (&getScreenXLinkActionName<0x1023d314u, 0x1023d308u, 0x1023d2f8u>));
BOTW_EXPORT(0x02fa639c, (&getScreenXLinkActionName<0x1023d9c4u, 0x1023d9b8u, 0x1023d9a8u>));
BOTW_EXPORT(0x02fa762c, (&getScreenXLinkActionName<0x1023e11cu, 0x1023e110u, 0x1023e100u>));
BOTW_EXPORT(0x02fa94ac, (&getScreenXLinkActionName<0x1023e7e0u, 0x1023e7d4u, 0x1023e7c0u>));
BOTW_EXPORT(0x02faa5f0, (&getScreenXLinkActionName<0x1023f08cu, 0x1023f080u, 0x1023f070u>));
BOTW_EXPORT(0x02fab3f0, (&getScreenXLinkActionName<0x1023f75cu, 0x1023f750u, 0x1023f740u>));
BOTW_EXPORT(0x02fac2ac, (&getScreenXLinkActionName<0x1023fdfcu, 0x1023fdf0u, 0x1023fde0u>));
BOTW_EXPORT(0x02fae898, (&getScreenXLinkActionName<0x1024049cu, 0x10240490u, 0x10240480u>));
BOTW_EXPORT(0x02fb7c8c, (&getScreenXLinkActionName<0x10240d18u, 0x10240d0cu, 0x10240cc0u>));
BOTW_EXPORT(0x02fb9364, (&getScreenXLinkActionName<0x10241abcu, 0x10241ab0u, 0x10241aa0u>));
BOTW_EXPORT(0x02fba73c, (&getScreenXLinkActionName<0x102421b4u, 0x102421a8u, 0x10242198u>));
BOTW_EXPORT(0x02fc6e58, (&getScreenXLinkActionName<0x102429f0u, 0x102429e4u, 0x102429a8u>));
BOTW_EXPORT(0x02fcc31c, (&getScreenXLinkActionName<0x1024395cu, 0x10243950u, 0x10243938u>));
BOTW_EXPORT(0x02fce174, (&getScreenXLinkActionName<0x102444c0u, 0x102444b4u, 0x102444a0u>));
BOTW_EXPORT(0x02fd24b4, (&getScreenXLinkActionName<0x10244dbcu, 0x10244db0u, 0x10244da0u>));
BOTW_EXPORT(0x02fd3bcc, (&getScreenXLinkActionName<0x102457ccu, 0x102457c0u, 0x102457a8u>));
BOTW_EXPORT(0x02fd56ec, (&getScreenXLinkActionName<0x10245f2cu, 0x10245f20u, 0x10245f08u>));
BOTW_EXPORT(0x02fd833c, (&getScreenXLinkActionName<0x102468c4u, 0x102468b8u, 0x102468a8u>));
BOTW_EXPORT(0x02fd91dc, (&getScreenXLinkActionName<0x10247234u, 0x10247228u, 0x10247218u>));
BOTW_EXPORT(0x02fddea4, (&getScreenXLinkActionName<0x102478e4u, 0x102478d8u, 0x102478c8u>));
BOTW_EXPORT(0x02fdf030, (&getScreenXLinkActionName<0x102482fcu, 0x102482f0u, 0x102482e0u>));
BOTW_EXPORT(0x02fdff68, (&getScreenXLinkActionName<0x1024899cu, 0x10248990u, 0x10248980u>));
BOTW_EXPORT(0x02fe7ec4, (&getScreenXLinkActionName<0x10249118u, 0x1024910cu, 0x102490f8u>));
BOTW_EXPORT(0x02fe9524, (&getScreenXLinkActionName<0x10249b54u, 0x10249b48u, 0x10249b38u>));
BOTW_EXPORT(0x02feb310, (&getScreenXLinkActionName<0x1024a274u, 0x1024a268u, 0x1024a258u>));
BOTW_EXPORT(0x02ff9c00, (&getScreenXLinkActionName<0x1024ab6cu, 0x1024ab60u, 0x1024ab28u>));
BOTW_EXPORT(0x02ffd33c, (&getScreenXLinkActionName<0x1024bcf0u, 0x1024bce4u, 0x1024bcb8u>));
BOTW_EXPORT(0x02ffe53c, (&getScreenXLinkActionName<0x1024c854u, 0x1024c848u, 0x1024c838u>));
BOTW_EXPORT(0x030008a0, (&getScreenXLinkActionName<0x1024cf2cu, 0x1024cf20u, 0x1024cf08u>));
BOTW_EXPORT(0x03007840, (&getScreenXLinkActionName<0x1024da7cu, 0x1024da70u, 0x1024da38u>));
BOTW_EXPORT(0x0300c9d4, (&getScreenXLinkActionName<0x1024efc8u, 0x1024efbcu, 0x1024efa8u>));
BOTW_EXPORT(0x0300d8f4, (&getScreenXLinkActionName<0x1024f6bcu, 0x1024f6b0u, 0x1024f6a0u>));
BOTW_EXPORT(0x0300e70c, (&getScreenXLinkActionName<0x1024fd64u, 0x1024fd58u, 0x1024fd48u>));
BOTW_EXPORT(0x0300fe7c, (&getScreenXLinkActionName<0x102503fcu, 0x102503f0u, 0x102503e0u>));
BOTW_EXPORT(0x03013198, (&getScreenXLinkActionName<0x10250c0cu, 0x10250c00u, 0x10250bf0u>));
BOTW_EXPORT(0x03015d28, (&getScreenXLinkActionName<0x102515a4u, 0x10251598u, 0x10251588u>));
BOTW_EXPORT(0x0301b234, (&getScreenXLinkActionName<0x10252034u, 0x10252028u, 0x10252018u>));
BOTW_EXPORT(0x0301f650, (&getScreenXLinkActionName<0x10252bb4u, 0x10252ba8u, 0x10252b98u>));
BOTW_EXPORT(0x03020cd4, (&getScreenXLinkActionName<0x10253594u, 0x10253588u, 0x10253578u>));
BOTW_EXPORT(0x03022a4c, (&getScreenXLinkActionName<0x10253c8cu, 0x10253c80u, 0x10253c70u>));
BOTW_EXPORT(0x0302903c, (&getScreenXLinkActionName<0x10254470u, 0x10254464u, 0x10254430u>));
BOTW_EXPORT(0x0302fd4c, (&getScreenXLinkActionName<0x102552f0u, 0x102552e4u, 0x102552d0u>));
BOTW_EXPORT(0x03031560, (&getScreenXLinkActionName<0x10256384u, 0x10256378u, 0x10256368u>));
BOTW_EXPORT(0x03039280, (&getScreenXLinkActionName<0x10256b34u, 0x10256b28u, 0x10256b18u>));
BOTW_EXPORT(0x0303dc98, (&getScreenXLinkActionName<0x10257600u, 0x102575f4u, 0x102575e0u>));
BOTW_EXPORT(0x0303f0c8, (&getScreenXLinkActionName<0x10257ff4u, 0x10257fe8u, 0x10257fd8u>));
BOTW_EXPORT(0x030433a8, (&getScreenXLinkActionName<0x10258704u, 0x102586f8u, 0x102586e8u>));
BOTW_EXPORT(0x030445c8, (&getScreenXLinkActionName<0x10259264u, 0x10259258u, 0x10259248u>));
BOTW_EXPORT(0x03060410, (&getScreenXLinkActionName<0x1025ac4cu, 0x1025ac40u, 0x1025ac30u>));
BOTW_EXPORT(0x035ecee8, (&getScreenXLinkActionName<0x102f2a9cu, 0x102f2a90u, 0x102f2a80u>));
BOTW_EXPORT(0x035edc48, (&getScreenXLinkActionName<0x102f307cu, 0x102f3070u, 0x102f3060u>));
BOTW_EXPORT(0x035ef69c, (&getScreenXLinkActionName<0x102f367cu, 0x102f3670u, 0x102f3660u>));
BOTW_EXPORT(0x035f2088, (&getScreenXLinkActionName<0x102f3cacu, 0x102f3ca0u, 0x102f3c90u>));
BOTW_EXPORT(0x035f345c, (&getScreenXLinkActionName<0x102f509cu, 0x102f5090u, 0x102f5080u>));
BOTW_EXPORT(0x035f63b4, (&getScreenXLinkActionName<0x102f5684u, 0x102f5678u, 0x102f5668u>));
BOTW_EXPORT(0x035f7374, (&getScreenXLinkActionName<0x102f6114u, 0x102f6108u, 0x102f60f8u>));
BOTW_EXPORT(0x035fa55c, (&getScreenXLinkActionName<0x102f6b74u, 0x102f6b68u, 0x102f6b58u>));
BOTW_EXPORT(0x035fcb00, (&getScreenXLinkActionName<0x102f715cu, 0x102f7150u, 0x102f7140u>));
BOTW_EXPORT(0x03601fa0, (&getScreenXLinkActionName<0x102f7d94u, 0x102f7d88u, 0x102f7d78u>));
BOTW_EXPORT(0x03604cd8, (&getScreenXLinkActionName<0x102f8a14u, 0x102f89f0u, 0x102f89d8u>));
BOTW_EXPORT(0x03608f10, (&getScreenXLinkActionName<0x102f8f74u, 0x102f8f68u, 0x102f8f58u>));
BOTW_EXPORT(0x0360c76c, (&getScreenXLinkActionName<0x102fa038u, 0x102fa02cu, 0x102fa000u>));
BOTW_EXPORT(0x036166b4, (&getScreenXLinkActionName<0x102fabecu, 0x102fabd0u, 0x102fabb8u>));
BOTW_EXPORT(0x02f39fcc, &updateScreenXLinkAnims);
BOTW_EXPORT(0x02f3bee0, &updateScreenXLinkAnims);
BOTW_EXPORT(0x02f43534, &updateScreenXLinkAnims);
BOTW_EXPORT(0x02f4acd8, &updateScreenXLinkAnims);
BOTW_EXPORT(0x02f4f278, &updateScreenXLinkAnims);
BOTW_EXPORT(0x02f5abe4, &updateScreenXLinkAnims);
BOTW_EXPORT(0x02f6d0d0, &updateScreenXLinkAnims);
BOTW_EXPORT(0x02f6f3d8, &updateScreenXLinkAnims);
BOTW_EXPORT(0x02f79250, &updateScreenXLinkAnims);
BOTW_EXPORT(0x02f7bec0, &updateScreenXLinkAnims);
BOTW_EXPORT(0x02f7dd54, &updateScreenXLinkAnims);
BOTW_EXPORT(0x02f82f04, &updateScreenXLinkAnims);
BOTW_EXPORT(0x02f845e4, &updateScreenXLinkAnims);
BOTW_EXPORT(0x02f85ba0, &updateScreenXLinkAnims);
BOTW_EXPORT(0x02f86ca8, &updateScreenXLinkAnims);
BOTW_EXPORT(0x02f89ee4, &updateScreenXLinkAnims);
BOTW_EXPORT(0x02f8ba48, &updateScreenXLinkAnims);
BOTW_EXPORT(0x02f8cd14, &updateScreenXLinkAnims);
BOTW_EXPORT(0x02f8e150, &updateScreenXLinkAnims);
BOTW_EXPORT(0x02f9003c, &updateScreenXLinkAnims);
BOTW_EXPORT(0x02f92504, &updateScreenXLinkAnims);
BOTW_EXPORT(0x02f95328, &updateScreenXLinkAnims);
BOTW_EXPORT(0x02f96330, &updateScreenXLinkAnims);
BOTW_EXPORT(0x02f985e8, &updateScreenXLinkAnims);
BOTW_EXPORT(0x02f9a3a4, &updateScreenXLinkAnims);
BOTW_EXPORT(0x02f9bf90, &updateScreenXLinkAnims);
BOTW_EXPORT(0x02f9d880, &updateScreenXLinkAnims);
BOTW_EXPORT(0x02f9e680, &updateScreenXLinkAnims);
BOTW_EXPORT(0x02f9f694, &updateScreenXLinkAnims);
BOTW_EXPORT(0x02fa365c, &updateScreenXLinkAnims);
BOTW_EXPORT(0x02fa4aa4, &updateScreenXLinkAnims);
BOTW_EXPORT(0x02fa5e54, &updateScreenXLinkAnims);
BOTW_EXPORT(0x02fa72b8, &updateScreenXLinkAnims);
BOTW_EXPORT(0x02fa8fe0, &updateScreenXLinkAnims);
BOTW_EXPORT(0x02faa270, &updateScreenXLinkAnims);
BOTW_EXPORT(0x02fab070, &updateScreenXLinkAnims);
BOTW_EXPORT(0x02fabf2c, &updateScreenXLinkAnims);
BOTW_EXPORT(0x02fae358, &updateScreenXLinkAnims);
BOTW_EXPORT(0x02fb6ed4, &updateScreenXLinkAnims);
BOTW_EXPORT(0x02fb8ff0, &updateScreenXLinkAnims);
BOTW_EXPORT(0x02fba3c8, &updateScreenXLinkAnims);
BOTW_EXPORT(0x02fc5ed4, &updateScreenXLinkAnims);
BOTW_EXPORT(0x02fcb8e8, &updateScreenXLinkAnims);
BOTW_EXPORT(0x02fcdca8, &updateScreenXLinkAnims);
BOTW_EXPORT(0x02fd1d44, &updateScreenXLinkAnims);
BOTW_EXPORT(0x02fd3688, &updateScreenXLinkAnims);
BOTW_EXPORT(0x02fd5364, &updateScreenXLinkAnims);
BOTW_EXPORT(0x02fd7aa4, &updateScreenXLinkAnims);
BOTW_EXPORT(0x02fd8e60, &updateScreenXLinkAnims);
BOTW_EXPORT(0x02fdd624, &updateScreenXLinkAnims);
BOTW_EXPORT(0x02fdecc0, &updateScreenXLinkAnims);
BOTW_EXPORT(0x02fdfc00, &updateScreenXLinkAnims);
BOTW_EXPORT(0x02fe77a4, &updateScreenXLinkAnims);
BOTW_EXPORT(0x02fe91bc, &updateScreenXLinkAnims);
BOTW_EXPORT(0x02feabfc, &updateScreenXLinkAnims);
BOTW_EXPORT(0x02ff9294, &updateScreenXLinkAnims);
BOTW_EXPORT(0x02ffc8f8, &updateScreenXLinkAnims);
BOTW_EXPORT(0x02ffe1c0, &updateScreenXLinkAnims);
BOTW_EXPORT(0x030003d4, &updateScreenXLinkAnims);
BOTW_EXPORT(0x0300702c, &updateScreenXLinkAnims);
BOTW_EXPORT(0x0300c654, &updateScreenXLinkAnims);
BOTW_EXPORT(0x0300d580, &updateScreenXLinkAnims);
BOTW_EXPORT(0x0300e39c, &updateScreenXLinkAnims);
BOTW_EXPORT(0x0300f948, &updateScreenXLinkAnims);
BOTW_EXPORT(0x03012a80, &updateScreenXLinkAnims);
BOTW_EXPORT(0x03015620, &updateScreenXLinkAnims);
BOTW_EXPORT(0x0301a7e8, &updateScreenXLinkAnims);
BOTW_EXPORT(0x0301eb9c, &updateScreenXLinkAnims);
BOTW_EXPORT(0x03020958, &updateScreenXLinkAnims);
BOTW_EXPORT(0x030226d4, &updateScreenXLinkAnims);
BOTW_EXPORT(0x03028018, &updateScreenXLinkAnims);
BOTW_EXPORT(0x0302ebd0, &updateScreenXLinkAnims);
BOTW_EXPORT(0x03031018, &updateScreenXLinkAnims);
BOTW_EXPORT(0x030389b0, &updateScreenXLinkAnims);
BOTW_EXPORT(0x0303d0c8, &updateScreenXLinkAnims);
BOTW_EXPORT(0x0303eb7c, &updateScreenXLinkAnims);
BOTW_EXPORT(0x03042e68, &updateScreenXLinkAnims);
BOTW_EXPORT(0x03044250, &updateScreenXLinkAnims);
BOTW_EXPORT(0x0305fffc, &updateScreenXLinkAnims);
BOTW_EXPORT(0x035eca54, &updateScreenXLinkAnims);
BOTW_EXPORT(0x035ed7b0, &updateScreenXLinkAnims);
BOTW_EXPORT(0x035ef054, &updateScreenXLinkAnims);
BOTW_EXPORT(0x035f18ac, &updateScreenXLinkAnims);
BOTW_EXPORT(0x035f2fd4, &updateScreenXLinkAnims);
BOTW_EXPORT(0x035f5ccc, &updateScreenXLinkAnims);
BOTW_EXPORT(0x035f6ee0, &updateScreenXLinkAnims);
BOTW_EXPORT(0x035fa0cc, &updateScreenXLinkAnims);
BOTW_EXPORT(0x035fc31c, &updateScreenXLinkAnims);
BOTW_EXPORT(0x03601b0c, &updateScreenXLinkAnims);
BOTW_EXPORT(0x03604830, &updateScreenXLinkAnims);
BOTW_EXPORT(0x03608538, &updateScreenXLinkAnims);
BOTW_EXPORT(0x0360be90, &updateScreenXLinkAnims);
BOTW_EXPORT(0x03615874, &updateScreenXLinkAnims);

} // namespace uking::ui
