// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerCalmHorseDown.h"

#include "Game/Actor/Action/actionCommon.h"
#include "KingSystem/ActorSystem/actBaseProc.h"

namespace uking::action {

namespace {

struct CalmHorseCtrlView {
    BOTW_PAD(0x00, 0x548);
    u8 mSub548[4]{};
};
BOTW_CHECK_OFFSET(CalmHorseCtrlView, mSub548, 0x548);

} // namespace

void PlayerCalmHorseDown::calc_() {
    const s32 step = detail::readField<s32>(this, 0x20) + 1;
    detail::writeField<s32>(this, 0x20, step);
    if (step <= 1)
        return;
    if (step == 2)
        botw::abi::call<void>(0x02c6689cu, this);

    void* horse = botw::abi::call<void*>(0x0330c2b0u, detail::ptrOf(mActor));
    void* mgr_root = detail::readGlobalPtr(0x1046cd00u);
    void* mgr = detail::readPtr(mgr_root, 0x90);
    void* comp =
        (horse != nullptr && mgr != nullptr) ? detail::vcallAt<void*>(horse, 0xe8, 0x41c) : nullptr;
    if (comp == nullptr) {
        setFailed();
        return;
    }

    void* actor_as = detail::readPtr(detail::ptrOf(mActor), 0x394);
    if (detail::vcallAt<s32>(comp, 0xfc, 0x13c) == 0) {
        void* rider = detail::vcallAt<void*>(comp, 0xfc, 0x144);
        if (rider != nullptr) {
            botw::GuestLocal<sead::SafeString> msg_name{};
            detail::writeField<u32>(msg_name.ptr(), 0x0, detail::readGlobal<u32>(0x101c9370u));
            detail::writeField<u32>(msg_name.ptr(), 0x4, detail::readGlobal<u32>(0x101c9374u));
            if (botw::abi::call<s32>(0x0370f4fcu, actor_as, 0x25u, 0u, msg_name.ptr(), 1u) != 0) {
                botw::abi::call<void>(0x0378a24cu, rider, 0u);
            } else {
                botw::abi::call<void>(0x0378dce8u, detail::fieldPtr(rider, 0x548),
                                      detail::ptrOf(mActor), 0u);
                static_cast<ksys::act::BaseProc*>(rider)->wakeUp(0u);
            }
        }
    }

    const s32 state = botw::abi::call<s32>(0x0330c764u, actor_as);
    const u8 flags = detail::readField<u8>(this, 0xb);
    if (state != 0) {
        detail::writeField<u8>(this, 0xb, static_cast<u8>(flags & 0xfbu));
        return;
    }
    detail::writeField<u8>(this, 0xb, static_cast<u8>(flags | 0x04u));

    void* horse_sub = detail::readPtr(detail::readPtr(horse, 0x39c), 0x78);
    const u32 count = detail::readField<u32>(horse_sub, 0x240);
    void* entries = detail::readPtr(horse_sub, 0x244);
    if (count > 0x34u)
        entries = detail::fieldPtr(entries, 0xd0);
    const s32 horse_state = detail::readField<s32>(detail::readPtr(entries, 0), 0x2c);

    botw::GuestLocal<sead::SafeString> anim_name{};
    detail::writeField<u32>(anim_name.ptr(), 0x0, detail::readGlobal<u32>(0x10514a1cu));
    detail::writeField<u32>(anim_name.ptr(), 0x4, sead::SafeString::kWiiUVtable);

    void* horse_as = detail::readPtr(horse, 0x394);
    auto* cur_horse_as = botw::abi::call<sead::SafeString*>(0x0370e458u, horse_as, 0u, 0u);
    const f32 blend_zero = detail::readGlobal<f32>(0x101c93a8u);
    const f32 timer_rate = detail::readGlobal<f32>(0x101c93b4u);
    bool is_special_as = false;
    s32 mgr_result = 0;

    if (const auto* target_a = detail::globalPtr<const sead::SafeString>(0x1054d620u);
        target_a != nullptr && cur_horse_as->isEqual(*target_a)) {
        is_special_as = true;
        botw::abi::call<void>(0x030b0cb8u, anim_name.ptr(), detail::globalPtr(0x10514a2cu));
        botw::abi::call<void>(0x0379241cu, timer_rate, detail::fieldPtr(this, 0x1c));
        mgr_result = detail::vcallAt<s32>(mgr, 0x00, 0x1b4);
    } else {
        auto* cur_horse_as_b = botw::abi::call<sead::SafeString*>(0x0370e458u, horse_as, 0u, 0u);
        if (const auto* target_b = detail::globalPtr<const sead::SafeString>(0x1054d628u);
            target_b != nullptr && cur_horse_as_b->isEqual(*target_b)) {
            botw::abi::call<void>(0x030b0cb8u, anim_name.ptr(), detail::globalPtr(0x10514a2cu));
            botw::abi::call<void>(0x0379241cu, timer_rate, detail::fieldPtr(this, 0x1c));
            mgr_result = detail::vcallAt<s32>(mgr, 0x00, 0x1b4);
        } else if (horse_state == 8 || detail::vcallAt<s32>(mgr, 0x00, 0x14c) == 0) {
            const u32 selected_name =
                (detail::readField<f32>(this, 0x1c) > blend_zero) ? 0x10514a24u : 0x10514a1cu;
            botw::abi::call<void>(0x030b0cb8u, anim_name.ptr(), detail::globalPtr(selected_name));
            if ((detail::readField<u32>(comp, 0x0) & 0x800u) != 0u) {
                detail::vcallAt<void>(mgr, 0x00, 0x19c,
                                      static_cast<f32>(*detail::ptrOf(mEnergyDecreasePerSec_s)));
            }
            botw::abi::call<void>(0x0379241cu, timer_rate, detail::fieldPtr(this, 0x1c));
            mgr_result = detail::vcallAt<s32>(mgr, 0x00, 0x1b4);
        } else {
            botw::abi::call<void>(0x030b0cb8u, anim_name.ptr(), detail::globalPtr(0x10514a24u));
            detail::writeField<u32>(
                this, 0x1c, detail::readField<u32>(detail::ptrOf(mPlayCalmDownAnimFrames_s), 0x0));
            if ((detail::readField<u32>(comp, 0x0) & 0x800u) != 0u) {
                detail::writeField<u8>(comp, 0x1e5, 1u);
                detail::vcallAt<void>(mgr, 0x00, 0x19c,
                                      static_cast<f32>(*detail::ptrOf(mEnergyDecreasePerSec_s)));
            }
            botw::abi::call<void>(0x0379241cu, timer_rate, detail::fieldPtr(this, 0x1c));
            mgr_result = detail::vcallAt<s32>(mgr, 0x00, 0x1b4);
        }
    }

    if (mgr_result != 0)
        detail::writeField<u8>(comp, 0x1e5, 0xffu);

    botw::abi::call<void>(0x03713060u, blend_zero, actor_as, 1u, 0u);

    s32 slot_count = botw::abi::call<s32>(0x0370d854u, detail::fieldPtr(actor_as, 0x94));
    if (slot_count > 2)
        slot_count = 2;

    if (slot_count > 0) {
        const f32 norm_div = detail::readGlobal<f32>(0x101c93b8u);
        for (s32 i = 0; i < slot_count; ++i) {
            auto* cur_slot_as = botw::abi::call<sead::SafeString*>(0x0370e458u, actor_as, i, 0u);
            if (!cur_slot_as->isEqual(*anim_name.ptr())) {
                if (is_special_as) {
                    const u32 arg_byte = static_cast<u32>(detail::readField<u8>(comp, 0x2b));
                    botw::abi::call<void>(0x0370ef78u, actor_as, arg_byte, 0u);
                }
                botw::abi::call<void>(0x0370dcf8u, actor_as, anim_name.ptr(), static_cast<u32>(i),
                                      0u, 1u, timer_rate, timer_rate);
            }

            if (botw::abi::call<s32>(0x0331e3d0u, detail::fieldPtr(comp, 0x100)) == 8) {
                botw::GuestLocal<sead::SafeString> query_name{};
                detail::writeField<u32>(query_name.ptr(), 0x0,
                                        detail::readGlobal<u32>(0x101c9368u));
                detail::writeField<u32>(query_name.ptr(), 0x4,
                                        detail::readGlobal<u32>(0x101c936cu));
                f32 phase = botw::abi::call<f32>(0x03712cfcu, detail::readPtr(horse, 0x394), 0u, 0u,
                                                 query_name.ptr());
                if (!(phase < norm_div))
                    phase -= norm_div;
                botw::abi::call<void>(0x0370e50cu, actor_as, static_cast<u32>(i), 0u,
                                      phase / norm_div);
            } else {
                botw::abi::call<void>(0x0370e494u, actor_as, detail::readPtr(horse, 0x394),
                                      static_cast<u32>(i), 0u, 0u, 0u);
            }
        }
    }
}

void PlayerCalmHorseDown::leave_() {
    void* horse = botw::abi::call<void*>(0x0330c2b0u, detail::ptrOf(mActor));
    if (horse == nullptr)
        return;
    void* comp = detail::vcallAt<void*>(horse, 0xe8, 0x41c);
    if (comp == nullptr)
        return;
    auto* ctrl = detail::vcallAt<CalmHorseCtrlView*>(comp, 0xfc, 0x144);
    if (ctrl == nullptr)
        return;
    botw::abi::call<void>(0x0378dce8u, ctrl->mSub548, 0u, 0u);
    botw::abi::call<void>(0x0378a24cu, ctrl, 0u);
}

bool PlayerCalmHorseDown::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fe70u, 0x10490ee4u, 0x101c9398u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101c9388u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101c9378u>>(type);
}

