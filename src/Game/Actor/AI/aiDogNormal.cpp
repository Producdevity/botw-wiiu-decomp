// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiDogNormal.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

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
BOTW_EXPORT(0x025682c8, &DogNormal::loadParams_);

BOTW_EXPORT(0x02566f74, &ksys::act::ai::ActionBase::destroyBaseDefault<0x025691c4u>);
BOTW_EXPORT(0x025682c4, &DogNormal::leave_);
BOTW_EXPORT(0x02568edc, &aiHandlePendingChildChange);

} // namespace uking::ai
