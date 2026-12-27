// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionHorseDie.h"

#include <bit>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actorCastView.h"
#include "Game/Actor/messageHelpers.h"

namespace uking::action {

namespace {

struct HorseDieActorView {
    BOTW_PAD(0x00, 0x73c);
    be<f32> mVal73c{};
    BOTW_PAD(0x740, 0x28);
    be<u8> mFlags768{};
    BOTW_PAD(0x769, 0x317);
    u8 mSubA80[0x4]{};
};
BOTW_CHECK_OFFSET(HorseDieActorView, mVal73c, 0x73c);
BOTW_CHECK_OFFSET(HorseDieActorView, mFlags768, 0x768);
BOTW_CHECK_OFFSET(HorseDieActorView, mSubA80, 0xa80);

struct HorseDieCompView {
    BOTW_PAD(0x00, 0x100);
    be<u32> mFlags100{};
};
BOTW_CHECK_OFFSET(HorseDieCompView, mFlags100, 0x100);

} // namespace

void HorseDie::calc_() {
#if BOTW_GUEST_LAYOUT
    const u32 uninit_frame_bits = detail::readGlobal<u32>(botw_guest_sp - 72u);
#else
    const u32 uninit_frame_bits = 0u;
#endif
    void* actor = detail::ptrOf(mActor);
    if (detail::readPtr(actor, 0xfc) == nullptr) {
        if (const void* map_obj = detail::readPtr(actor, 0x4fc)) {
            (void)detail::readField<u32>(map_obj, 0x00);
        }
    }

    if (auto* sub =
            dynamicCastActor<u8, 0x1048688cu, 0x104868f0u, 0x1006bb30u>(detail::ptrOf(mActor))) {
        detail::writeField<u16>(sub, 0x7b4,
                                static_cast<u16>(detail::readField<u16>(sub, 0x7b4) | 0x20u));
    }

    botw::abi::call<void>(0x0383ec68u, detail::ptrOf(mActor), 0x1fu, 1u, 0u);
    void* cur_actor = detail::ptrOf(mActor);
    void* target = detail::readPtr(detail::readPtr(cur_actor, 0x3a0), 0x58);
    void* phys = botw::abi::call<void*>(0x037966a8u, cur_actor);
    const f32 const_a = detail::readGlobal<f32>(0x1006bb54u);

    if (target == nullptr) {
        if (phys != nullptr && botw::abi::call<u32>(0x03449cb8u, phys) != 0u) {
            botw::abi::call<void>(0x0344a078u, phys);
            detail::writeField<u32>(phys, 0xe8, detail::readField<u32>(phys, 0xe8) & ~8u);
        }
    } else {
        botw::GuestLocal<sead::SafeString> empty_str(detail::globalPtr<const char>(0x10263a00u));
        botw::GuestLocal<ksys::act::ai::GhsPmf> pmf{};
        detail::writeField<u32>(pmf.ptr(), 0x0, detail::readGlobal<u32>(0x1006bae8u));
        detail::writeField<u32>(pmf.ptr(), 0x4, detail::readGlobal<u32>(0x1006baecu));
        const u32 event_res =
            botw::abi::call<u32>(0x0370f324u, detail::readPtr(detail::ptrOf(mActor), 0x394), 0x23u,
                                 empty_str.ptr(), 0u, 0u, pmf.ptr(), 1u);
        s32 as_idx = detail::readField<s32>(this, 0x24);
        const f32 const_b = detail::readGlobal<f32>(0x1006bb58u);
        if (event_res == 0u) {
            if (as_idx >= 0) {
                botw::abi::call<void>(0x034c3c64u, detail::readPtr(detail::ptrOf(mActor), 0x3a0),
                                      as_idx, const_b);
            } else if (phys != nullptr && botw::abi::call<u32>(0x03449cb8u, phys) != 0u) {
                void* horse_unit = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x424);
                botw::abi::call<void>(0x03309c1cu, horse_unit,
                                      detail::readPtr(detail::ptrOf(mActor), 0x394), phys);
            }
        } else if (as_idx >= 0) {
            void* a = detail::ptrOf(mActor);
            const s32 as_done =
                botw::abi::call<s32>(0x0370e3bcu, detail::readPtr(a, 0x394), 0u, 0u);
            void* ai_ctrl = detail::readPtr(a, 0x3a0);
            if (as_done == 0) {
                const f32 denom = detail::readField<f32>(this, 0x28);
                const f32 ratio = (std::bit_cast<f32>(uninit_frame_bits) / denom) - const_a;
                botw::abi::call<void>(0x034c3c64u, ai_ctrl, as_idx, ratio);
            } else {
                botw::abi::call<void>(0x034c3c64u, ai_ctrl, as_idx, const_b);
            }
        } else {
            botw::GuestLocal<sead::SafeString> key(detail::globalPtr<const char>(0x1006bb68u));
            as_idx = botw::abi::call<s32>(0x034c3a18u,
                                          detail::readPtr(detail::ptrOf(mActor), 0x3a0), key.ptr());
            detail::writeField<s32>(this, 0x24, as_idx);
            if (as_idx >= 0) {
                if (phys != nullptr) {
                    botw::abi::call<void>(0x0344a078u, phys);
                    detail::writeField<u32>(phys, 0xe8, detail::readField<u32>(phys, 0xe8) & ~8u);
                }
                botw::abi::call<void>(0x03798d40u, detail::ptrOf(mActor));
                botw::abi::call<void>(0x0380f834u, target, static_cast<s32>(-1),
                                      detail::readGlobal<f32>(0x1006bb50u));
                botw::abi::call<void>(0x034c1ca8u, detail::readPtr(detail::ptrOf(mActor), 0x3a0),
                                      as_idx);
                botw::abi::call<void>(0x034c3c64u, detail::readPtr(detail::ptrOf(mActor), 0x3a0),
                                      as_idx, const_a);
                detail::writeField<u32>(this, 0x28, uninit_frame_bits);
            }
        }
    }

