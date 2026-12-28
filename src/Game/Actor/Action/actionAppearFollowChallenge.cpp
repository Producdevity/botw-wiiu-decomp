// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAppearFollowChallenge.h"

#include <array>

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void AppearFollowChallenge::loadParams_() {
    getMapUnitParam(&mGimmickTimeLimit_m, "GimmickTimeLimit");
    getMapUnitParam(&mIsBillboard_m, "IsBillboard");
}

void AppearFollowChallenge::leave_() {}

bool AppearFollowChallenge::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10486d58u, 0x10486d54u, 0x1000a9e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1000a948u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1000a938u>>(type);
}

bool AppearFollowChallenge::init_(sead::Heap* heap) {
    (void)heap;
    f32 fval_1 = detail::readField<f32>(detail::ptrOf(mGimmickTimeLimit_m), 0x0);
    detail::writeField<f32>(this, 0x2b8, 0.0909090936f);
    detail::writeField<f32>(this, 0x2ac, fval_1);
    return true;
}

void AppearFollowChallenge::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    void* mgr = detail::readGlobalPtr(0x10463f38u);
    const s32 target_idx = detail::readField<s32>(mgr, 0x38);
    if (target_idx == -1) {
        botw::abi::call<void>(0x031f9dc0u, detail::fieldPtr(this, 0x18), nullptr);
    } else {
        const u32 pool = detail::readField<u32>(mgr, 0x34);
        void* lock = botw::abi::call<void*>(0x0378d87cu, pool);
        void* obj =
            botw::abi::call<void*>(0x0378d8dcu, pool, target_idx, detail::readField<u8>(mgr, 0x3c));
        if (obj != nullptr) {
            if (detail::readGlobal<u32>(0x10485cd8u) == 0u) {
                detail::writeGlobal<u32>(0x10485cd8u, 1u);
                detail::writeGlobal<u32>(0x10485cdcu, 0x1000a9d0u);
            }
            if (detail::vcallAt<u32>(obj, 0xe8, 0x0c, detail::globalPtr(0x10485cdcu)) == 0u) {
                obj = nullptr;
            }
            botw::abi::call<void>(0x031f9dc0u, detail::fieldPtr(this, 0x18), obj);
        }
        if (lock != nullptr) {
            botw::abi::call<void>(0x030bb69cu, lock);
        }
    }

    void* actor = detail::ptrOf(mActor);
    detail::writeField<u32>(this, 0x2bc, detail::readField<u32>(actor, 0x204));
    detail::writeField<u32>(this, 0x2c0, detail::readField<u32>(actor, 0x214));
    detail::writeField<u32>(this, 0x2c4, detail::readField<u32>(actor, 0x224));

    static constexpr std::array<u32, 17> kNameAddrs = {{
        0x1000ac3cu,
        0x1000ac50u,
        0x1000ac64u,
        0x1000ac78u,
        0x1000ac8cu,
        0x1000aca0u,
        0x1000acb4u,
        0x1000acc8u,
        0x1000acdcu,
        0x1000acf0u,
        0x1000ad04u,
        0x1000ac0cu,
        0x1000abe4u,
        0x1000ad18u,
        0x1000abf8u,
        0x1000ad30u,
        0x1000ac1cu,
    }};
    for (u32 i = 0; i < kNameAddrs.size(); ++i) {
        botw::GuestLocal<sead::SafeString> name(sead::SafeString::fromGuestAddr(kNameAddrs[i]));
        detail::vcallAt<void>(detail::fieldPtr(this, 0x2c8 + static_cast<s32>(i * 0x4cu)), 0x04,
                              0x34, name.ptr());
    }

    const u32 default_val = detail::readGlobal<u32>(0x1000a904u);
    for (u32 i = 0; i < 10u; ++i) {
        detail::writeField<u32>(this, 0x24 + static_cast<s32>(i * 0x1cu), default_val);
    }
    for (u32 i = 0; i < 9u; ++i) {
        detail::writeField<u32>(this, 0x13c + static_cast<s32>(i * 0x1cu), default_val);
    }
}

BOTW_EXPORT(0x02067bb8, &AppearFollowChallenge::init_);
BOTW_EXPORT(0x02067bd8, &AppearFollowChallenge::enter_);
BOTW_EXPORT(0x020680ac, &AppearFollowChallenge::loadParams_);

BOTW_EXPORT(0x020680a8, &AppearFollowChallenge::leave_);
BOTW_EXPORT(0x0206a7f8, &AppearFollowChallenge::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
