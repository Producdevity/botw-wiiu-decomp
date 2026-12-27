// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiDogNormal.h"

#include <cmath>

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace {

struct DogHomeDataView {
    BOTW_PAD(0x00, 0x38);
    be<u32> mPosX{};
    be<u32> mPosY{};
    be<u32> mPosZ{};
};
BOTW_CHECK_OFFSET(DogHomeDataView, mPosX, 0x38);
BOTW_CHECK_OFFSET(DogHomeDataView, mPosY, 0x3c);
BOTW_CHECK_OFFSET(DogHomeDataView, mPosZ, 0x40);

struct RawVec3 {
    be<u32> x{};
    be<u32> y{};
    be<u32> z{};
};
BOTW_CHECK_SIZE(RawVec3, 0x0c);

bool resolveDogActorLink(const void* link_slot, void* link_buf) {
    const u32 id = fieldAt<be<u32>>(link_slot, 0x4u);
    if (id == 0xffffffffu) {
        botw::abi::call<void>(0x031f9dc0u, link_buf, nullptr);
        return false;
    }
    void* const mgr_id = rawPtr(fieldAt<gptr<void>>(link_slot, 0x0u));
    void* const lock = botw::abi::call<void*>(0x0378d87cu, mgr_id);
    const u32 gen = fieldAt<u8>(link_slot, 0x8u);
    void* resolved = botw::abi::call<void*>(0x0378d8dcu, mgr_id, id, gen);
    u32 res = 0u;
    if (resolved != nullptr) {
        if (botw::global_at<be<s32>, 0x10485cd8u>() == 0) {
            botw::global_at<be<s32>, 0x10485cd8u>() = 1;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x100e1638u;
        }
        if (virtualCall<u32>(resolved, 0xe8u, 0u, botw::global_ptr_at<u8, 0x10485cdcu>()) == 0u)
            resolved = nullptr;
        res = botw::abi::call<u32>(0x031f9dc0u, link_buf, resolved);
    }
    if (lock != nullptr)
        botw::abi::call<void>(0x030bb69cu, lock);
    return res != 0u;
}

bool isCurrentChildGuest(const DogNormal* self, u32 name_addr) {
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(name_addr));
    return botw::abi::call<u32>(0x037b82e8u, self, key.ptr()) != 0u;
}

} // namespace

DogNormal* DogNormal::construct(DogNormal* self, const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<DogNormal*>(kOperatorNew, 0x320u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0256906cu, self, arg);
    self->mVtable = gptr<const void>::from_raw(0x100e196cu);

    for (u32 off = 0x29cu; off <= 0x2dcu; off += 4u)
        fieldAt<be<u32>>(self, off) = 0u;

    const u32 val_1668 = static_cast<u32>(botw::global_at<be<u32>, 0x100e1668u>());
    const u32 val_166c = static_cast<u32>(botw::global_at<be<u32>, 0x100e166cu>());
    fieldAt<be<u32>>(self, 0x2e0u) = val_1668;
    fieldAt<be<u32>>(self, 0x2e4u) = val_1668;
    fieldAt<be<u32>>(self, 0x2e8u) = val_166c;
    for (u32 off = 0x2ecu; off <= 0x300u; off += 4u)
        fieldAt<be<u32>>(self, off) = val_1668;

    if (static_cast<s32>(botw::global_at<be<s32>, 0x10485d38u>()) == 0) {
        botw::global_at<be<s32>, 0x10485d38u>() = 1;
        botw::global_at<be<u32>, 0x10486b1cu>() = 0x7fc00000u;
    }
    const u32 nan_bits = static_cast<u32>(botw::global_at<be<u32>, 0x10486b1cu>());
    fieldAt<be<u32>>(self, 0x304u) = nan_bits;
    fieldAt<be<u32>>(self, 0x308u) = nan_bits;
    fieldAt<be<u32>>(self, 0x30cu) = nan_bits;
    fieldAt<be<u32>>(self, 0x310u) = nan_bits;
    fieldAt<be<u32>>(self, 0x314u) = val_1668;
    fieldAt<be<u32>>(self, 0x318u) = 0u;
    fieldAt<be<u16>>(self, 0x31cu) = 0u;
    return self;
#else
    (void)arg;
    return self;
#endif
}

