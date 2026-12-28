// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiRemainsWaterBulletController.h"

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"
#include "Game/Actor/Action/actionCommon.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

struct FixedToken32 {
    gptr<char> stringTop{};
    be<u32> vtable{};
    be<s32> bufferSize{};
    char buf[32]{};
};

s32 calcSafeStringLength(const char* s) {
    s32 len = 0;
    while (s[len] != '\0') {
        ++len;
        if (len > 0x80000)
            return 0;
    }
    return len;
}

void parseBulletCounts(const sead::SafeString& src_param, be<s32> (&dst)[4]) {
    if (src_param.cstr()[0] == '\0')
        return;

    botw::GuestLocal<FixedToken32> token;
    token->stringTop = token->buf;
    token->vtable = 0x10263950u;
    token->bufferSize = 32;
    botw::abi::call<void>(0x030b0fbcu, token.ptr());
    token->buf[0] = '\0';
    token->vtable = 0x10149204u;

    botw::GuestLocal<sead::SafeString> src(src_param.cstr());
    botw::GuestLocal<sead::SafeString> delim(rodataStr<0x101492dcu>(","));

    virtualCall<void>(src.ptr(), 0x4u, 2);
    const s32 end_pos = calcSafeStringLength(src->cstr()) + 1;
    s32 cur_pos = 0;
    s32 idx = 0;

    while (cur_pos != end_pos) {
        virtualCall<void>(src.ptr(), 0x4u, 2);
        const s32 cur_len = calcSafeStringLength(src->cstr());
        if (cur_pos >= 0 && cur_pos <= cur_len) {
            virtualCall<void>(token.ptr(), 0x4u, 2);
            const s32 max_chars = static_cast<s32>(token->bufferSize) - 1;
            char* out = rawPtr(token->stringTop);
            s32 out_len = 0;
            s32 scan_pos = cur_pos;
            s32 next_pos = cur_pos + 1;
            while (out_len <= max_chars) {
                const char ch = src->cstr()[scan_pos];
                if (ch == '\0')
                    break;
                virtualCall<void>(delim.ptr(), 0x4u, 2);
                const char* d = delim->cstr();
                bool is_delim = false;
                for (u32 k = 0; k <= 0x80000u; ++k) {
                    if (d[k] == '\0')
                        break;
                    if (d[k] == ch) {
                        is_delim = true;
                        break;
                    }
                }
                if (is_delim)
                    break;
                out[out_len++] = ch;
                ++scan_pos;
                ++next_pos;
            }
            if (out_len <= max_chars) {
                out[out_len] = '\0';
                cur_pos = next_pos;
            }
        }

        if (rawPtr(token->stringTop)[0] != '\0') {
            botw::GuestLocal<be<s32>> parsed;
            if (botw::abi::call<u32>(0x030b3e18u, parsed.ptr(), token.ptr(), -1) != 0u) {
                const s32 val = static_cast<s32>(*parsed.ptr());
                if (static_cast<u32>(idx) < 4u)
                    dst[idx] = val;
                else
                    dst[0] = val;
            }
        }
        ++idx;
        if (idx >= 4)
            break;
    }
}

} // namespace

