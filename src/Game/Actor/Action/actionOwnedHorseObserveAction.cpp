// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionOwnedHorseObserveAction.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actorCastView.h"

namespace uking::action {

namespace {

struct ActorRefHolder {
    u8 mFlag0{};
    u8 mPad1[3]{};
    gptr<void> mActor{};
    u8 mFlag8{};
    u8 mPad9[3]{};
};
BOTW_CHECK_SIZE(ActorRefHolder, 0x0c);

} // namespace

bool OwnedHorseObserveAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fe3cu, 0x10492984u, 0x1029f5e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10486d78u, 0x10486e2cu, 0x1029f5d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1029f5c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1029f5b8u>>(type);
}

void OwnedHorseObserveAction::loadParams_() { getMapUnitParam(&mSaveFlag_m, "SaveFlag"); }

bool OwnedHorseObserveAction::init_(sead::Heap* heap) {
    void* alloc_heap = heap;
    if (!alloc_heap) {
        alloc_heap = botw::abi::call<void*>(0x030aa1acu, detail::readGlobalPtr<void>(0x1046c8b0u));
    }
    auto* entry = detail::vcallAt<StateEntry*>(alloc_heap, 0x0c, 0x34, 8u, 4u);
    if (!entry)
        return false;
    entry->mValue = 0x38;
    entry->mFlag = 0u;
    mStates = entry;
    mStateCount = 1;
    detail::ptrOf(mStates)->mValue = 0x25;
    return true;
}

void OwnedHorseObserveAction::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x0327eeccu, this);
    detail::writeField<u8>(this, 0x2d, static_cast<u8>(0xffffffffu));
}

void OwnedHorseObserveAction::calc_() {
    mFlag2c = 0u;
    void* player_mgr = detail::readGlobalPtr<void>(0x1046d780u);
    bool observe = false;

    if (player_mgr != nullptr) {
        botw::GuestLocal<ActorRefHolder> ref;
        void* link = detail::fieldPtr(player_mgr, 0x10);
        const s32 idx = detail::readField<s32>(player_mgr, 0x14);
        if (idx == -1) {
            botw::abi::call<void>(0x031f9dc0u, ref.ptr(), nullptr);
            botw::abi::call<void>(0x031f9d70u, ref.ptr(), 2u);
        } else {
            void* mgr = detail::readPtr(link, 0);
            void* lock = botw::abi::call<void*>(0x0378d87cu, mgr);
            const u8 flag = detail::readField<u8>(link, 8);
            auto* raw =
                botw::abi::call<ksys::act::Actor*>(0x0378d8dcu, mgr, idx, static_cast<u32>(flag));
            void* ref_res = nullptr;
            if (raw != nullptr) {
                auto* cast_actor =
                    dynamicCastActor<void, 0x10485cd8u, 0x10485cdcu, 0x1029f5f8u>(raw);
                ref_res = botw::abi::call<void*>(0x031f9dc0u, ref.ptr(), cast_actor);
            }
            if (lock != nullptr) {
                botw::abi::call<void>(0x030bb69cu, lock);
            }
            if (ref_res != nullptr) {
                if (botw::abi::call<s32>(0x030e0f04u, ref.ptr()) != 0) {
                    botw::abi::call<void>(0x032870a8u, detail::fieldPtr(this, 0x10));
                    botw::abi::call<void>(0x031f9d70u, ref.ptr(), 2u);
                    return;
                }
                if (botw::abi::call<s32>(0x030e0facu, ref.ptr()) != 0) {
                    observe = true;
                }
            }
            botw::abi::call<void>(0x031f9d70u, ref.ptr(), 2u);
        }
    }

    if (observe) {
        botw::abi::call<void>(0x0327eed4u, this);
    } else {
        botw::abi::call<void>(0x032870a8u, detail::fieldPtr(this, 0x10));
    }

    void* game_data_mgr = detail::readGlobalPtr<void>(0x1046d5b0u);
    if (mFlag2c == 0u) {
        if (static_cast<s8>(mFlag2d) != 0) {
            botw::abi::call<void>(0x032002d4u, game_data_mgr, 0, &mSaveFlag_m);
            mFlag2d = 0u;
        }
    } else {
        if (static_cast<s8>(mFlag2d) != 1) {
            botw::abi::call<void>(0x032002d4u, game_data_mgr, 1, &mSaveFlag_m);
            mFlag2d = 1u;
        }
    }
}

BOTW_EXPORT(0x032813f8, &OwnedHorseObserveAction::init_);
BOTW_EXPORT(0x032814ac, &OwnedHorseObserveAction::enter_);
BOTW_EXPORT(0x032814e0, &OwnedHorseObserveAction::calc_);
BOTW_EXPORT(0x032816fc, &OwnedHorseObserveAction::loadParams_);
BOTW_EXPORT(0x03281828, &OwnedHorseObserveAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
