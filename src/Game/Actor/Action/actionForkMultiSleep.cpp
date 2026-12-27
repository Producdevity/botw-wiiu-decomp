// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkMultiSleep.h"
#include "Game/Actor/actorHelpers.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

void ForkMultiSleep::destroy(ForkMultiSleep* self, u32 flags) {
    if (!self)
        return;

    detail::writeField<u32>(self, 0x0c, 0x100562a0u);
    void* actor = detail::ptrOf(self->mActor);
    using PartsActorTypeNode =
        sead::RuntimeTypeInfo::TypeNode<0x104867bcu, 0x104867b8u, 0x10056250u>;
    const auto* target_type = PartsActorTypeNode::get();
    if (actor != nullptr && detail::vcallAt<u32>(actor, 0xe8, 0x0c, target_type) != 0u) {
        botw::GuestLocal<sead::FixedSafeString<32>> part_name(sead::SafeString::NoInitTag{});
        part_name->mStringTop = part_name->mBuffer;
        part_name->mBufferSize = 32;
        detail::writeField<u32>(part_name.ptr(), 0x04, 0x10263950u);
        botw::abi::call<void>(0x030b0fbcu, part_name.ptr());
        part_name->mBuffer[0] = static_cast<char>(botw::global_at<u8, 0x10263a00u>());
        detail::writeField<u32>(part_name.ptr(), 0x04, 0x100561e8u);

        for (s32 idx = 0; idx < static_cast<s32>(*detail::ptrOf(self->mNum_s)); ++idx) {
            self->mPartsBaseName_s.callAssureTermination();
            botw::abi::call<void>(0x030b0e10u, part_name.ptr(),
                                  botw::global_ptr_at<u8, 0x10056260u>(),
                                  detail::ptrOf(self->mPartsBaseName_s.mStringTop), idx);
            botw::abi::call<void>(0x03126cb0u, detail::addOffset(actor, 0xbf0), part_name.ptr());
        }
    }

    botw::abi::call<void>(0x030eb73cu, &self->mParams, 2u);
    if ((flags & 1u) != 0u)
        detail::freeObject(self);
}

bool ForkMultiSleep::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488c40u, 0x10488c44u, 0x100561a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10056198u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10056188u>>(type);
}

void ForkMultiSleep::leave_() {}

void ForkMultiSleep::loadParams_() {
    getStaticParam(&mNum_s, "Num");
    getStaticParam(&mPartsBaseName_s, "PartsBaseName");
}

void ForkMultiSleep::calc_() {}

void ForkMultiSleep::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    constexpr actor::RuntimeType kEnemyType{0x104867bcu, 0x104867b8u, 0x10056250u};
    constexpr actor::RuntimeType kActorType{0x10485cd8u, 0x10485cdcu, 0x10056220u};
    constexpr u32 kPartsNameVtable = 0x100561e8u;
    constexpr u32 kPartsNameFormat = 0x10056270u;
    constexpr s32 kPartsMgr = 0xbf0;

    auto* enemy = actor::dynamicCast<void, kEnemyType>(detail::ptrOf(mActor));
    if (enemy != nullptr) {
        botw::GuestLocal<sead::FixedSafeString<32>> part_name(kPartsNameVtable);
        for (s32 i = 0; i < static_cast<s32>(*detail::ptrOf(mNum_s)); ++i) {
            mPartsBaseName_s.callAssureTermination();
            botw::abi::call<void>(0x030b0e10u, part_name.ptr(),
                                  detail::globalPtr<const char>(kPartsNameFormat),
                                  mPartsBaseName_s.cstr(), i);
            part_name->callAssureTermination();
            botw::GuestLocal<sead::SafeString> key_str(part_name->cstr());
            auto* link = botw::abi::call<actor::ProcLink*>(
                0x031271f0u, detail::addOffset(enemy, kPartsMgr), key_str.ptr());
            if (botw::abi::call<u32>(0x0378db34u, link) != 0u) {
                actor::ActorAccess access;
                access.acquire<kActorType>(*link);
                botw::abi::call<u32>(0x030e0bd0u, access.ptr(), 0u);
            }
        }
    }
    setFinished();
}

bool ForkMultiSleep::init_(sead::Heap* heap) {
    constexpr actor::RuntimeType kEnemyType{0x104867bcu, 0x104867b8u, 0x10056250u};
    constexpr u32 kPartsNameVtable = 0x100561e8u;
    constexpr u32 kPartsNameFormat = 0x10056268u;
    constexpr u32 kFormat = 0x030b0e10u;
    constexpr u32 kRegisterParts = 0x03126af4u;
    constexpr s32 kPartsMgr = 0xbf0;
    auto* enemy = actor::dynamicCast<void, kEnemyType>(detail::ptrOf(mActor));
    if (enemy == nullptr)
        return true;
    botw::GuestLocal<sead::FixedSafeString<32>> name(kPartsNameVtable);
    for (s32 i = 0; i < *mNum_s; ++i) {
        mPartsBaseName_s.callAssureTermination();
        botw::abi::call<void>(kFormat, name.ptr(), detail::globalPtr<const char>(kPartsNameFormat),
                              mPartsBaseName_s.cstr(), i);
        botw::abi::call<void>(kRegisterParts, detail::fieldPtr(enemy, kPartsMgr), name.ptr(), heap);
    }
    return true;
}

BOTW_EXPORT(0x02213b1c, &ForkMultiSleep::destroy);
BOTW_EXPORT(0x02214510, &ForkMultiSleep::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02214000, &ForkMultiSleep::leave_);
BOTW_EXPORT(0x02214004, &ForkMultiSleep::loadParams_);

BOTW_EXPORT(0x02213ffc, &ForkMultiSleep::calc_);
BOTW_EXPORT(0x02213da8, &ForkMultiSleep::enter_);
BOTW_EXPORT(0x02213c74, &ForkMultiSleep::init_);

} // namespace uking::action
