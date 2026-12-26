// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWizzrobeSummon.h"
#include "Game/Actor/actorHelpers.h"

#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

WizzrobeSummon* WizzrobeSummon::construct(WizzrobeSummon* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<WizzrobeSummon*>(detail::allocObject(0xc8u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x02439cd0u, self, arg);
    detail::writeField<u32>(self, 0x0c, 0x100bdd50u);
    detail::writeField<u32>(self, 0x84, 0u);
    detail::writeField<u32>(self, 0x88, 0u);
    detail::writeField<u32>(self, 0x8c, 0x10263a00u);
    detail::writeField<u32>(self, 0x90, 0x10263910u);
    detail::writeField<u32>(self, 0x94, 0u);
    for (u32 i = 0; i < 12; ++i) {
        detail::writeField<u32>(self, 0x98 + static_cast<s32>(i * 4u),
                                detail::readGlobal<u32>(0x10549864u + i * 4u));
    }
    return self;
}

void WizzrobeSummon::destroy(WizzrobeSummon* self, u32 flags) {
    if (!self)
        return;

    detail::writeField<u32>(self, 0x0c, 0x100bdd50u);
    if (detail::readGlobal<u32>(0x104867bcu) == 0u) {
        detail::writeGlobal<u32>(0x104867bcu, 1u);
        detail::writeGlobal<u32>(0x104867b8u, 0x100bdcd0u);
    }

    void* actor = detail::ptrOf(self->mActor);
    if (actor != nullptr &&
        detail::vcallAt<u32>(actor, 0xe8, 0x0c, detail::globalPtr<u8>(0x104867b8u)) != 0u) {
        botw::GuestLocal<sead::FixedSafeString<64>> key_buf{};
        key_buf->mStringTop = key_buf->mBuffer;
        detail::writeField<u32>(key_buf.ptr(), 0x04, 0x10263950u);
        key_buf->mBufferSize = 64;
        botw::abi::call<void>(0x030b0fbcu, key_buf.ptr());
        key_buf->mBuffer[0] = static_cast<char>(detail::readGlobal<u8>(0x10263a00u));
        detail::writeField<u32>(key_buf.ptr(), 0x04, 0x100bdc68u);

        s32 count = static_cast<s32>(*detail::ptrOf(self->mSummonBufferSize_s));
        for (s32 i = 0; i < count; ++i) {
            self->mSummonBufferKey_s.callAssureTermination();
            botw::abi::call<void>(0x030b0e10u, key_buf.ptr(), detail::globalPtr<u8>(0x100bdce0u),
                                  detail::ptrOf(self->mSummonBufferKey_s.mStringTop), i);
            botw::abi::call<void>(0x03126cb0u, detail::addOffset(actor, 0xbf0), key_buf.ptr());
            count = static_cast<s32>(*detail::ptrOf(self->mSummonBufferSize_s));
        }
    }

    botw::abi::call<void>(0x030eb73cu, &self->mParams, 2u);
    if ((flags & 1u) != 0u)
        detail::freeObject(self);
}

void WizzrobeSummon::loadParams_() {
    botw::abi::call<void>(0x0243a438u, this); // base::loadParams_
    getStaticParam(&mSummonBufferSize_s, "SummonBufferSize");
    getStaticParam(&mWeaponIndex_s, "WeaponIndex");
    getStaticParam(&mSummonBufferKey_s, "SummonBufferKey");
    getAITreeVariable(&mSummonCount_a, "SummonCount");
}

bool WizzrobeSummon::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b044u, 0x1048b040u, 0x100bdc28u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048ad60u, 0x1048ad5cu, 0x100bdc18u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048a98cu, 0x1048a988u, 0x100bdc08u>,
        sead::RuntimeTypeInfo::TypeNode<0x104877bcu, 0x104877c0u, 0x100bdbf8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048739cu, 0x104873a0u, 0x100bdbe8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x100bdbd8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x100bdbc8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100bdbb8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100bdba8u>>(type);
}

void WizzrobeSummon::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x02439d64u, this, params);
}
void WizzrobeSummon::calc_() { botw::abi::tail_call<void>(0x0243a148u, this); }
void WizzrobeSummon::leave_() { botw::abi::tail_call<void>(0x0243a434u, this); }

bool WizzrobeSummon::init_(sead::Heap* heap) {
    constexpr actor::RuntimeType kEnemyType{0x104867bcu, 0x104867b8u, 0x100bdcd0u};
    constexpr u32 kFixedSafeStringVtable = 0x100bdc68u;
    constexpr s32 kSummonBuffers = 0xbf0;
    if (!botw::abi::call<bool>(0x02439d60u, this, heap))
        return false;
    auto* enemy = actor::dynamicCast<void, kEnemyType>(detail::ptrOf(mActor));
    if (enemy == nullptr)
        return false;
    botw::GuestLocal<sead::FixedSafeString<64>> key(kFixedSafeStringVtable);
    for (s32 i = 0; i < *mSummonBufferSize_s; ++i) {
        mSummonBufferKey_s.callAssureTermination();
        botw::abi::call<void>(0x030b0e10u, key.ptr(), detail::globalPtr<const char>(0x100bdce8u),
                              mSummonBufferKey_s.cstr(), i);
        if (botw::abi::call<u32>(0x03126af4u, detail::fieldPtr(enemy, kSummonBuffers), key.ptr(),
                                 heap) == 0u) {
            return false;
        }
    }
    return true;
}

BOTW_EXPORT(0x0246af1c, &WizzrobeSummon::construct);
BOTW_EXPORT(0x0246b010, &WizzrobeSummon::destroy);
BOTW_EXPORT(0x0246b2d8, &WizzrobeSummon::enter_);
BOTW_EXPORT(0x0246b2dc, &WizzrobeSummon::calc_);
BOTW_EXPORT(0x0246b2e0, &WizzrobeSummon::leave_);
BOTW_EXPORT(0x0246b2e4, &WizzrobeSummon::loadParams_);

BOTW_EXPORT(0x0246bea0, &WizzrobeSummon::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0246b178, &WizzrobeSummon::init_);

} // namespace uking::action
