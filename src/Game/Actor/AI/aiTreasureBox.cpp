// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiTreasureBox.h"

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

struct BodyCheckResult {
    be<u32> w0{};
    be<u32> w4{};
    be<u32> w8{};
};

bool isRigidBodyInState(void* actor) {
    void* phys = rawPtr(fieldAt<gptr<void>>(actor, 0xF4u));
    if (!phys)
        return false;
    if (botw::abi::call<bool>(0x0348609cu, phys))
        return false;
    void* body = rawPtr(fieldAt<gptr<void>>(phys, 0x64u));
    if (!botw::abi::call<bool>(0x03485be0u, phys))
        return false;
    if (!body)
        return false;
    const u32 count = fieldAt<be<u32>>(body, 0x08u);
    if (count == 0u)
        return true;
    botw::GuestLocal<BodyCheckResult> out;
    botw::abi::call<void>(0x034cefacu, out.ptr(), static_cast<u8*>(body) + 0x34u, count);
    return out->w0 == out->w8;
}

} // namespace

bool TreasureBox::handleMessage_(const ksys::Message& message) {
    if (!aiIsCurrentChildRaw(this, rodataStr<0x1016b8e8u>("クローズ待機")))
        return false;

    void* actor = rawPtr(mActor);
    if (botw::abi::call<bool>(0x02b62c58u, actor))
        return true;

    if (isRigidBodyInState(actor))
        return true;

    return botw::abi::call<bool>(0x02b3637cu, static_cast<u8*>(static_cast<void*>(this)) + 0x44u,
                                 &message);
}

bool TreasureBox::init_(sead::Heap* heap) {
    *mIsOpenTreasureBox_a = false;
    *mIsSetupDropActor_a = false;

    void* actor = rawPtr(mActor);
    const auto& actor_name = fieldAt<sead::SafeString>(actor, 4);
    const botw::GuestLocal<sead::SafeString> key1(rodataStr<0x1016b7c8u>(""));
    const botw::GuestLocal<sead::SafeString> key2(rodataStr<0x1016b7d0u>(""));
    const botw::GuestLocal<sead::SafeString> key3(rodataStr<0x1016b7e0u>(""));
    const bool has_key = actor_name.findIndex(*key1) != -1 || actor_name.findIndex(*key2) != -1 ||
                         actor_name.findIndex(*key3) != -1;

    if (has_key) {
        void* mem = botw::abi::call<void*>(0x0308e5a0u, 0x80u, heap, 4u);
        void* obj = mem ? botw::abi::call<void*>(0x034851e4u, mem) : nullptr;
        detail::writePtr(this, 0x7c, obj);
        if (obj != nullptr) {
            botw::GuestLocal<detail::LocalStorage<0x24>> param;
            detail::writeField<u32>(param.ptr(), 0x00, detail::readField<u32>(actor, 0x3a0));
            detail::writeGuestPtr(param.ptr(), 0x04, 0x1016b7d8u);
            detail::copyWords(detail::fieldPtr(param.ptr(), 0x08), detail::globalPtr(0x10549ddcu),
                              3u);
            detail::copyWords(detail::fieldPtr(param.ptr(), 0x14), detail::globalPtr(0x10549df4u),
                              3u);
            detail::writeGuestPtr(param.ptr(), 0x20, 0x1016b7c0u);
            if (botw::abi::call<u32>(0x0348531cu, obj, param.ptr(), heap) == 0u) {
                void* cur = detail::readPtr(this, 0x7c);
                if (cur != nullptr)
                    detail::vcallAt<void>(cur, 0x24, 0x1c, 3u);
                detail::writePtr(this, 0x7c, nullptr);
            }
        }
    }
    return true;
}