bool DogNormal::init_(sead::Heap* heap) {
    if (!botw::abi::call<bool>(0x02569218u, this, heap))
        return false;

    auto* home = botw::abi::call<const DogHomeDataView*>(0x02566fc8u, this);
    if (!home || botw::abi::call<bool>(0x0313ab34u, home))
        return true;

    mDogFlags = static_cast<u16>(static_cast<u16>(mDogFlags) | 1u);
    botw::GuestLocal<RawVec3> pos;
    pos->x = home->mPosX;
    pos->y = home->mPosY;
    pos->z = home->mPosZ;
    mHomePosX = pos->x;
    mHomePosY = pos->y;
    mHomePosZ = pos->z;
    botw::abi::call<void>(0x031380f0u, pos.ptr(), home);
    f32 ground_y{};
    const u32 y_bits = static_cast<u32>(pos->y);
    std::memcpy(&ground_y, &y_bits, sizeof(ground_y));
    mHomeGroundY = static_cast<f32>(static_cast<f64>(ground_y));
    return true;
}

void DogNormal::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0256921cu, this, params);
    const f32 rate = *mFriendTickRate_s;
    mFriendTickTimer = rate;
    mFriendTickDuration = rate;
}

void DogNormal::calc_() {
    namespace detail = uking::action::detail;
    botw::GuestLocal<LocalStorage<0xc>> link_buf;
    detail::writeField<u8>(link_buf.ptr(), 0x0, 0u);
    detail::writeField<u32>(link_buf.ptr(), 0x4, 0u);
    detail::writeField<u8>(link_buf.ptr(), 0x8, 0u);

    const void* const link_1 = botw::abi::call<const void*>(0x02b62ba8u);
    if (!resolveDogActorLink(link_1, link_buf.ptr())) {
        setFailed();
        botw::abi::call<void>(0x031f9d70u, link_buf.ptr(), 2u);
        return;
    }

    if (botw::abi::call<u32>(0x030e63ccu, link_buf.ptr()) != 0u) {
        void* const mgr_3f38 = rawPtr(botw::global_at<gptr<void>, 0x10463f38u>());
        if (!resolveDogActorLink(detail::fieldPtr<const u8>(mgr_3f38, 0x40), link_buf.ptr())) {
            setFailed();
            botw::abi::call<void>(0x031f9d70u, link_buf.ptr(), 2u);
            return;
        }
    }

    mPrevPlayerPosX = detail::readField<u32>(&mPlayerPos.x, 0x0);
    mPrevPlayerPosY = detail::readField<u32>(&mPlayerPos.y, 0x0);
    mPrevPlayerPosZ = detail::readField<u32>(&mPlayerPos.z, 0x0);
    const void* const mtx = botw::abi::call<const void*>(0x030e3a9cu, link_buf.ptr());
    mPlayerPos.x = *detail::fieldPtr<const be<f32>>(mtx, 0x0c);
    mPlayerPos.y = *detail::fieldPtr<const be<f32>>(mtx, 0x1c);
    mPlayerPos.z = *detail::fieldPtr<const be<f32>>(mtx, 0x2c);

    if (botw::abi::call<u32>(0x0256716cu, this) != 0u) {
        mDogFlags = static_cast<u16>(static_cast<u16>(mDogFlags) | 0x20u);
        botw::abi::call<void>(0x02567458u, this);
        botw::abi::call<void>(0x031f9d70u, link_buf.ptr(), 2u);
        return;
    }
    mDogFlags = static_cast<u16>(static_cast<u16>(mDogFlags) & ~0x20u);

    botw::abi::call<void>(0x02569af8u, this);
    botw::abi::call<void>(0x03713060u, detail::readPtr(detail::ptrOf(mActor), 0x394), 0x10u, 0u,
                          static_cast<f64>(static_cast<f32>(mFriendliness)));

    ksys::act::ai::ActionBase* const cur_child = vcallGetCurrentChild();
    if (vcallSelf<u32, 0x2cu>(this) == 0u && vcallSelf<u32, 0x24u>(this) == 0u &&
        cur_child != nullptr) {
        const u32 c_zero_bits = static_cast<u32>(botw::global_at<be<u32>, 0x100e1668u>());
        const f32 c_zero = static_cast<f32>(botw::global_at<be<f32>, 0x100e1668u>());
        if (vcallSelf<u32, 0x2cu>(cur_child) != 0u || vcallSelf<u32, 0x24u>(cur_child) != 0u) {
            if (isCurrentChildGuest(this, 0x100e1750u)) {
                vcallSelf<u32, 0x24u>(cur_child);
                detail::writeField<u32>(&mFriendliness, 0x0, c_zero_bits);
                botw::abi::call<u32>(0x027f1624u, this);
            } else if (isCurrentChildGuest(this, 0x100e1760u)) {
                vcallSelf<u32, 0x24u>(cur_child);
                const f32 next_f = static_cast<f32>(mFriendliness) +
                                   static_cast<f32>(botw::global_at<be<f32>, 0x100e16e0u>());
                if (c_zero > next_f) {
                    detail::writeField<u32>(&mFriendliness, 0x0, c_zero_bits);
                } else {
                    const f32 max_f = static_cast<f32>(botw::global_at<be<f32>, 0x100e16dcu>());
                    mFriendliness = next_f > max_f ? max_f : next_f;
                }
                botw::abi::call<u32>(0x027f1624u, this);
            } else if (isCurrentChildGuest(this, 0x100e176cu)) {
                if ((static_cast<u16>(mDogFlags) & 2u) == 0u)
                    botw::abi::call<u32>(0x027f1624u, this);
                else
                    botw::abi::call<void>(0x0256793cu, this);
            }
        } else {
            mDogFlags = static_cast<u16>(static_cast<u16>(mDogFlags) & ~0x10u);
            botw::abi::call<void>(0x02567458u, this);
            if (isCurrentChildGuest(this, 0x100e1760u)) {
                if ((static_cast<u16>(mDogFlags) & 2u) == 0u)
                    botw::abi::call<u32>(0x027f1624u, this);
            } else if (botw::abi::call<u32>(0x025672c8u, this) != 0u &&
                       vcallSelf<u32, 0x34u>(cur_child) != 0u &&
                       (static_cast<u16>(mDogFlags) & 2u) != 0u &&
                       (static_cast<u16>(mDogFlags) & 0x10u) == 0u) {
                botw::abi::call<void>(0x0256793cu, this);
            }

            bool check_look = true;
            if (!isCurrentChildGuest(this, 0x100e1748u) ||
                !(static_cast<f32>(mFriendliness) >=
                  static_cast<f32>(botw::global_at<be<f32>, 0x100e1738u>()))) {
                if (!isCurrentChildGuest(this, 0x100e1760u))
                    check_look = false;
            }

            if (check_look) {
                const void* const actor = detail::ptrOf(mActor);
                const f32 pos_x = detail::readField<f32>(actor, 0x204);
                const f32 pos_y = detail::readField<f32>(actor, 0x214);
                const f32 pos_z = detail::readField<f32>(actor, 0x224);
                const f32 front_x = detail::readField<f32>(actor, 0x200);
                const f32 front_y = detail::readField<f32>(actor, 0x210);
                const f32 front_z = detail::readField<f32>(actor, 0x220);

                f32 dir_x = static_cast<f32>(mPlayerPos.x) - pos_x;
                f32 dir_y = static_cast<f32>(mPlayerPos.y) - pos_y;
                f32 dir_z = static_cast<f32>(mPlayerPos.z) - pos_z;
                const f32 sq_len = std::fma(dir_z, dir_z, std::fma(dir_x, dir_x, dir_y * dir_y));
                if (sq_len > c_zero) {
                    const f32 inv_len = invSqrt(sq_len);
                    dir_x *= inv_len;
                    dir_y *= inv_len;
                    dir_z *= inv_len;
                }
                const f32 dot = std::fma(front_z, dir_z, front_x * dir_x + front_y * dir_y);

                const f32 horiz_dx = static_cast<f32>(mPlayerPos.x) - pos_x;
                const f32 horiz_dz = static_cast<f32>(mPlayerPos.z) - pos_z;
                const f32 horiz_sq = std::fma(horiz_dx, horiz_dx, horiz_dz * horiz_dz);
                if (horiz_sq >= static_cast<f32>(botw::global_at<be<f32>, 0x100e1744u>())) {
                    const f32 cos_limit = botw::abi::call<f32>(
                        0x04210d48u, static_cast<f64>(static_cast<f32>(*mAngleTurnToPlayer_s)));
                    if (!(dot > cos_limit)) {
                        void* const sub_i = botw::abi::call<void*>(0x030e4334u, link_buf.ptr());
                        botw::abi::call<void>(0x02567a40u, this, &mPlayerPos, sub_i);
                        mDogFlags = static_cast<u16>(static_cast<u16>(mDogFlags) | 0x10u);
                    }
                }
            }
        }
    }

    botw::abi::call<void>(0x031f9d70u, link_buf.ptr(), 2u);
}

