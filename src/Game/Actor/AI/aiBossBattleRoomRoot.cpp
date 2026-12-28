// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiBossBattleRoomRoot.h"
#include "Game/Actor/AI/aiGuest.h"
#include "prim/seadSafeString.h"
#include "Game/Actor/actorHelpers.h"
#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionGuestHelpers.h"

#include <array>
#include <cmath>

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

void copyMatrix34fIdent(void* base, s32 offset) {
    for (u32 i = 0; i < 12u; ++i) {
        detail::writeField<u32>(base, offset + static_cast<s32>(i * 4u),
                                detail::readGlobal<u32>(0x10549864u + i * 4u));
    }
}

constexpr u32 kBossRoomOSGetCoreIdAddr = 0x04005070u;

f32 bossRoomGetFrameDelta() {
    void* world_mgr = detail::readGlobalPtr(0x1047c258u);
    const u32 core_id = botw::abi::call<u32>(kBossRoomOSGetCoreIdAddr);
    const u32 slot = detail::readGlobal<u32>(0x1054aba0u + core_id * 4u);
    const s32 offset = 0xc0 + (slot < 3u ? static_cast<s32>(slot * 4u) : 0);
    return detail::readField<f32>(detail::readPtr(world_mgr, offset), 0);
}

void bossRoomMatrixToQuat(const void* self, s32 mtx_offset, std::array<be<f32>, 4>& out) {
    const f32 m00 = detail::readField<f32>(self, mtx_offset + 0x00);
    const f32 m01 = detail::readField<f32>(self, mtx_offset + 0x04);
    const f32 m02 = detail::readField<f32>(self, mtx_offset + 0x08);
    const f32 m10 = detail::readField<f32>(self, mtx_offset + 0x10);
    const f32 m11 = detail::readField<f32>(self, mtx_offset + 0x14);
    const f32 m12 = detail::readField<f32>(self, mtx_offset + 0x18);
    const f32 m20 = detail::readField<f32>(self, mtx_offset + 0x20);
    const f32 m21 = detail::readField<f32>(self, mtx_offset + 0x24);
    const f32 m22 = detail::readField<f32>(self, mtx_offset + 0x28);

    const f32 kOne = botw::global_at<be<f32>, 0x100d6090u>();
    const f32 kQuarter = botw::global_at<be<f32>, 0x100d61b4u>();
    const f32 kHalf = botw::global_at<be<f32>, 0x100d6088u>();
    const f32 kEps = botw::global_at<be<f32>, 0x100d6094u>();

    const f32 s01 = m00 + m11;
    const f32 w2 = kQuarter * ((s01 + m22) + kOne);
    const f32 x2 = -std::fmaf(kHalf, m11 + m22, -w2);
    const f32 y2 = -std::fmaf(kHalf, m22 + m00, -w2);
    const f32 z2 = -std::fmaf(kHalf, s01, -w2);

    if (w2 > x2 && w2 > y2 && w2 > z2) {
        const f32 inv = w2 > kEps ? invSqrt(w2) : kEps;
        const f32 scale = inv * kQuarter;
        out[0] = (m21 - m12) * scale;
        out[1] = (m02 - m20) * scale;
        out[2] = (m10 - m01) * scale;
        out[3] = w2 * inv;
    } else if (x2 > y2 && x2 > z2) {
        const f32 inv = x2 > kEps ? invSqrt(x2) : kEps;
        const f32 scale = inv * kQuarter;
        out[0] = x2 * inv;
        out[1] = (m01 + m10) * scale;
        out[2] = (m02 + m20) * scale;
        out[3] = (m21 - m12) * scale;
    } else if (y2 > z2) {
        const f32 inv = y2 > kEps ? invSqrt(y2) : kEps;
        const f32 scale = inv * kQuarter;
        out[0] = (m10 + m01) * scale;
        out[1] = y2 * inv;
        out[2] = (m12 + m21) * scale;
        out[3] = (m02 - m20) * scale;
    } else {
        const f32 inv = z2 > kEps ? invSqrt(z2) : kEps;
        const f32 scale = inv * kQuarter;
        out[0] = (m20 + m02) * scale;
        out[1] = (m21 + m12) * scale;
        out[2] = z2 * inv;
        out[3] = (m10 - m01) * scale;
    }
}