bool PlayerCalmHorseDown::init_(sead::Heap* heap) { return true; }

void PlayerCalmHorseDown::loadParams_() {
    getStaticParam(&mPlayCalmDownAnimFrames_s, "PlayCalmDownAnimFrames");
    getStaticParam(&mEnergyDecreasePerSec_s, "EnergyDecreasePerSec");
    getDynamicParam(&mHasToPlayRidingOnAS_d, "HasToPlayRidingOnAS");
}

void PlayerCalmHorseDown::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    u8 val_1 = detail::readField<u8>(this, 0xb);
    detail::writeField<f32>(this, 0x1c, 0.0f);
    detail::writeField<u32>(this, 0x20, static_cast<u32>(0u));
    detail::writeField<u8>(this, 0xb, static_cast<u8>((val_1 & 0xfffffffbu)));
}

BOTW_EXPORT(0x02c66878, &PlayerCalmHorseDown::enter_);
BOTW_EXPORT(0x02c66b20, &PlayerCalmHorseDown::calc_);
BOTW_EXPORT(0x02c671f0, &PlayerCalmHorseDown::leave_);
BOTW_EXPORT(0x02c67718, &PlayerCalmHorseDown::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c6681c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02c66870, &PlayerCalmHorseDown::init_);
BOTW_EXPORT(0x02c67270, &PlayerCalmHorseDown::loadParams_);

} // namespace uking::action
