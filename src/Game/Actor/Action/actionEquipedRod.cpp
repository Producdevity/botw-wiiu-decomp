// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEquipedRod.h"

#include "Game/Actor/Action/actionCommon.h"
#include <bit>
#include <cstring>

namespace uking::action {

namespace {

struct RodParamEntryView {
    BOTW_PAD(0x00, 0x40);
    be<u32> mField40;
    BOTW_PAD(0x44, 0x0c);
    be<u32> mField50;
    BOTW_PAD(0x54, 0x6c);
    be<f32> mFieldC0;
};
BOTW_CHECK_OFFSET(RodParamEntryView, mField40, 0x40);
BOTW_CHECK_OFFSET(RodParamEntryView, mField50, 0x50);
BOTW_CHECK_OFFSET(RodParamEntryView, mFieldC0, 0xc0);

struct RodParamSubView {
    BOTW_PAD(0x00, 0x240);
    be<u32> mEntryCount;
    gptr<gptr<RodParamEntryView>> mEntries;
};
BOTW_CHECK_OFFSET(RodParamSubView, mEntryCount, 0x240);
BOTW_CHECK_OFFSET(RodParamSubView, mEntries, 0x244);

struct RodParamHolderView {
    BOTW_PAD(0x00, 0x78);
    gptr<RodParamSubView> mSub;
};
BOTW_CHECK_OFFSET(RodParamHolderView, mSub, 0x78);

struct RodActorView {
    BOTW_PAD(0x00, 0x39c);
    gptr<RodParamHolderView> mParamHolder;
};
BOTW_CHECK_OFFSET(RodActorView, mParamHolder, 0x39c);

struct RodMatrix34f {
    u8 data[0x30]{};
};

inline f32 u32ToFloatViaGlobal(u32 value, u32 bias_addr) {
    const u64 bits = (0x43300000ULL << 32) | static_cast<u64>(value ^ 0x80000000u);
    return static_cast<f32>(std::bit_cast<f64>(bits) - detail::readGlobal<f64>(bias_addr));
}

inline void copyFloatBits(be<f32>& dst, u32 src_guest_addr) {
#if BOTW_GUEST_LAYOUT
    std::memcpy(&dst, detail::globalPtr(src_guest_addr), sizeof(dst));
#else
    (void)src_guest_addr;
    dst = 0.0f;
#endif
}

} // namespace

void EquipedRod::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x03267784u, this, params);
    const f32 c0 = detail::readGlobal<f32>(0x1003b1b0u);
    const f32 c1 = detail::readGlobal<f32>(0x1003b1b4u);
    mField50 = c0;
    mField54 = c1;
    mFlag5c = 0;
    mField48 = c1;
    mField58 = 0u;
    mField40 = c0;
    mField4c = c0;
    mField44 = c0;
    mFlag5d = 0;

    if (detail::readGlobal<u32>(0x10486440u) == 0) {
        detail::writeGlobal<u32>(0x10486440u, 1u);
        detail::writeGlobal<u32>(0x104864a4u, 0x1003b170u);
    }

    auto* actor = reinterpret_cast<RodActorView*>(detail::ptrOf(mActor));
    if (actor == nullptr ||
        detail::vcallAt<u32>(actor, 0xe8, 0x0c, detail::globalPtr(0x104864a4u)) == 0) {
        return;
    }

    auto* sub = detail::ptrOf(detail::ptrOf(actor->mParamHolder)->mSub);
    auto* entries = detail::ptrOf(sub->mEntries);
    if (static_cast<u32>(sub->mEntryCount) > 13u)
        entries += 13;
    if (auto* entry = detail::ptrOf(*entries); entry != nullptr) {
        mField60 = static_cast<u32>(entry->mField50);
        mField64 = static_cast<u32>(entry->mField40);
        mMagicRange = static_cast<f32>(entry->mFieldC0);
    }
}

void EquipedRod::loadParams_() {
    botw::abi::call<void>(0x03267a68u, this); // base::loadParams_
    getStaticParam(&mMagicCreateYOffset_s, "MagicCreateYOffset");
    getStaticParam(&mMagicShootVelOffset_s, "MagicShootVelOffset");
    getStaticParam(&mIsAxisYTop_s, "IsAxisYTop");
    getStaticParam(&mIsCreateWeaponPosOffset_s, "IsCreateWeaponPosOffset");
    getStaticParam(&mCreatePosOffset_s, "CreatePosOffset");
    getStaticParam(&mAxisYAngle_s, "AxisYAngle");
    getAITreeVariable(&mMagicCreateUnit_a, "MagicCreateUnit");
}

