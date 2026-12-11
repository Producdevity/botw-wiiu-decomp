// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorHorseSlipBehavior.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct SlipParamView {
    BOTW_PAD(0x00, 0x04);
    be<f32> mVal04;
    BOTW_PAD(0x08, 0x04);
    be<f32> mVal0c;
    be<f32> mVal10;
};
BOTW_CHECK_OFFSET(SlipParamView, mVal04, 0x04);
BOTW_CHECK_OFFSET(SlipParamView, mVal0c, 0x0c);
BOTW_CHECK_OFFSET(SlipParamView, mVal10, 0x10);

struct HorseSub24View {
    gptr<const be<u32>> mVtable;
    BOTW_PAD(0x04, 0x9c);
    be<f32> mValA0;
};
BOTW_CHECK_OFFSET(HorseSub24View, mValA0, 0xa0);

struct HorseCtrlView {
    BOTW_PAD(0x00, 0x24);
    gptr<HorseSub24View> mSub24;
};
BOTW_CHECK_OFFSET(HorseCtrlView, mSub24, 0x24);
struct HorseActorLeaveView {
    BOTW_PAD(0x00, 0xe8);
    gptr<const be<u32>> mVtable;
    BOTW_PAD(0xec, 0x2a8);
    gptr<void> mModelBind;
};
BOTW_CHECK_OFFSET(HorseActorLeaveView, mVtable, 0xe8);
BOTW_CHECK_OFFSET(HorseActorLeaveView, mModelBind, 0x394);

struct SafeStringRaw {
    gptr<const u8> mStringTop;
    gptr<const be<u32>> mVtable;
};
BOTW_CHECK_SIZE(SafeStringRaw, 0x08);
#endif
} // namespace

HorseSlipBehavior* HorseSlipBehavior::construct(HorseSlipBehavior* self, const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        self = botw::abi::call<HorseSlipBehavior*>(kOperatorNew,
                                                   static_cast<u32>(sizeof(HorseSlipBehavior)));
    if (self) {
        botw::abi::call<void>(kBehaviorCtor, self, arg);
        self->mVtable = gptr<const void>::from_raw(0x102ab1f0u);
        for (s32 i = 0; i < 14; ++i)
            self->mParams[i] = 0u;
        self->mTimerA = 0.0f;
        self->mTimerB = 0.0f;
    }
    return self;
#else
    (void)arg;
    return self;
#endif
}

void HorseSlipBehavior::enter() {
#if BOTW_GUEST_LAYOUT
    if (auto* ctrl = botw::abi::call<HorseCtrlView*>(0x037966a8u, static_cast<void*>(mActor))) {
        botw::abi::call<void>(0x03448a5cu, ctrl, 1u);
        const auto* p0 = botw::guest_to_host<const be<f32>>(static_cast<u32>(mParams[0]));
        botw::abi::call<void>(0x0344a420u, ctrl, static_cast<f32>(*p0));

        auto* s1 = botw::abi::call<SlipParamView*>(0x03456f8cu, static_cast<void*>(ctrl->mSub24));
        s1->mVal0c = *botw::guest_to_host<const be<f32>>(static_cast<u32>(mParams[10]));
        auto* s2 = botw::abi::call<SlipParamView*>(0x03456f8cu, static_cast<void*>(ctrl->mSub24));
        s2->mVal10 = *botw::guest_to_host<const be<f32>>(static_cast<u32>(mParams[11]));
        auto* s3 = botw::abi::call<SlipParamView*>(0x03456f8cu, static_cast<void*>(ctrl->mSub24));
        s3->mVal04 = *botw::guest_to_host<const be<f32>>(static_cast<u32>(mParams[12]));

        auto* sub = static_cast<HorseSub24View*>(ctrl->mSub24);
        auto* guard = botw::guest_to_host<be<u32>>(0x10492da8u);
        auto* rtti = botw::guest_to_host<be<u32>>(0x10492da4u);
        if (static_cast<u32>(*guard) == 0u) {
            *guard = 1u;
            *rtti = 0x102ab08cu;
        }
        if (sub) {
            const u32 check_fn = static_cast<u32>(sub->mVtable[0x54 / 4]);
            if (botw::abi::call<s32>(check_fn, sub, rtti) != 0)
                sub->mValA0 = *botw::guest_to_host<const be<f32>>(static_cast<u32>(mParams[6]));
        }
    }
    const f32 init_timer = static_cast<f32>(*botw::guest_to_host<const be<f32>>(0x102ab0bcu));
    mTimerA = init_timer;
    mTimerB = init_timer;
#endif
}

void HorseSlipBehavior::leave() {
#if BOTW_GUEST_LAYOUT
    if (void* ctrl = botw::abi::call<void*>(0x037966a8u, static_cast<void*>(mActor)))
        botw::abi::call<void>(0x03448a5cu, ctrl, 0u);
    auto* actor = reinterpret_cast<HorseActorLeaveView*>(static_cast<void*>(mActor));
    auto* cur_as =
        botw::abi::call<SafeStringRaw*>(0x0370e458u, static_cast<void*>(actor->mModelBind), 0u, 0u);
    const u32 term_c1 = static_cast<u32>(cur_as->mVtable[7]);
    botw::abi::call<void>(term_c1, cur_as);
    const u32 term_c2 = static_cast<u32>(cur_as->mVtable[7]);
    botw::abi::call<void>(term_c2, cur_as);

    auto* slip_as = botw::guest_to_host<SafeStringRaw>(0x1054d698u);
    const u32 term_s = static_cast<u32>(slip_as->mVtable[7]);
    const auto lhs_ptr = cur_as->mStringTop;
    botw::abi::call<void>(term_s, slip_as);

    bool equal = false;
    if (lhs_ptr.raw() == slip_as->mStringTop.raw()) {
        equal = true;
    } else {
        const u8* lhs = static_cast<const u8*>(cur_as->mStringTop);
        const u8* rhs = static_cast<const u8*>(slip_as->mStringTop);
        const u8 nul = *botw::guest_to_host<const u8>(0x10263a00u);
        for (u32 i = 0; i < 0x80001u; ++i) {
            const u8 c1 = lhs[i];
            const u8 c2 = rhs[i];
            if (c1 != c2)
                break;
            if (c1 == nul) {
                equal = true;
                break;
            }
        }
    }
    if (!equal)
        return;
    const u32 get_sub = static_cast<u32>(actor->mVtable[0x41c / 4]);
    if (auto* sub = botw::abi::call<u8*>(get_sub, actor))
        botw::abi::call<void>(0x032fe034u, sub + 8, botw::guest_to_host<void>(0x1054d6a0u), 0u);
#endif
}

BOTW_EXPORT(0x032dedd0, &HorseSlipBehavior::construct);
BOTW_EXPORT(0x032deeb4, &HorseSlipBehavior::enter);
BOTW_EXPORT(0x032df85c, &HorseSlipBehavior::leave);

} // namespace uking::behavior
