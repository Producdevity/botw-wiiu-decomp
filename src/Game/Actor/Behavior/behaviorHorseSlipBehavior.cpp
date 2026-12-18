// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorHorseSlipBehavior.h"

#include "Game/Actor/Action/actionCommon.h"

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

bool safeStringEqualsRaw(SafeStringRaw* lhs_s, SafeStringRaw* rhs_s) {
    botw::abi::call<void>(static_cast<u32>(lhs_s->mVtable[7]), lhs_s);
    botw::abi::call<void>(static_cast<u32>(lhs_s->mVtable[7]), lhs_s);
    const auto lhs_ptr = lhs_s->mStringTop;
    botw::abi::call<void>(static_cast<u32>(rhs_s->mVtable[7]), rhs_s);
    if (lhs_ptr.raw() == rhs_s->mStringTop.raw())
        return true;
    const u8* lhs = static_cast<const u8*>(lhs_s->mStringTop);
    const u8* rhs = static_cast<const u8*>(rhs_s->mStringTop);
    const u8 nul = *botw::guest_to_host<const u8>(0x10263a00u);
    for (u32 i = 0; i < 0x80001u; ++i) {
        const u8 c1 = lhs[i];
        const u8 c2 = rhs[i];
        if (c1 != c2)
            return false;
        if (c1 == nul)
            return true;
    }
    return false;
}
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

void HorseSlipBehavior::calc() {
#if BOTW_GUEST_LAYOUT
    using namespace uking::action::detail;
    auto* actor = reinterpret_cast<HorseActorLeaveView*>(static_cast<void*>(mActor));
    void* model_bind = static_cast<void*>(actor->mModelBind);
    void* sub = vcallAt<void*>(actor, 0xe8, 0x41c);
    void* rb = botw::abi::call<void*>(0x037966a8u, static_cast<void*>(mActor));
    if (!model_bind || !sub || !rb)
        return;

    if (readGlobal<u32>(0x1048688cu) == 0u) {
        writeGlobal<u32>(0x1048688cu, 1u);
        writeGlobal<u32>(0x104868f0u, 0x102ab0acu);
    }
    void* horse = mActor.get();
    if (horse != nullptr && vcallAt<s32>(horse, 0xe8, 0x0c, globalPtr(0x104868f0u)) != 0) {
        const u16 bits = readField<u16>(horse, 0x7b4);
        botw::abi::call<void>(0x03448a5cu, rb, static_cast<u32>((bits >> 10) & 1u));
    }

    const f32 p8 = readField<f32>(botw::guest_to_host<void>(static_cast<u32>(mParams[8])), 0x00);
    const f32 slope = readField<f32>(sub, 0x12c);
    f32 rate = (slope - p8) / (1.0f - p8);
    if (rate < 0.0f) {
        const f32 p9 =
            readField<f32>(botw::guest_to_host<void>(static_cast<u32>(mParams[9])), 0x00);
        rate *= p9;
    }

    botw::abi::call<void>(0x0379241cu, &mTimerA, rate);
    f32 timer_a = static_cast<f32>(mTimerA);
    if (timer_a < 0.0f) {
        timer_a = 0.0f;
        mTimerA = 0.0f;
    }

    const f32 thresh =
        readField<f32>(botw::guest_to_host<void>(static_cast<u32>(mParams[7])), 0x00);
    auto* slip_as = botw::guest_to_host<SafeStringRaw>(0x1054d698u);
    if (!(timer_a < thresh) && rate > 0.0f) {
        auto* cur_as = botw::abi::call<SafeStringRaw*>(0x0370e458u, model_bind, 0u, 0u);
        if (!safeStringEqualsRaw(cur_as, slip_as))
            botw::abi::call<void>(0x032fe034u, fieldPtr(sub, 0x08), slip_as, 0u);
        const f32 p5 =
            readField<f32>(botw::guest_to_host<void>(static_cast<u32>(mParams[5])), 0x00);
        botw::abi::call<void>(0x0344a420u, rb, p5);
        mTimerA = 0.0f;
    } else {
        const bool is_sliding = (readField<u32>(sub, 0x00) & (1u << 13)) != 0u;
        auto* cur_as = botw::abi::call<SafeStringRaw*>(0x0370e458u, model_bind, 0u, 0u);
        if (is_sliding) {
            auto* alt_as = botw::guest_to_host<SafeStringRaw>(0x1054d620u);
            if (safeStringEqualsRaw(cur_as, alt_as)) {
                const f32 p5 =
                    readField<f32>(botw::guest_to_host<void>(static_cast<u32>(mParams[5])), 0x00);
                botw::abi::call<void>(0x0344a420u, rb, p5);
                mTimerA = 0.0f;
            } else {
                botw::abi::call<void>(0x032defccu, this, rb, sub);
            }
        } else {
            if (safeStringEqualsRaw(cur_as, slip_as))
                botw::abi::call<void>(0x032fe034u, fieldPtr(sub, 0x08), globalPtr(0x1054d6a0u), 0u);
            botw::abi::call<void>(0x032defccu, this, rb, sub);
        }
    }

    u32 gear = readField<u8>(sub, 0x0f);
    if (gear == 0u)
        gear = readField<u8>(sub, 0x0d);
    if (static_cast<s32>(gear) > 2) {
        mTimerB = 0.0f;
        return;
    }

    if ((readField<u32>(sub, 0x00) & (1u << 13)) == 0u) {
        if (botw::abi::call<s32>(0x032df098u, this, rb) == 0) {
            mTimerB = 0.0f;
            return;
        }
    }

    botw::abi::call<void>(0x0379241cu, &mTimerB, 1.0f);
    const f32 limit =
        readField<f32>(botw::guest_to_host<void>(static_cast<u32>(mParams[13])), 0x00);
    if (!(static_cast<f32>(mTimerB) < limit)) {
        botw::GuestLocal<be<s32>> next_gear(1);
        botw::GuestLocal<be<s32>> slip_mode(3);
        botw::abi::call<void>(0x032e0decu, sub, next_gear.ptr(), slip_mode.ptr(), 30.0f);
    }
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
BOTW_EXPORT(0x032df3ac, &HorseSlipBehavior::calc);
BOTW_EXPORT(0x032df85c, &HorseSlipBehavior::leave);

} // namespace uking::behavior