RemainsWaterBulletController*
RemainsWaterBulletController::construct(RemainsWaterBulletController* self, const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<RemainsWaterBulletController*>(kOperatorNew, 0x224u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(kAiCtor, self, arg);
    self->mVtable = gptr<const void>::from_raw(0x101494bcu);

    const u32 f_zero = static_cast<u32>(botw::global_at<be<u32>, 0x101492ccu>());
    fieldAt<be<u32>>(self, 0x20u) = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    fieldAt<be<u32>>(self, 0x24u) = f_zero;
    fieldAt<be<u32>>(self, 0x28u) = f_zero;
    fieldAt<be<u32>>(self, 0x2cu) = f_zero;

    for (u32 off = 0x30u; off <= 0x40u; off += 4u)
        fieldAt<be<u32>>(self, off) = 0u;
    for (u32 off = 0x44u; off <= 0x5cu; off += 8u) {
        fieldAt<be<u32>>(self, off) = 0x10263a00u;
        fieldAt<be<u32>>(self, off + 4u) = 0x10263910u;
    }
    fieldAt<be<u32>>(self, 0x64u) = 0u;
    fieldAt<be<u32>>(self, 0x68u) = 0u;
    fieldAt<be<u32>>(self, 0x6cu) = 0u;

    botw::abi::call<void>(0x0420cbd8u, reinterpret_cast<u8*>(self) + 0x90u, 5u, 0x1cu, 0x02868240u);
    botw::abi::call<void>(0x0420cbd8u, reinterpret_cast<u8*>(self) + 0x11cu, 5u, 0x1cu,
                          0x02868240u);

    auto* arr1a8 = reinterpret_cast<u8*>(self) + 0x1a8u;
    fieldAt<be<u32>>(arr1a8, 0x0u) = 0u;
    fieldAt<be<u32>>(arr1a8, 0x4u) = 0u;
    fieldAt<be<u32>>(arr1a8, 0x8u) = 0u;
    botw::abi::call<void>(0x0308ea24u, arr1a8, 10u, arr1a8 + 0x0cu);

    auto* arr1dc = reinterpret_cast<u8*>(self) + 0x1dcu;
    fieldAt<be<u32>>(arr1dc, 0x0u) = 0u;
    fieldAt<be<u32>>(arr1dc, 0x4u) = 0u;
    fieldAt<be<u32>>(arr1dc, 0x8u) = 0u;
    botw::abi::call<void>(0x0308ea24u, arr1dc, 1u, arr1dc + 0x0cu);

    fieldAt<be<u32>>(self, 0x1ecu) = f_zero;
    fieldAt<be<u32>>(self, 0x1f0u) = f_zero;
    fieldAt<be<u32>>(self, 0x1f4u) = f_zero;

    const u32 f_min = static_cast<u32>(botw::global_at<be<u32>, 0x101492d0u>());
    const u32 f_max = static_cast<u32>(botw::global_at<be<u32>, 0x101492d4u>());
    fieldAt<be<u32>>(self, 0x1f8u) = f_min;
    fieldAt<be<u32>>(self, 0x1fcu) = f_min;
    fieldAt<be<u32>>(self, 0x200u) = f_min;
    fieldAt<be<u32>>(self, 0x204u) = f_max;
    fieldAt<be<u32>>(self, 0x208u) = f_max;
    fieldAt<be<u32>>(self, 0x20cu) = f_max;

    fieldAt<be<u32>>(self, 0x210u) = 0u;
    fieldAt<be<u32>>(self, 0x214u) = 0u;
    fieldAt<be<u32>>(self, 0x218u) = f_zero;
    fieldAt<be<u32>>(self, 0x21cu) = f_zero;
    fieldAt<be<u32>>(self, 0x220u) = static_cast<u32>(botw::global_at<be<u32>, 0x101492d8u>());
    return self;
#else
    (void)arg;
    return self;
#endif
}

bool RemainsWaterBulletController::init_(sead::Heap* heap) {
    (void)heap;
    for (u32 i = 0; i < 4u; ++i)
        mChaseBulletCounts[i] = 1;
    for (u32 i = 0; i < 4u; ++i)
        mExplodeBulletCounts[i] = 1;

    parseBulletCounts(mChaseBulletNum_s, mChaseBulletCounts);
    parseBulletCounts(mExplodeBulletNum_s, mExplodeBulletCounts);
    return true;
}

bool RemainsWaterBulletController::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d774u, 0x1048d770u, 0x1014923cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101491c4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101491b4u>>(type);
}