void TreasureBox::calc_() {
    if (aiIsCurrentChildRaw(this, rodataStr<0x1016b84cu>("")))
        return;

    void* actor = rawPtr(mActor);
    if (!aiIsCurrentChildRaw(this, rodataStr<0x1016b858u>(""))) {
        auto* child = vcallGetCurrentChild();
        if (aiIsChildFinished(child)) {
            botw::abi::call<void>(0x0293cb50u, this);
            return;
        }
    } else if (detail::readField<u8>(this, 0x60) != 0u) {
        void* obj = detail::readPtr(this, 0x7c);
        if (obj != nullptr)
            detail::writeField<u8>(obj, 0x20, 1u);

        const s32 flag_cond = botw::abi::call<s32>(0x02b786a8u, detail::ptrOf(mDropActorName_a));
        botw::abi::call<void>(0x02b782f4u, actor, detail::ptrOf(mDropActorName_a), flag_cond, 1u,
                              detail::fieldPtr(this, 0x74));
        if (flag_cond != 0)
            aiCallWithName<void>(0x0339bd38u, actor, rodataStr<0x1016b844u>(""));

        detail::writeField<u8>(this, 0x60, 0u);
        botw::abi::call<void>(0x0378da14u, detail::fieldPtr(this, 0x44));
        detail::vcallWithThis<void>(this, 0x64, 0x1c, detail::fieldPtr(this, 0x44));
        return;
    } else {
        void* mgr = detail::readGlobalPtr(0x1046d3acu);
        if (mgr != nullptr && detail::readField<u32>(mgr, 0x175b0) == 0u &&
            ((detail::readField<u32>(mgr, 0x175d0) >> 8) & 1u) == 0u) {
            void* obj = detail::readPtr(this, 0x7c);
            if (obj != nullptr)
                detail::writeField<u8>(obj, 0x20, 0u);
        }

        aiCallWithName<void>(0x0339bd18u, actor, rodataStr<0x1016b844u>(""));
        void* phys = detail::readPtr(actor, 0xf4);
        if (phys != nullptr && !botw::abi::call<bool>(0x0348609cu, phys)) {
            void* body = detail::readPtr(phys, 0x64);
            bool ready = botw::abi::call<bool>(0x03485be0u, phys) && body != nullptr;
            if (ready) {
                const u32 count = detail::readField<u32>(body, 0x08);
                if (count != 0u) {
                    botw::GuestLocal<BodyCheckResult> out;
                    botw::abi::call<void>(0x034cefacu, out.ptr(), detail::fieldPtr(body, 0x34),
                                          count);
                    ready = (out->w0 == out->w8);
                }
            }
            if (ready)
                aiCallWithName<void>(0x0339bd38u, actor, rodataStr<0x1016b844u>(""));
            else
                aiCallWithName<void>(0x0339bd18u, actor, rodataStr<0x1016b844u>(""));
        }
    }

    if (detail::readField<u8>(this, 0x60) == 0u) {
        void* mgr = detail::readGlobalPtr(0x1046d3acu);
        if (mgr != nullptr && detail::readField<u32>(mgr, 0x175b0) == 0u &&
            ((detail::readField<u32>(mgr, 0x175d0) >> 8) & 1u) == 0u) {
            void* sub30c = detail::vcallAt<void*>(actor, 0xe8, 0x30c);
            const auto* life = detail::vcallAt<const be<s32>*>(actor, 0xe8, 0x2bc);
            if ((life != nullptr && static_cast<s32>(*life) < 1) ||
                (sub30c != nullptr && detail::readField<u8>(sub30c, 0x88) == 3u)) {
                botw::abi::call<void>(0x0293cd58u, this);
            }
        }
    }
}

void TreasureBox::loadParams_() {
    getMapUnitParam(&mSharpWeaponJudgeType_m, "SharpWeaponJudgeType");
    getMapUnitParam(&mDropActor_m, "DropActor");
    getMapUnitParam(&mDropTable_m, "DropTable");
    getAITreeVariable(&mIsOpenTreasureBox_a, "IsOpenTreasureBox");
    getAITreeVariable(&mIsSetupDropActor_a, "IsSetupDropActor");
    getAITreeVariable(&mDropActorName_a, "DropActorName");
    getAITreeVariable(&mSharpWeaponAddParam_a, "SharpWeaponAddParam");
}

void TreasureBox::leave_() {}

bool TreasureBox::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e0a8u, 0x1048e0acu, 0x1016b564u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1016b554u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1016b544u>>(type);
}

TreasureBox* TreasureBox::construct(TreasureBox* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<TreasureBox*>(detail::allocObject(0x80u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    detail::writeGuestPtr(self, 0x0c, 0x1016b910u);

    detail::writeField<u32>(self, 0x20, 0u);
    for (s32 off = 0x24; off <= 0x2c; off += 8) {
        detail::writeGuestPtr(self, off, 0x10263a00u);
        detail::writeGuestPtr(self, off + 4, 0x10263910u);
    }
    for (s32 off = 0x34; off <= 0x40; off += 4)
        detail::writeField<u32>(self, off, 0u);

    detail::writeGuestPtr(self, 0x64, 0x1016b574u);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x44));
    detail::writeField<u32>(self, 0x50, 0xffffffffu);
    detail::writeField<u32>(self, 0x54, 0xffffffffu);
    detail::writeField<u32>(self, 0x58, 0u);
    detail::writeField<u32>(self, 0x5c, 0u);
    detail::writeField<u8>(self, 0x60, 0u);
    detail::writeField<u8>(self, 0x6c, 0u);
    detail::writeField<u32>(self, 0x68, 0x01800005u);
    detail::writeGuestPtr(self, 0x64, 0x101ad020u);
    detail::writeGuestPtr(self, 0x64, 0x101ad478u);

    detail::writeGuestPtr(self, 0x70, 0x1016b5a4u);
    detail::writeField<u32>(self, 0x74, 0u);
    detail::writeField<u32>(self, 0x78, 0u);
    detail::writeField<u32>(self, 0x7c, 0u);
    return self;
}

BOTW_EXPORT(0x0293bd1c, &TreasureBox::construct);
BOTW_EXPORT(0x0293bfec, &TreasureBox::init_);
BOTW_EXPORT(0x0293cdb8, &TreasureBox::calc_);
BOTW_EXPORT(0x0293d0ac, &TreasureBox::leave_);
BOTW_EXPORT(0x0293d0b0, &TreasureBox::loadParams_);
BOTW_EXPORT(0x0293d1c4, &TreasureBox::handleMessage_);
BOTW_EXPORT(0x0293dd5c, &TreasureBox::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