    const bool check_stable = detail::readBool(*detail::ptrOf(mCheckIfStable_s));
    const bool flag2c = detail::readField<u8>(this, 0x2c) != 0u;
    if (check_stable ||
        (!flag2c && botw::abi::call<s32>(0x0370e3bcu, detail::readPtr(detail::ptrOf(mActor), 0x394),
                                         0u, 0u) != 0)) {
        botw::abi::call<void>(0x0379241cu, detail::fieldPtr(this, 0x20), const_a);
    }

    const s32 dying_frames = static_cast<s32>(*detail::ptrOf(mDyingFrames_s));
    const f32 dying_frames_f = static_cast<f32>(static_cast<f64>(dying_frames));
    if (detail::readField<f32>(this, 0x20) > dying_frames_f) {
        botw::abi::call<void>(0x0227eee4u, this);
    }
    detail::writeField<u8>(this, 0x2c, 0u);
}

void HorseDie::leave_() {
    if (auto* horse = dynamicCastActor<HorseDieActorView, 0x10487250u, 0x1048724cu, 0x1006bb40u>(
            detail::ptrOf(mActor))) {
        botw::abi::call<void>(0x02b0bc7cu, horse->mSubA80);
        horse->mVal73c = 0.10000000149011612f;
        horse->mFlags768 = static_cast<u8>((static_cast<u8>(horse->mFlags768) & ~8u) | 0x10u);
    }
    botw::abi::call<void>(0x02c1a484u, detail::ptrOf(mActor));
    if (auto* phys = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor))) {
        botw::abi::call<void>(0x0344a064u, phys);
    }
    botw::abi::call<void>(0x0339bd58u, detail::ptrOf(mActor));
    if (auto* comp = detail::vcallAt<HorseDieCompView*>(detail::ptrOf(mActor), 0xe8, 0x41c)) {
        comp->mFlags100 = static_cast<u32>(comp->mFlags100) & ~0x200u;
    }
}

bool HorseDie::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489420u, 0x10489424u, 0x1006bb10u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1006bb00u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1006baf0u>>(type);
}

bool HorseDie::init_(sead::Heap* heap) { return true; }

void HorseDie::loadParams_() {
    getStaticParam(&mDyingFrames_s, "DyingFrames");
    getStaticParam(&mCheckIfStable_s, "CheckIfStable");
    getStaticParam(&mASName_s, "ASName");
}

bool HorseDie::handleMessage_(const ksys::Message* message) {
    constexpr u32 kResurrectMessage = 0x0380001cu;
    constexpr u32 kResurrect = 0x0227eee4u;
    if (actor::getMessageType(message) != kResurrectMessage)
        return false;
    botw::abi::call<void>(kResurrect, this);
    return true;
}

BOTW_EXPORT(0x0227f64c, &HorseDie::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0227f708, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0227ed4c, &HorseDie::init_);
BOTW_EXPORT(0x0227ef68, &HorseDie::calc_);
BOTW_EXPORT(0x0227f328, &HorseDie::leave_);
BOTW_EXPORT(0x0227f458, &HorseDie::loadParams_);
BOTW_EXPORT(0x0227f4ec, &HorseDie::handleMessage_);

} // namespace uking::action
