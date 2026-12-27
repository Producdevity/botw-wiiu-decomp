// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSiteBossLswordTornadoAttack.h"

#include "Game/Actor/Action/actionCommon.h"

#include <array>

namespace uking::action {

namespace {

struct TornadoActorLink {
    gptr<void> mPool{};
    be<s32> mId{};
    be<u8> mFlag8{};
    BOTW_PAD(0x09, 0x03);
};
BOTW_CHECK_SIZE(TornadoActorLink, 0x0c);

struct TornadoActorRef {
    be<u8> mFlag0{};
    BOTW_PAD(0x01, 0x03);
    gptr<void> mPtr4{};
    be<u8> mFlag8{};
    BOTW_PAD(0x09, 0x03);
};
BOTW_CHECK_SIZE(TornadoActorRef, 0x0c);

struct TornadoBossView {
    BOTW_PAD(0x00, 0xbf0);
    u8 mSubBf0[0x10]{};
};
BOTW_CHECK_OFFSET(TornadoBossView, mSubBf0, 0xbf0);

} // namespace

bool SiteBossLswordTornadoAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a740u, 0x1048a73cu, 0x100a2850u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a2830u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a2820u>>(type);
}

void SiteBossLswordTornadoAttack::loadParams_() {
    getStaticParam(&mEndTime_s, "EndTime");
    getStaticParam(&mVacuumAcc_s, "VacuumAcc");
    getStaticParam(&mVacuumMaxSpeed_s, "VacuumMaxSpeed");
    getStaticParam(&mVacuumAngle_s, "VacuumAngle");
    getStaticParam(&mVacuumBaseWeight_s, "VacuumBaseWeight");
}

bool SiteBossLswordTornadoAttack::init_(sead::Heap* heap) {
    botw::abi::call<void>(0x02b7d724u, detail::fieldPtr(this, 0x34), heap, 2u,
                          detail::ptrOf(mActor));
    return true;
}

void SiteBossLswordTornadoAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    f32 fval_1 = detail::readField<f32>(detail::ptrOf(mEndTime_s), 0x0);
    detail::writeField<f32>(this, 0x30, -1.0f);
    detail::writeField<f32>(this, 0x28, fval_1);
    detail::writeField<f32>(this, 0x2c, fval_1);
    f32 fval_2 = detail::readField<f32>(detail::ptrOf(mVacuumAcc_s), 0x0);
    detail::writeField<f32>(this, 0x38, fval_2);
    f32 fval_3 = detail::readField<f32>(detail::ptrOf(mVacuumMaxSpeed_s), 0x0);
    u8 val_4 = detail::readField<u8>(this, 0xb);
    detail::writeField<f32>(this, 0x3c, fval_3);
    f32 fval_5 = detail::readField<f32>(detail::ptrOf(mVacuumBaseWeight_s), 0x0);
    detail::writeField<u8>(this, 0x24, static_cast<u8>(0u));
    detail::writeField<f32>(this, 0x40, fval_5);
    detail::writeField<u8>(this, 0xb, static_cast<u8>((val_4 & 0xfffffffbu)));
}

void SiteBossLswordTornadoAttack::calc_() {
    botw::abi::call<void>(0x037924b4u, detail::fieldPtr(this, 0x28));
    botw::abi::call<void>(0x02b757d4u, detail::ptrOf(mActor), 1u);
    detail::writeField<u32>(this, 0x4c, 0u);

    botw::GuestLocal<std::array<be<u32>, 2>> as_key;
    (*as_key)[0] = detail::readGlobal<u32>(0x100a2818u);
    (*as_key)[1] = detail::readGlobal<u32>(0x100a281cu);

    void* as_list = detail::readPtr(detail::ptrOf(mActor), 0x394);
    if (botw::abi::call<u32>(0x0370f324u, as_list, 0x3bu, 0u, 0u, 0u, as_key.ptr(), 1u) != 0u) {
        detail::writeField<u8>(this, 0x24, 1u);
        if (detail::readGlobal<u32>(0x104867bcu) == 0u) {
            detail::writeGlobal<u32>(0x104867bcu, 1u);
            detail::writeGlobal<u32>(0x104867b8u, 0x100a2880u);
        }
        auto* boss = reinterpret_cast<TornadoBossView*>(detail::ptrOf(mActor));
        if (boss != nullptr &&
            detail::vcallAt<u32>(boss, 0xe8, 0x0c, detail::globalPtr(0x104867b8u)) == 0u) {
            boss = nullptr;
        }

        const char* key_str = detail::globalPtr<const char>(0x100a28b0u);
        bool has_tornado = false;
        if (boss != nullptr) {
            botw::GuestLocal<sead::SafeString> key1(key_str);
            void* entry = botw::abi::call<void*>(0x031271f0u, boss->mSubBf0, key1.ptr());
            if (botw::abi::call<u32>(0x0378da88u, entry) != 0u)
                has_tornado = true;
        }

        if (has_tornado) {
            botw::GuestLocal<sead::SafeString> key2(key_str);
            botw::GuestLocal<TornadoActorRef> ref{};
            const auto* link =
                botw::abi::call<const TornadoActorLink*>(0x031271f0u, boss->mSubBf0, key2.ptr());
            if (static_cast<s32>(link->mId) != -1) {
                void* lock = botw::abi::call<void*>(0x0378d87cu, detail::ptrOf(link->mPool));
                void* obj = botw::abi::call<void*>(0x0378d8dcu, detail::ptrOf(link->mPool),
                                                   static_cast<s32>(link->mId),
                                                   static_cast<u8>(link->mFlag8));
                if (obj != nullptr) {
                    if (detail::readGlobal<u32>(0x10485cd8u) == 0u) {
                        detail::writeGlobal<u32>(0x10485cd8u, 1u);
                        detail::writeGlobal<u32>(0x10485cdcu, 0x100a2840u);
                    }
                    if (detail::vcallAt<u32>(obj, 0xe8, 0x0c, detail::globalPtr(0x10485cdcu)) ==
                        0u) {
                        obj = nullptr;
                    }
                    botw::abi::call<void>(0x031f9dc0u, ref.ptr(), obj);
                }
                if (lock != nullptr)
                    botw::abi::call<void>(0x030bb69cu, lock);
            } else {
                botw::abi::call<void>(0x031f9dc0u, ref.ptr(), nullptr);
            }
            botw::abi::call<void>(0x030e0e24u, ref.ptr(),
                                  detail::fieldPtr(detail::ptrOf(mActor), 0x1f8), 0u, 0u, 0u, 0u,
                                  0u, 0xffffffffu);
            botw::abi::call<void>(0x031f9d70u, ref.ptr(), 2u);
        }
    }

    if (detail::readField<u8>(this, 0x24) != 0u) {
        void* mgr = detail::readGlobalPtr(0x1047be88u);
        void* target = nullptr;
        if (detail::readField<u32>(mgr, 0x45c) > 3u)
            target = detail::readPtr(detail::readPtr(mgr, 0x464), 0x0c);
        detail::writeField<u32>(target, 0x32c, 4u);
        botw::abi::call<void>(0x023cd7e8u, this);
    }

    if (!(detail::readField<f32>(this, 0x28) > detail::readGlobal<f32>(0x100a28acu)))
        setFinished();
}

