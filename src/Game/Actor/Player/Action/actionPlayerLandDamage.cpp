// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerLandDamage.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

bool isModelASNameEqual(void* model, u32 expected_addr) {
    botw::GuestLocal<sead::SafeString> expected(sead::SafeString::fromGuestAddr(expected_addr));
    auto* cur = botw::abi::call<sead::SafeString*>(0x0370e458u, model, 0u, 0u);
    detail::vcallAt<void>(cur, 0x04, 0x1c);
    detail::vcallAt<void>(cur, 0x04, 0x1c);
    const char* lhs = cur->cstr();
    detail::vcallAt<void>(expected.ptr(), 0x04, 0x1c);
    const char* rhs = expected->cstr();
    if (lhs == rhs)
        return true;
    const u8 nul = detail::readGlobal<u8>(0x10263a00u);
    for (u32 i = 0; i < 0x80001u; ++i) {
        const u8 a = static_cast<u8>(lhs[i]);
        const u8 b = static_cast<u8>(rhs[i]);
        if (a != b)
            return false;
        if (a == nul)
            return true;
    }
    return false;
}

} // namespace

void PlayerLandDamage::calc_() {
    void* model = detail::readPtr(detail::ptrOf(mActor), 0x394);
    if (isModelASNameEqual(model, 0x101d30e4u)) {
        detail::vcallAt<void>(this, 0x0c, 0x104);
        return;
    }
    if (botw::abi::call<u32>(0x0370e3bcu, detail::readPtr(detail::ptrOf(mActor), 0x394), 0u, 0u) !=
        0u) {
        void* actor = detail::ptrOf(mActor);
        const f32 timer = detail::readField<f32>(actor, 0x12fc);
        const f32 limit = detail::readGlobal<f32>(0x101d30e0u);
        if (!(timer > limit)) {
            botw::abi::call<void>(0x02d4ad40u, actor, detail::globalPtr(0x101d30e4u), 1u,
                                  detail::readGlobal<f32>(0x101d30ccu));
            return;
        }
        botw::abi::call<void>(0x037924b4u, detail::fieldPtr(actor, 0x12fc));
    }
}

void PlayerLandDamage::loadParams_() {
    getStaticParam(&mWaitTimeMin_s, "WaitTimeMin");
    getStaticParam(&mWaitTimeMax_s, "WaitTimeMax");
    getStaticParam(&mDeadHeight_s, "DeadHeight");
    getStaticParam(&mDamageMin_s, "DamageMin");
}

bool PlayerLandDamage::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ff9cu, 0x1049103cu, 0x101d30b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d30a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d3098u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d3088u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d3078u>>(type);
}

bool PlayerLandDamage::isChangeable() const { return true; }

void PlayerLandDamage::leave_() {}

BOTW_EXPORT(0x02ca930c, &PlayerLandDamage::calc_);
BOTW_EXPORT(0x02ca94ac, &PlayerLandDamage::loadParams_);

BOTW_EXPORT(0x02ca9824, &PlayerLandDamage::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02ca9964, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02ca99b8, &PlayerLandDamage::isChangeable);
BOTW_EXPORT(0x02ca99c0, &PlayerLandDamage::leave_);

} // namespace uking::action