void initSub20(void* base, s32 offset, u32 val) {
    void* obj = detail::addOffset(base, offset);
    detail::writeField<u32>(obj, 0x0, val);
    detail::writeField<u32>(obj, 0x4, val);
    detail::writeField<u32>(obj, 0x8, 0u);
    detail::writeField<u8>(obj, 0xc, 0u);
    detail::writeField<u32>(obj, 0x10, 0u);
}

} // namespace

BossBattleRoomRoot* BossBattleRoomRoot::construct(BossBattleRoomRoot* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<BossBattleRoomRoot*>(detail::allocObject(0x194u));
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100d6250u);

    for (s32 off = 0x20; off < 0x44; off += 4) {
        detail::writeField<u32>(self, off, 0u);
    }
    copyMatrix34fIdent(self, 0x44);
    copyMatrix34fIdent(self, 0x74);
    copyMatrix34fIdent(self, 0xa4);

    const u32 f_094 = detail::readGlobal<u32>(0x100d6094u);
    const u32 actor_addr = detail::readField<u32>(self, 0x0);

    detail::writeField<u32>(self, 0xd4, actor_addr + 0x3d4u);
    detail::writeField<u32>(self, 0xd8, 0x080000d7u);
    detail::writeField<u8>(self, 0xdc, 0u);
    detail::writeGuestPtr(self, 0xe0, 0x100d6120u);
    initSub20(self, 0xe4, f_094);

    void* sub_f8 = detail::addOffset(self, 0xf8);
    botw::abi::call<void>(0x0378dca0u, sub_f8);
    detail::writeField<u32>(sub_f8, 0x0c, 0xffffffffu);
    detail::writeField<u32>(sub_f8, 0x10, 0xffffffffu);
    detail::writeField<u32>(sub_f8, 0x14, 0u);
    detail::writeField<u32>(sub_f8, 0x18, 0u);
    detail::writeField<u8>(sub_f8, 0x1c, 0u);
    detail::writeGuestPtr(sub_f8, 0x20, 0x101ad5b8u);
    initSub20(self, 0x11c, f_094);

    detail::writeField<u32>(self, 0x130, f_094);
    detail::writeField<u32>(self, 0x134, f_094);
    detail::writeField<u32>(self, 0x138, f_094);
    detail::writeField<u32>(self, 0x13c, f_094);
    detail::writeField<u32>(self, 0x140, f_094);

    const u32 f_150 = detail::readGlobal<u32>(0x100d6150u);
    detail::writeField<u32>(self, 0x144, f_094);
    detail::writeField<u32>(self, 0x148, f_094);
    detail::writeField<u32>(self, 0x14c, f_150);
    detail::writeField<u32>(self, 0x150, f_094);
    detail::writeField<u32>(self, 0x154, f_094);
    detail::writeField<u32>(self, 0x158, f_150);

    detail::writeField<u32>(self, 0x15c, 0u);
    detail::writeField<u32>(self, 0x160, 0xffffffffu);
    detail::writeField<u32>(self, 0x164, 0xffffffffu);
    detail::writeField<u32>(self, 0x168, 0u);
    detail::writeField<u32>(self, 0x16c, 0u);

    detail::writeField<u32>(self, 0x170, f_094);
    for (s32 off = 0x174; off < 0x190; off += 4) {
        detail::writeField<u32>(self, off, 0u);
    }
    detail::writeField<u8>(self, 0x190, 1u);
    return self;
}

bool BossBattleRoomRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b690u, 0x1048b68cu, 0x100d60d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100d60c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100d60b8u>>(type);
}