bool EquipedRod::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488268u, 0x10488264u, 0x1003b150u>,
        sead::RuntimeTypeInfo::TypeNode<0x10486efcu, 0x10486f00u, 0x1003b140u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1003b120u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1003b110u>>(type);
}

void EquipedRod::leave_() { botw::abi::tail_call<void>(0x03267a58u, this); }

void EquipedRod::calc_() {
    botw::abi::call<void>(0x032679b8u, this);
    if (detail::readGlobal<u32>(0x10486440u) == 0u) {
        detail::writeGlobal<u32>(0x10486440u, 1u);
        detail::writeGlobal<u32>(0x104864a4u, 0x1003b170u);
    }

    auto* actor = reinterpret_cast<RodActorView*>(detail::ptrOf(mActor));
    if (actor == nullptr ||
        detail::vcallAt<u32>(actor, 0xe8, 0x0c, detail::globalPtr(0x104864a4u)) == 0u) {
        return;
    }

    botw::GuestLocal<sead::Vector3f> pos{};
    botw::GuestLocal<RodMatrix34f> mtx{};

    if (static_cast<u8>(mFlag5c) != 0u) {
        botw::abi::call<void>(0x037924b4u, &mField4c);
        bool spawned_next = false;
        if (botw::abi::call<u32>(0x0219156cu, this) != 0u &&
            botw::abi::call<u32>(0x021917b8u, this, mtx.ptr()) != 0u &&
            botw::abi::call<u32>(0x0219231cu, this, pos.ptr(), mtx.ptr()) != 0u) {
            const f32 timer = u32ToFloatViaGlobal(static_cast<u32>(mField60), 0x1003b1c8u);
            mField58 = static_cast<u32>(mField58) + 1u;
            mField4c = timer;
            mField50 = timer;
            copyFloatBits(mField54, 0x1003b1b4u);
            void* sub970 = detail::readPtr(actor, 0x970);
            if (sub970 != nullptr && (detail::readField<u8>(sub970, 0x10) & 1u) != 0u) {
                detail::writeField<u8>(sub970, 0x10, detail::readField<u8>(sub970, 0x10) | 4u);
            } else {
                botw::abi::call<void>(0x0219272cu, this, mtx.ptr(), pos.ptr(),
                                      static_cast<u32>(mField58) - 1u);
            }
            spawned_next = true;
        }

        if (!spawned_next && static_cast<s32>(mField58) >= static_cast<s32>(mField64)) {
            void* sub970 = detail::readPtr(actor, 0x970);
            if (sub970 != nullptr && (detail::readField<u8>(sub970, 0x10) & 1u) == 0u)
                botw::abi::call<void>(0x024b3048u, sub970);
        }

        if (detail::vcallAt<u32>(actor, 0xe8, 0x5c4) == 0u)
            return;

        if (static_cast<s32>(mField58) < static_cast<s32>(mField64) &&
            botw::abi::call<u32>(0x021917b8u, this, mtx.ptr()) != 0u &&
            botw::abi::call<u32>(0x0219231cu, this, pos.ptr(), mtx.ptr()) != 0u) {
            const f32 timer = u32ToFloatViaGlobal(static_cast<u32>(mField60), 0x1003b1c8u);
            mField58 = static_cast<u32>(mField58) + 1u;
            mField4c = timer;
            mField50 = timer;
            copyFloatBits(mField54, 0x1003b1b4u);
            void* sub970 = detail::readPtr(actor, 0x970);
            if (sub970 == nullptr || (detail::readField<u8>(sub970, 0x10) & 1u) == 0u) {
                botw::abi::call<void>(0x0219272cu, this, mtx.ptr(), pos.ptr(),
                                      static_cast<u32>(mField58) - 1u);
                if (void* sub970_after = detail::readPtr(actor, 0x970))
                    botw::abi::call<void>(0x024b3048u, sub970_after);
            }
        }
        mField58 = 0u;
        mFlag5c = 0u;
        mFlag5d = 0u;
        return;
    }

    if (botw::abi::call<u32>(0x02193138u, this) != 0u) {
        mFlag5d = botw::abi::call<u8>(0x02193254u, this);
        mFlag5c = 1u;
        if (botw::abi::call<u32>(0x021917b8u, this, mtx.ptr()) == 0u ||
            botw::abi::call<u32>(0x0219231cu, this, pos.ptr(), mtx.ptr()) == 0u) {
            return;
        }
        if (detail::readField<u8>(actor, 0x8a0) != 0u)
            mField68 = detail::readField<u32>(actor, 0x898);
        else
            mField68 = detail::readField<u32>(actor, 0x95c);

        const f32 timer = u32ToFloatViaGlobal(static_cast<u32>(mField60), 0x1003b1c8u);
        mField58 = 1u;
        mField4c = timer;
        mField50 = timer;
        copyFloatBits(mField54, 0x1003b1b4u);
        void* sub970 = detail::readPtr(actor, 0x970);
        if (sub970 != nullptr && (detail::readField<u8>(sub970, 0x10) & 1u) != 0u) {
            detail::writeField<u8>(sub970, 0x10, detail::readField<u8>(sub970, 0x10) | 4u);
            return;
        }
        if (sub970 != nullptr) {
            const f32 val = botw::abi::call<f32>(0x024a29ecu, sub970);
            detail::writeField<f32>(sub970, 0x0c, val);
            detail::writeField<u8>(sub970, 0x10, detail::readField<u8>(sub970, 0x10) & 0xfeu);
        }
        botw::abi::call<void>(0x0219272cu, this, mtx.ptr(), pos.ptr(),
                              static_cast<u32>(mField58) - 1u);
        return;
    }

    const u32 ready = botw::abi::call<u32>(0x021933a0u, this);
    const f32 c_limit = detail::readGlobal<f32>(0x1003b1b8u);
    if ((ready != 0u || botw::abi::call<u32>(0x02191660u, this) != 0u) &&
        botw::abi::call<u32>(0x021917b8u, this, mtx.ptr()) != 0u &&
        botw::abi::call<u32>(0x0219231cu, this, pos.ptr(), mtx.ptr()) != 0u) {
        if (detail::readField<u8>(actor, 0x8a0) != 0u)
            mField68 = detail::readField<u32>(actor, 0x898);
        else
            mField68 = detail::readField<u32>(actor, 0x95c);

        if (botw::abi::call<u32>(0x021933a0u, this) != 0u) {
            const u32 val = botw::abi::call<u32>(0x0219353cu, this);
            const f32 timer = u32ToFloatViaGlobal(val, 0x1003b1c8u);
            mField40 = timer;
            mField44 = timer;
            copyFloatBits(mField48, 0x1003b1b4u);
        }
        if (!(static_cast<f32>(mField40) > c_limit))
            botw::abi::call<void>(0x021935d8u, this, mtx.ptr(), pos.ptr());
        return;
    }

    if (static_cast<f32>(mField40) > c_limit) {
        botw::abi::call<void>(0x037924b4u, &mField40);
        if (!(static_cast<f32>(mField40) > c_limit) &&
            botw::abi::call<u32>(0x021917b8u, this, mtx.ptr()) != 0u &&
            botw::abi::call<u32>(0x0219231cu, this, pos.ptr(), mtx.ptr()) != 0u) {
            botw::abi::call<void>(0x021935d8u, this, mtx.ptr(), pos.ptr());
        }
        return;
    }

    if (botw::abi::call<u32>(0x021942e8u, this) != 0u) {
        if (void* sub970 = detail::readPtr(actor, 0x970))
            botw::abi::call<void>(0x024b3048u, sub970);
        return;
    }

    void* sub970 = detail::readPtr(actor, 0x970);
    if (sub970 != nullptr && (detail::readField<u8>(sub970, 0x10) & 1u) != 0u &&
        botw::abi::call<u32>(0x021943c4u, this) != 0u) {
        if (void* sub970_after = detail::readPtr(actor, 0x970))
            detail::writeField<u8>(sub970_after, 0x10,
                                   detail::readField<u8>(sub970_after, 0x10) | 4u);
    }
}

BOTW_EXPORT(0x02191464, &EquipedRod::enter_);
BOTW_EXPORT(0x02194480, &EquipedRod::calc_);
BOTW_EXPORT(0x02194b68, &EquipedRod::leave_);
BOTW_EXPORT(0x02194b6c, &EquipedRod::loadParams_);

BOTW_EXPORT(0x02194f58, &EquipedRod::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