void SiteBossLswordTornadoAttack::leave_() {
    if (detail::readGlobal<u32>(0x104867bcu) == 0u) {
        detail::writeGlobal<u32>(0x104867bcu, 1u);
        detail::writeGlobal<u32>(0x104867b8u, 0x100a2880u);
    }
    auto* boss = reinterpret_cast<TornadoBossView*>(detail::ptrOf(mActor));
    if (boss != nullptr &&
        detail::vcallAt<u32>(boss, 0xe8, 0x0c, detail::globalPtr(0x104867b8u)) == 0u) {
        boss = nullptr;
    }

    const char* key_str = detail::globalPtr<const char>(0x100a28c0u);
    bool has_tornado = false;
    if (boss != nullptr) {
        botw::GuestLocal<sead::SafeString> key1(key_str);
        void* entry = botw::abi::call<void*>(0x031271f0u, boss->mSubBf0, key1.ptr());
        if (botw::abi::call<u32>(0x0378da88u, entry) != 0u)
            has_tornado = true;
    }

    if (has_tornado) {
        botw::GuestLocal<sead::SafeString> key2(key_str);
        botw::GuestLocal<TornadoActorRef> ref{};
        const auto* link =
            botw::abi::call<const TornadoActorLink*>(0x031271f0u, boss->mSubBf0, key2.ptr());
        if (static_cast<s32>(link->mId) != -1) {
            void* lock = botw::abi::call<void*>(0x0378d87cu, detail::ptrOf(link->mPool));
            void* obj =
                botw::abi::call<void*>(0x0378d8dcu, detail::ptrOf(link->mPool),
                                       static_cast<s32>(link->mId), static_cast<u8>(link->mFlag8));
            if (obj != nullptr) {
                if (detail::readGlobal<u32>(0x10485cd8u) == 0u) {
                    detail::writeGlobal<u32>(0x10485cd8u, 1u);
                    detail::writeGlobal<u32>(0x10485cdcu, 0x100a2840u);
                }
                if (detail::vcallAt<u32>(obj, 0xe8, 0x0c, detail::globalPtr(0x10485cdcu)) == 0u)
                    obj = nullptr;
                botw::abi::call<void>(0x031f9dc0u, ref.ptr(), obj);
            }
            if (lock != nullptr)
                botw::abi::call<void>(0x030bb69cu, lock);
        } else {
            botw::abi::call<void>(0x031f9dc0u, ref.ptr(), nullptr);
        }
        botw::abi::call<void>(0x030e0bd0u, ref.ptr(), 0u);
        botw::abi::call<void>(0x031f9d70u, ref.ptr(), 2u);
    }

    botw::abi::call<void>(0x02b7580cu, detail::ptrOf(mActor));
}

BOTW_EXPORT(0x023cd420, &SiteBossLswordTornadoAttack::init_);
BOTW_EXPORT(0x023cd450, &SiteBossLswordTornadoAttack::enter_);
BOTW_EXPORT(0x023cd8dc, &SiteBossLswordTornadoAttack::calc_);
BOTW_EXPORT(0x023cdba4, &SiteBossLswordTornadoAttack::leave_);
BOTW_EXPORT(0x023ce140, &SiteBossLswordTornadoAttack::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x023cdd84, &SiteBossLswordTornadoAttack::loadParams_);

} // namespace uking::action