void BossBattleRoomRoot::loadParams_() {
    getStaticParam(&mFramesRollKeepSecond_s, "FramesRollKeepSecond");
    getStaticParam(&mNumTimesRoll_s, "NumTimesRoll");
    getStaticParam(&mTitleAngle_s, "TitleAngle");
    getStaticParam(&mRollAngle_s, "RollAngle");
    getStaticParam(&mFramesRotate_s, "FramesRotate");
    getStaticParam(&mFramesReset_s, "FramesReset");
    getStaticParam(&mFramesRoll_s, "FramesRoll");
    getStaticParam(&mFramesDelayRoll_s, "FramesDelayRoll");
    getStaticParam(&mFramesRollKeepFirst_s, "FramesRollKeepFirst");
}

void BossBattleRoomRoot::leave_() {
    constexpr u32 kFadeLog = 0x100d6138u;
    constexpr u32 kRemoveBody = 0x03485f68u;
    mSound.fade(kFadeLog);
    if (auto* body = detail::ptrOf(mBody))
        botw::abi::call<void>(kRemoveBody, body);
}

bool BossBattleRoomRoot::handleMessage_(const ksys::Message* message) {
    constexpr u32 kResetMessage = 0x080000d7u;
    constexpr s32 kGetData = 0x2c;
    constexpr s32 kResetType = 0x08;
    constexpr u32 kResetType_Battle = 1;
    constexpr u32 kReceive = 0x02b37068u;
    if (uking::actor::getMessageType(message) == kResetMessage && mMessage.mIsReceived != 0u) {
        const auto* data = detail::vcallAt<const void*>(message, 0x00, kGetData);
        if (detail::readField<u32>(data, kResetType) != kResetType_Battle)
            return false;
        mMessage.reset();
    }
    return mMessage.mIsReceived == 0u && botw::abi::call<u32>(kReceive, &mMessage, message) != 0u;
}

bool BossBattleRoomRoot::init_(sead::Heap* heap) {
    constexpr u32 kCreateArea = 0x03be2a38u;
    constexpr u32 kSetAreaPosition = 0x03be18b8u;
    constexpr u32 kFindBody = 0x037a7f44u;
    constexpr u32 kAreaName = 0x100d6178u;
    constexpr u32 kBodyParts = 0x100d6188u;
    constexpr u32 kAirFloor = 0x100d6198u;
    constexpr u32 kUnitY = 0x10549de8u;
    constexpr s32 kShapeVtable = 0x08;
    constexpr s32 kSetRadius = 0x3c;
    constexpr s32 kSetOffset = 0x4c;
    constexpr s32 kAreaFlags = 0x68;
    constexpr u32 kAreaFlags_FixedPosition = 1;
    constexpr u32 kAreaFlags_FixedRotation = 2;
    constexpr f32 kAreaRadius = 50.0f;
    constexpr f32 kAreaHeight = -25.0f;
    if (detail::ptrOf(mBattleArea) == nullptr) {
        botw::GuestLocal<sead::SafeString> name(sead::SafeString::fromGuestAddr(kAreaName));
        mBattleArea = botw::abi::call<void*>(kCreateArea, name.ptr(), heap);
        if (auto* area = detail::ptrOf(mBattleArea)) {
            botw::GuestLocal<sead::Vector3f> position(
                uking::actor::actorView(mActor)->getPosition());
            botw::abi::call<void>(kSetAreaPosition, area, position.ptr());
            for (const u32 flag : {kAreaFlags_FixedPosition, kAreaFlags_FixedRotation}) {
                auto* flags = detail::fieldPtr<u8>(detail::ptrOf(mBattleArea), kAreaFlags);
                *flags = static_cast<u8>(*flags & ~flag);
            }
            detail::vcallAt<void>(detail::ptrOf(mBattleArea), kShapeVtable, kSetRadius,
                                  kAreaRadius);
            const auto& up = *detail::globalPtr<const sead::Vector3f>(kUnitY);
            botw::GuestLocal<sead::Vector3f> offset(
                sead::Vector3f{up.x * kAreaHeight, up.y * kAreaHeight, up.z * kAreaHeight});
            detail::vcallAt<void>(detail::ptrOf(mBattleArea), kShapeVtable, kSetOffset,
                                  offset.ptr());
        }
    }
    mIsFirstCalc = 1;
    mBody = botw::abi::call<void*>(kFindBody, detail::ptrOf(mActor),
                                   detail::globalPtr<const char>(kBodyParts),
                                   detail::globalPtr<const char>(kAirFloor));
    if (detail::ptrOf(mBody) != nullptr)
        mMainBody = detail::ptrOf(uking::actor::actorView(mActor)->mMainBody);
    return true;
}

