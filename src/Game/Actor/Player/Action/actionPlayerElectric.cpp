// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerElectric.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

namespace {

struct ElectricEffectNode {
    BOTW_PAD(0x00, 0x0c);
    be<u32> mGen{};
    gptr<void> mEmitter{};
    gptr<const be<u32>> mIndexPtr{};
};
BOTW_CHECK_OFFSET(ElectricEffectNode, mGen, 0x0c);
BOTW_CHECK_OFFSET(ElectricEffectNode, mEmitter, 0x10);
BOTW_CHECK_OFFSET(ElectricEffectNode, mIndexPtr, 0x14);

struct ElectricSubObjView {
    BOTW_PAD(0x00, 0x1a1);
    be<u8> mFlag1a1{};
};
BOTW_CHECK_OFFSET(ElectricSubObjView, mFlag1a1, 0x1a1);

struct ElectricPlayerView {
    BOTW_PAD(0x00, 0x388);
    gptr<void> mSub388{};
    BOTW_PAD(0x38c, 0x08);
    gptr<void> mSub394{};
    BOTW_PAD(0x398, 0x844 - 0x398);
    be<u32> mFlags844{};
    BOTW_PAD(0x848, 0x1700 - 0x848);
    be<u32> mField1700{};
    BOTW_PAD(0x1704, 0x1d6c - 0x1704);
    gptr<void> mEffectHandle{};
    be<u32> mEffectGen{};
    BOTW_PAD(0x1d74, 0x1e7c - 0x1d74);
    u8 mSub1e7c[0x10]{};
};
BOTW_CHECK_OFFSET(ElectricPlayerView, mSub388, 0x388);
BOTW_CHECK_OFFSET(ElectricPlayerView, mSub394, 0x394);
BOTW_CHECK_OFFSET(ElectricPlayerView, mFlags844, 0x844);
BOTW_CHECK_OFFSET(ElectricPlayerView, mField1700, 0x1700);
BOTW_CHECK_OFFSET(ElectricPlayerView, mEffectHandle, 0x1d6c);
BOTW_CHECK_OFFSET(ElectricPlayerView, mSub1e7c, 0x1e7c);

struct ElectricPair {
    be<u32> mWord0{};
    be<u32> mWord4{};
};
BOTW_CHECK_SIZE(ElectricPair, 0x08);

} // namespace

bool PlayerElectric::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fef0u, 0x10490f94u, 0x101cdf94u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101cdf84u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101cdf44u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101cdf34u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101cdf24u>>(type);
}

void PlayerElectric::loadParams_() {
    getStaticParam(&mJumpSpeedF_s, "JumpSpeedF");
    getStaticParam(&mJumpHeight_s, "JumpHeight");
}

void PlayerElectric::calc_() {
    u8 val_1 = detail::readField<u8>(detail::ptrOf(mActor), 0x12a8);
    if (val_1 == 0) {
        detail::writeField<f32>(detail::ptrOf(mActor), 0x1ae8, 0.0f);
        detail::writeField<f32>(detail::ptrOf(mActor), 0x1ae4, 0.0f);
        botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
        u32 res_2 = botw::abi::call<u32>(0x02d8e888u, detail::ptrOf(mActor));
        if (res_2 == 0) {
            botw::abi::call<void>(0x02ddfcbcu, detail::ptrOf(mActor));
            return;
        }
        u16 val_3 = detail::readField<u16>(detail::ptrOf(mActor), 0x1e7c);
        if ((val_3 & 0x10u) != 0u) {
            return;
        }
        detail::setFinished(this);
        return;
    } else {
        u32 res_4 = botw::abi::call<u32>(0x02d82148u, detail::ptrOf(mActor));
        if (res_4 == 0) {
            botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
            u32 res_5 = botw::abi::call<u32>(0x02d8e888u, detail::ptrOf(mActor));
            if (res_5 == 0) {
                botw::abi::call<void>(0x02ddfcbcu, detail::ptrOf(mActor));
                return;
            }
            u16 val_6 = detail::readField<u16>(detail::ptrOf(mActor), 0x1e7c);
            if ((val_6 & 0x10u) != 0u) {
                return;
            }
            detail::setFinished(this);
            return;
        } else {
            detail::vcallAt<void>(detail::fieldPtr(detail::ptrOf(mActor), 0x1e7c), 0xc, 0x6c, 4u);
            botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
            u32 res_7 = botw::abi::call<u32>(0x02d8e888u, detail::ptrOf(mActor));
            if (res_7 == 0) {
                botw::abi::call<void>(0x02ddfcbcu, detail::ptrOf(mActor));
                return;
            }
            u16 val_8 = detail::readField<u16>(detail::ptrOf(mActor), 0x1e7c);
            if ((val_8 & 0x10u) != 0u) {
                return;
            }
            detail::setFinished(this);
            return;
        }
    }
}