void DogNormal::loadParams_() {
    botw::abi::call<void>(0x02569f00u, this); // uking::ai::DomesticNormal::loadParams_
    getStaticParam(&mNumFriendlyFoodForLeadTreasure_s, "NumFriendlyFoodForLeadTreasure");
    getStaticParam(&mMaxFollowDist_s, "MaxFollowDist");
    getStaticParam(&mMaxFollowFriendDecayRate_s, "MaxFollowFriendDecayRate");
    getStaticParam(&mFoodFriendRate_s, "FoodFriendRate");
    getStaticParam(&mFoodFriendDist_s, "FoodFriendDist");
    getStaticParam(&mNearFriendRate_s, "NearFriendRate");
    getStaticParam(&mNearFriendDist_s, "NearFriendDist");
    getStaticParam(&mFarFriendDecayRate_s, "FarFriendDecayRate");
    getStaticParam(&mFarFriendDist_s, "FarFriendDist");
    getStaticParam(&mFarFriendFriendlyDist_s, "FarFriendFriendlyDist");
    getStaticParam(&mAttackFriendDecayRate_s, "AttackFriendDecayRate");
    getStaticParam(&mFriendTickRate_s, "FriendTickRate");
    getStaticParam(&mNoMoveFriendDecayRate_s, "NoMoveFriendDecayRate");
    getStaticParam(&mNoMoveThreshold_s, "NoMoveThreshold");
    getStaticParam(&mFramesKeepMaxFriendly_s, "FramesKeepMaxFriendly");
    getStaticParam(&mFramesStayAfterLead_s, "FramesStayAfterLead");
    getStaticParam(&mAngleTurnToPlayer_s, "AngleTurnToPlayer");
}

void DogNormal::leave_() { botw::abi::call<void>(0x02569efcu, this); }

BOTW_EXPORT(0x02566d04, &DogNormal::construct);
BOTW_EXPORT(0x0256702c, &DogNormal::init_);
BOTW_EXPORT(0x02567128, &DogNormal::enter_);
BOTW_EXPORT(0x02567b50, &DogNormal::calc_);
BOTW_EXPORT(0x025682c8, &DogNormal::loadParams_);

BOTW_EXPORT(0x02566f74, &ksys::act::ai::ActionBase::destroyBaseDefault<0x025691c4u>);
BOTW_EXPORT(0x025682c4, &DogNormal::leave_);
BOTW_EXPORT(0x02568edc, &aiHandlePendingChildChange);

} // namespace uking::ai