void BossBattleRoomRoot::enter_(ksys::act::ai::InlineParamPack* /*params*/) {
    void* body = detail::ptrOf(mBody);
    if (body == nullptr)
        return;
    void* main_body = detail::ptrOf(mMainBody);
    if (main_body == nullptr)
        return;

    botw::abi::call<void>(0x02520d40u, this, 1u);
    botw::abi::call<void>(0x03488a30u, main_body, detail::addOffset(this, 0x44));

    detail::writeField<u32>(this, 0x13c, detail::readField<u32>(this, 0x60));
    detail::writeField<u32>(this, 0x170, detail::readGlobal<u32>(0x100d6094u));
    detail::writeField<u32>(this, 0x15c, 0u);
    detail::writeField<u32>(this, 0x140, detail::readField<u32>(this, 0x70));
    detail::writeField<u32>(this, 0x138, detail::readField<u32>(this, 0x50));

    botw::abi::call<void>(0x03485e4cu, body);
    botw::abi::call<void>(0x03487920u, body);
    botw::GuestLocal<be<u32>> mode(4u);
    botw::abi::call<void>(0x0348792cu, body, mode.ptr());

    detail::writeField<u32>(body, 0x50, detail::readField<u32>(body, 0x50) | 0x200u);

    const u32 delay_bits =
        static_cast<u32>(*reinterpret_cast<const be<u32>*>(detail::ptrOf(mFramesDelayRoll_s)));
    mIsFirstCalc = 1;
    detail::writeField<u32>(this, 0x148, delay_bits);
    detail::writeField<u32>(this, 0x144, delay_bits);
    detail::writeField<u32>(this, 0x15c, detail::readField<u32>(this, 0x15c) | 0x20u);
}

