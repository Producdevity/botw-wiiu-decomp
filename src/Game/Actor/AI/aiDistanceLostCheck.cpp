#include "Game/Actor/AI/aiDistanceLostCheck.h"

#include <cstring>

#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

namespace {

struct DistanceLostSightQuery {
    be<u32> mVtable{};
    be<u32> mVals04[13]{};
    be<u32> mVal38{};
    u8 mFlag3c{};
    u8 mPad3d[3]{};
    be<u32> mVals40[2]{};
};
BOTW_CHECK_SIZE(DistanceLostSightQuery, 0x48);

struct DistanceLostHearingQuery {
    be<u32> mVtable{};
    be<u32> mVals04[6]{};
};
BOTW_CHECK_SIZE(DistanceLostHearingQuery, 0x1c);

struct DistanceLostTerrorQuery {
    be<u32> mVtable{};
    be<u32> mVal04{};
};
BOTW_CHECK_SIZE(DistanceLostTerrorQuery, 0x08);

void initSightQuery(DistanceLostSightQuery& query, const be<u32>& default_bits,
                    const be<u32>& val38_bits) {
    query.mVtable = 0x100e11e0u;
    for (auto& val : query.mVals04)
        val = default_bits;
    query.mVal38 = val38_bits;
    query.mFlag3c = 0u;
    query.mVals40[0] = default_bits;
    query.mVals40[1] = default_bits;
}

} // namespace

void DistanceLostCheck::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    const be<u32> default_bits = botw::global_at<be<u32>, 0x100e1250u>();
    std::memcpy(&mAddRange, &default_bits, sizeof(be<u32>));

    void* actor = rawPtr(mActor);
    if (void* ai_info = rawPtr(fieldAt<gptr<void>>(actor, 0x38cu)); ai_info != nullptr) {
        const u32 range_type = static_cast<u32>(*mAddAwarenessRangeType_s);
        if (range_type == 1u) {
            const be<u32> val38_bits = botw::global_at<be<u32>, 0x100e1254u>();
            botw::GuestLocal<DistanceLostSightQuery> query;
            initSightQuery(*query, default_bits, val38_bits);
            if (void* sight = rawPtr(fieldAt<gptr<void>>(ai_info, 0x1c4u));
                sight != nullptr && virtualCall<u32>(sight, 0x38u, 3u, query.ptr()) != 0u) {
                std::memcpy(&mAddRange, &query->mVals04[0], sizeof(be<u32>));
            }
        } else if (range_type == 2u) {
            botw::GuestLocal<DistanceLostHearingQuery> query;
            query->mVtable = 0x100e1210u;
            for (auto& val : query->mVals04)
                val = default_bits;
            if (void* hearing = rawPtr(fieldAt<gptr<void>>(ai_info, 0x1c8u));
                hearing != nullptr && virtualCall<u32>(hearing, 0x38u, 3u, query.ptr()) != 0u) {
                std::memcpy(&mAddRange, &query->mVals04[0], sizeof(be<u32>));
            }
        } else if (range_type == 3u) {
            botw::GuestLocal<DistanceLostTerrorQuery> query;
            query->mVtable = 0x100e1230u;
            query->mVal04 = default_bits;
            if (void* terror = rawPtr(fieldAt<gptr<void>>(ai_info, 0x1d0u));
                terror != nullptr && virtualCall<u32>(terror, 0x38u, 3u, query.ptr()) != 0u) {
                std::memcpy(&mAddRange, &query->mVal04, sizeof(be<u32>));
            }
        } else if (range_type == 4u) {
            const be<u32> val38_bits = botw::global_at<be<u32>, 0x100e1254u>();
            botw::GuestLocal<DistanceLostSightQuery> query;
            initSightQuery(*query, default_bits, val38_bits);
            if (void* sight = rawPtr(fieldAt<gptr<void>>(ai_info, 0x1c4u));
                sight != nullptr && virtualCall<u32>(sight, 0x38u, 3u, query.ptr()) != 0u) {
                std::memcpy(&mAddRange, &query->mVals04[6], sizeof(be<u32>));
            }
        }
    }

    mLostTimer.setRange(static_cast<s32>(*mLostTimer_s),
                        static_cast<f32>(botw::global_at<be<f32>, 0x100e1260u>()));
    mLostTimer.start();

    botw::GuestLocal<ksys::act::ai::InlineParamPack> pack;
    botw::abi::call<void>(0x0420cbd8u, pack.ptr(), 32u, 52u, 0x02565eccu);
    fieldAt<be<s32>>(pack.ptr(), 0x680u) = 0;

    botw::GuestLocal<sead::SafeString> key(rodataStr<0x100e1264u>("TargetPos"));
    botw::abi::call<void>(ksys::act::ai::InlineParamPack::kAddVec3, pack.ptr(),
                          rawPtr(mTargetPos_d), key.ptr(), -1);
    aiChangeChildRaw(this, rodataStr<0x100e1270u>(""), pack.ptr());
    botw::abi::call<void>(0x0420cd64u, pack.ptr(), 32u, 52u, 0x02565f68u, 0u, 0u);
}

bool DistanceLostCheck::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ba50u, 0x1048ba54u, 0x100e11d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100e11c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100e11b0u>>(type);
}

bool DistanceLostCheck::isChangeable() const { return forwardChildBool<0x34u>(this); }

bool DistanceLostCheck::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool DistanceLostCheck::isFailed() const { return forwardOrFlagBool<0x02u, 0x24u>(this); }

void DistanceLostCheck::loadParams_() {
    getStaticParam(&mLostTimer_s, "LostTimer");
    getStaticParam(&mAddAwarenessRangeType_s, "AddAwarenessRangeType");
    getStaticParam(&mLostRange_s, "LostRange");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x02565508, &DistanceLostCheck::enter_);
BOTW_EXPORT(0x02565bac, &DistanceLostCheck::loadParams_);
BOTW_EXPORT(0x025654ac, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x025662e8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02566324, &aiPostLeave);
BOTW_EXPORT(0x02566498, &DistanceLostCheck::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02566554, &DistanceLostCheck::isChangeable);
BOTW_EXPORT(0x02566590, &DistanceLostCheck::isFinished);

BOTW_EXPORT(0x025665cc, &DistanceLostCheck::isFailed);

} // namespace uking::ai