void RemainsWaterBulletController::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    fieldAt<be<s32>>(this, 0x1DC) = 0;
    fieldAt<be<f32>>(this, 0x21C) = 0.0f;
    fieldAt<be<f32>>(this, 0x218) = 0.0f;
    fieldAt<be<f32>>(this, 0x220) = -1.0f;
    fieldAt<be<s32>>(this, 0x1A8) = 0;

    const auto& width = *mInsideAreaWidth_s;
    const auto& center = *mInsideAreaCenter_s;
    const f32 hx = static_cast<f32>(width.x) * 0.5f;
    const f32 hy = static_cast<f32>(width.y) * 0.5f;
    const f32 hz = static_cast<f32>(width.z) * 0.5f;
    fieldAt<be<f32>>(this, 0x1F8) = static_cast<f32>(center.x) - hx;
    fieldAt<be<f32>>(this, 0x1FC) = static_cast<f32>(center.y) - hy;
    fieldAt<be<f32>>(this, 0x200) = static_cast<f32>(center.z) - hz;
    fieldAt<be<f32>>(this, 0x204) = static_cast<f32>(center.x) + hx;
    fieldAt<be<f32>>(this, 0x208) = static_cast<f32>(center.y) + hy;
    fieldAt<be<f32>>(this, 0x20C) = static_cast<f32>(center.z) + hz;

    botw::abi::call<void>(0x028657a0u, this);
    if (botw::abi::call<bool>(0x02e1aeecu, 0))
        botw::abi::call<void>(0x02865a98u, this);
    else
        botw::abi::call<void>(0x02865afcu, this);
}

void RemainsWaterBulletController::calc_() {
    botw::abi::call<void>(0x028657a0u, this);

    void* info = botw::abi::call<void*>(0x02864fd4u, this);
    if (info == nullptr)
        return;

    if (detail::readField<u8>(info, 0x18) != 0u) {
        botw::abi::call<void>(0x02865c54u, this, -1);
        detail::writeField<u8>(info, 0x18, 0u);
        botw::abi::call<void>(0x02865afcu, this);
        return;
    }

    u32 state = detail::readField<u32>(this, 0x210);
    const u32 info_state = detail::readField<u32>(info, 0x1c);
    if (state != info_state) {
        botw::abi::call<void>(0x02865c54u, this, -1);
        state = detail::readField<u32>(info, 0x1c);
        detail::writeField<u32>(this, 0x210, state);
    }
    if (static_cast<s32>(state) < 4)
        botw::abi::call<void>(0x02865f5cu, this);

    ksys::act::ai::ActionBase* child = vcallGetCurrentChild();
    if (child->callVirtual<u32>(0x2cu) == 0u && child->callVirtual<u32>(0x24u) == 0u) {
        if (child->callVirtual<u32>(0x34u) == 0u)
            return;

        botw::GuestLocal<sead::SafeString> key_9380(sead::SafeString::fromGuestAddr(0x10149380u));
        if (botw::abi::call<u32>(0x037b82e8u, this, key_9380.ptr()) != 0u) {
            botw::abi::call<void>(0x0286726cu, this, 0u);
            return;
        }

        botw::GuestLocal<sead::SafeString> key_9390(sead::SafeString::fromGuestAddr(0x10149390u));
        if (botw::abi::call<u32>(0x037b82e8u, this, key_9390.ptr()) == 0u)
            return;

        const f32 eps = detail::readGlobal<f32>(0x101492e0u);
        if (detail::readField<f32>(this, 0x24) > eps)
            botw::abi::call<void>(0x03125264u, detail::fieldPtr(this, 0x20));

        botw::abi::call<void>(0x02866d64u, this);

        const u32 neg_one_bits = detail::readGlobal<u32>(0x101492d8u);
        if (!(detail::readField<f32>(this, 0x24) > eps)) {
            const s32 step = detail::readField<s32>(this, 0x214);
            const bool should_fire =
                step < 0 || (step == 0 && detail::readField<u8>(info, 0x14) != 0u &&
                             detail::readField<u8>(info, 0x17) == 0u);
            if (should_fire && botw::abi::call<u32>(0x028673c4u, this) != 0u) {
                const u32 sec_bits =
                    detail::readField<u32>(detail::ptrOf(mSecondBulletTimer_s), 0x0);
                detail::writeField<u32>(this, 0x2c, neg_one_bits);
                detail::writeField<u32>(this, 0x24, sec_bits);
                detail::writeField<u32>(this, 0x28, sec_bits);
                detail::writeField<s32>(this, 0x214, step + 1);
            }
        }

        if (detail::readField<s32>(this, 0x214) == 1 && detail::readField<u32>(this, 0x1dc) == 0u) {
            detail::writeField<u32>(this, 0x214, 0u);
            const u32 first_bits = detail::readField<u32>(detail::ptrOf(mFirstBulletTimer_s), 0x0);
            detail::writeField<u32>(this, 0x2c, neg_one_bits);
            detail::writeField<u32>(this, 0x24, first_bits);
            detail::writeField<u32>(this, 0x28, first_bits);
        }

        if (botw::abi::call<u32>(0x028675a8u, this) == 0u)
            botw::abi::call<void>(0x02865a98u, this);
    } else {
        botw::GuestLocal<sead::SafeString> key_9380(sead::SafeString::fromGuestAddr(0x10149380u));
        if (botw::abi::call<u32>(0x037b82e8u, this, key_9380.ptr()) != 0u) {
            if (botw::abi::call<u32>(0x0286726cu, this, 0u) == 0u)
                botw::abi::call<void>(0x02865afcu, this);
            return;
        }

        botw::GuestLocal<sead::SafeString> key_9390(sead::SafeString::fromGuestAddr(0x10149390u));
        if (botw::abi::call<u32>(0x037b82e8u, this, key_9390.ptr()) != 0u) {
            botw::abi::call<void>(0x028671bcu, this);
            return;
        }

        botw::GuestLocal<sead::SafeString> key_93b0(sead::SafeString::fromGuestAddr(0x101493b0u));
        if (botw::abi::call<u32>(0x037b82e8u, this, key_93b0.ptr()) != 0u) {
            botw::abi::call<void>(0x02865a98u, this);
            return;
        }

        botw::GuestLocal<sead::SafeString> key_93a0(sead::SafeString::fromGuestAddr(0x101493a0u));
        if (botw::abi::call<u32>(0x037b82e8u, this, key_93a0.ptr()) != 0u) {
            botw::abi::call<void>(0x0286726cu, this, 1u);
            return;
        }

        botw::abi::call<void>(0x028671bcu, this);
    }
}