void BossBattleRoomRoot::calc_() {
    void* main_body = detail::ptrOf(mMainBody);
    if (!main_body)
        return;

    if (mMessage.mIsReceived != 0u) {
        botw::abi::call<void>(0x02521d40u, this);
    }

    const f32 kZero = botw::global_at<be<f32>, 0x100d616cu>();
    u32 flags = detail::readField<u32>(this, 0x15c);
    if ((flags & 8u) != 0u) {
        botw::abi::call<void>(0x037924b4u, detail::addOffset(this, 0x150));
        if (detail::readField<f32>(this, 0x150) <= kZero) {
            if (detail::readField<s32>(this, 0x174) <
                detail::readField<s32>(detail::ptrOf(mNumTimesRoll_s), 0x0)) {
                botw::abi::call<void>(0x02521758u, this);
            } else {
                botw::abi::call<void>(0x02521a50u, this);
            }
        }
        flags = detail::readField<u32>(this, 0x15c);
    }

    if ((flags & 1u) == 0u && (flags & 2u) == 0u && (flags & 4u) == 0u) {
        const void* zero_vec = detail::globalPtr(0x10549dd0u);
        botw::abi::call<void>(0x03489868u, main_body, zero_vec, kZero);
        botw::abi::call<void>(0x03489868u, detail::ptrOf(mBody), zero_vec, kZero);
        mSound.fade(0x100d6138u);
        return;
    }

    botw::GuestLocal<std::array<be<f32>, 4>> quat_from{};
    botw::GuestLocal<std::array<be<f32>, 4>> quat_to{};
    bossRoomMatrixToQuat(this, 0x44, *quat_from);
    bossRoomMatrixToQuat(this, 0x74, *quat_to);

    const f32 kOne = botw::global_at<be<f32>, 0x100d6090u>();
    const f32 kThree = botw::global_at<be<f32>, 0x100d6154u>();
    const f32 kNegTwo = botw::global_at<be<f32>, 0x100d61b8u>();

    botw::GuestLocal<std::array<be<f32>, 4>> quat_out{};
    const f32 progress = detail::readField<f32>(this, 0x170);
    if (kOne - progress > kZero) {
        const u32 cur_flags = detail::readField<u32>(this, 0x15c);
        const f32 dt = bossRoomGetFrameDelta();
        const void* duration_ptr = nullptr;
        if ((cur_flags & 1u) != 0u) {
            duration_ptr = detail::ptrOf(mFramesRotate_s);
        } else if ((cur_flags & 4u) != 0u) {
            duration_ptr = detail::ptrOf(mFramesRoll_s);
        } else {
            duration_ptr = detail::ptrOf(mFramesReset_s);
        }
        const f32 duration = detail::readField<f32>(duration_ptr, 0x0);
        const f32 t = std::fmaf(kOne / duration, dt, progress);
        detail::writeField<f32>(this, 0x170, t);
        const f32 smooth = (t * t) * std::fmaf(kNegTwo, t, kThree);
        botw::abi::call<void>(0x03c7012cu, quat_from.ptr(), quat_to.ptr(), quat_out.ptr(), smooth);
    } else {
        const u32 cur_flags = detail::readField<u32>(this, 0x15c);
        if ((cur_flags & 1u) != 0u) {
            botw::abi::call<void>(0x02521990u, this);
        } else if ((cur_flags & 4u) != 0u) {
            botw::abi::call<void>(0x02521a50u, this);
        } else if ((cur_flags & 2u) != 0u) {
            botw::abi::call<void>(0x02521c3cu, this);
        }
        detail::writeField<f32>(this, 0x170, kOne);
        botw::abi::call<void>(0x02522274u, this);
        botw::abi::call<void>(0x03c7012cu, quat_from.ptr(), quat_to.ptr(), quat_out.ptr(), kOne);
    }

    botw::GuestLocal<std::array<be<u32>, 12>> mtx{};
    botw::abi::call<void>(0x02017754u, mtx.ptr(), quat_out.ptr());
    detail::writeField<u32>(mtx.ptr(), 0x0c, detail::readField<u32>(this, 0x138));
    detail::writeField<u32>(mtx.ptr(), 0x1c, detail::readField<u32>(this, 0x13c));
    detail::writeField<u32>(mtx.ptr(), 0x2c, detail::readField<u32>(this, 0x140));

    botw::abi::call<void>(0x0348ab18u, main_body, mtx.ptr(), kZero);
    botw::abi::call<void>(0x0348ab18u, detail::ptrOf(mBody), mtx.ptr(), kZero);
    botw::abi::call<void>(0x025222d0u, this);

    if (void* battle_area = detail::ptrOf(mBattleArea); battle_area != nullptr) {
        botw::GuestLocal<std::array<be<u32>, 12>> area_mtx{};
        detail::copyWords(area_mtx.ptr(), mtx.ptr(), 12u);
        const void* actor = detail::ptrOf(mActor);
        detail::writeField<u32>(area_mtx.ptr(), 0x0c, detail::readField<u32>(actor, 0x204));
        detail::writeField<u32>(area_mtx.ptr(), 0x1c, detail::readField<u32>(actor, 0x214));
        detail::writeField<u32>(area_mtx.ptr(), 0x2c, detail::readField<u32>(actor, 0x224));
        botw::abi::call<void>(0x03be1790u, battle_area, area_mtx.ptr());
    }
}

BOTW_EXPORT(0x025207c0, &BossBattleRoomRoot::construct);
BOTW_EXPORT(0x0252366c, &BossBattleRoomRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x025232e8, &BossBattleRoomRoot::loadParams_);
BOTW_EXPORT(0x0252323c, &BossBattleRoomRoot::leave_);
BOTW_EXPORT(0x0252343c, &BossBattleRoomRoot::handleMessage_);
BOTW_EXPORT(0x02522014, &BossBattleRoomRoot::init_);
BOTW_EXPORT(0x02522180, &BossBattleRoomRoot::enter_);
BOTW_EXPORT(0x02522350, &BossBattleRoomRoot::calc_);

} // namespace uking::ai