void PlayerElectric::leave_() {
    auto* player = reinterpret_cast<ElectricPlayerView*>(detail::ptrOf(mActor));
    player->mFlags844 = static_cast<u32>(player->mFlags844) & ~0x00100000u;

    if (botw::abi::call<u32>(0x02d8e888u, detail::ptrOf(mActor)) != 0u) {
        player = reinterpret_cast<ElectricPlayerView*>(detail::ptrOf(mActor));
        detail::vcallAt<void>(player->mSub1e7c, 0x0c, 0x6c, 4u);
    }

    if (botw::abi::call<u32>(0x02d8e888u, detail::ptrOf(mActor)) != 0u) {
        botw::abi::call<void>(0x02d8e920u, detail::ptrOf(mActor));
        player = reinterpret_cast<ElectricPlayerView*>(detail::ptrOf(mActor));
        auto* eff = reinterpret_cast<ElectricEffectNode*>(detail::ptrOf(player->mEffectHandle));
        if (eff != nullptr && static_cast<u32>(eff->mGen) == static_cast<u32>(player->mEffectGen)) {
            void* emitter = detail::ptrOf(eff->mEmitter);
            const void* fmt = detail::globalPtr(0x101cdfc0u);
            botw::abi::call<void>(0x03b9f470u, emitter, fmt,
                                  static_cast<u32>(*detail::ptrOf(eff->mIndexPtr)));
            auto* eff2 =
                reinterpret_cast<ElectricEffectNode*>(detail::ptrOf(player->mEffectHandle));
            botw::abi::call<void>(0x03ba12a8u, emitter, eff2, fmt,
                                  static_cast<u32>(*detail::ptrOf(eff2->mIndexPtr)));
            botw::abi::call<void>(0x03b95ad8u, detail::ptrOf(player->mEffectHandle), -1);
        }
    }

    void* obj = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x3fc);
    if (detail::readGlobal<u32>(0x10490214u) == 0u) {
        detail::writeGlobal<u32>(0x10490214u, 1u);
        detail::writeGlobal<u32>(0x10490518u, 0x101cdfa4u);
    }
    if (obj != nullptr &&
        detail::vcallAt<u32>(obj, 0x1c, 0x0c, detail::globalPtr(0x10490518u)) != 0u) {
        reinterpret_cast<ElectricSubObjView*>(obj)->mFlag1a1 = 0;
    }

    const auto* src_pair = detail::globalPtr<const ElectricPair>(0x101cdf1cu);
    botw::GuestLocal<ElectricPair> pair{};
    pair->mWord0 = static_cast<u32>(src_pair->mWord0);
    pair->mWord4 = static_cast<u32>(src_pair->mWord4);
    player = reinterpret_cast<ElectricPlayerView*>(detail::ptrOf(mActor));
    if ((botw::abi::call<u32>(0x03712d8cu, detail::ptrOf(player->mSub394), 1u, 1u, pair.ptr()) &
         0xffu) == 1u) {
        botw::abi::call<void>(0x02d4b3d4u, detail::ptrOf(mActor), 1u);
    }

    if (void* body = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor)); body != nullptr) {
        player = reinterpret_cast<ElectricPlayerView*>(detail::ptrOf(mActor));
        botw::abi::call<void>(0x0344a830u, body, static_cast<u32>(player->mField1700));
    }

    player = reinterpret_cast<ElectricPlayerView*>(detail::ptrOf(mActor));
    void* ret = detail::vcallAt<void*>(detail::ptrOf(player->mSub388), 0x04, 0x44);
    detail::vcallAt<void>(ret, 0x00, 0x54, 0u, 0u);
}

BOTW_EXPORT(0x02c89b68, &PlayerElectric::calc_);
BOTW_EXPORT(0x02c89c40, &PlayerElectric::leave_);
BOTW_EXPORT(0x02c89e48, &PlayerElectric::loadParams_);
BOTW_EXPORT(0x02c8a914, &PlayerElectric::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c8aa54, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02c894e0, &constructActionWithPad<PlayerElectric, 0x101ce214u, 0x02c6430cu, 0x4u>);

} // namespace uking::action