void RemainsWaterBulletController::leave_() {
    botw::abi::call<void>(0x028650bcu, this, -1);
    botw::abi::call<void>(0x02865c54u, this, -1);
    fieldAt<be<s32>>(this, 0x1A8) = 0;
    fieldAt<be<s32>>(this, 0x1DC) = 0;
}

void RemainsWaterBulletController::loadParams_() {
    getStaticParam(&mInsideAreaRadius_s, "InsideAreaRadius");
    getStaticParam(&mFirstBulletTimer_s, "FirstBulletTimer");
    getStaticParam(&mSecondBulletTimer_s, "SecondBulletTimer");
    getStaticParam(&mNextBulletTimerSuccess_s, "NextBulletTimerSuccess");
    getStaticParam(&mNextBulletTimerFail_s, "NextBulletTimerFail");
    getStaticParam(&mChaseBulletNum_s, "ChaseBulletNum");
    getStaticParam(&mExplodeBulletNum_s, "ExplodeBulletNum");
    getStaticParam(&mChaseBulletActorName_s, "ChaseBulletActorName");
    getStaticParam(&mExplodeBulletActorName_s, "ExplodeBulletActorName");
    getStaticParam(&mInsideAreaCenter_s, "InsideAreaCenter");
    getStaticParam(&mInsideAreaWidth_s, "InsideAreaWidth");
    getAITreeVariable(&mRemainsWaterBattleInfo_a, "RemainsWaterBattleInfo");
}

BOTW_EXPORT(0x02864cec, &RemainsWaterBulletController::construct);
BOTW_EXPORT(0x02865268, &RemainsWaterBulletController::init_);
BOTW_EXPORT(0x02865b60, &RemainsWaterBulletController::enter_);
BOTW_EXPORT(0x028676b0, &RemainsWaterBulletController::calc_);
BOTW_EXPORT(0x02867a8c, &RemainsWaterBulletController::leave_);
BOTW_EXPORT(0x02867ad4, &RemainsWaterBulletController::loadParams_);
BOTW_EXPORT(0x028684ac, &RemainsWaterBulletController::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
