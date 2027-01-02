// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include <limits>

#include "Game/Actor/actorHelpers.h"
#include "KingSystem/ActorSystem/actAiActionBase.h"
#include "container/seadBuffer.h"

namespace uking::action {

class ChemicalStayObject : public ksys::act::ai::Action {
  public:
    static ChemicalStayObject* construct(ChemicalStayObject* self, const InitArg* arg);
    static void destroy(ChemicalStayObject* self, u32 flags);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    /// Moves from the initial value towards zero, or up if the rate is positive.
    struct Timer {
        be<f32> mValue;
        be<f32> mInitialValue;
        be<f32> mRate;

        void start(f32 value, f32 rate) {
            mInitialValue = value;
            mValue = value;
            mRate = rate;
        }
        bool isRunning() const { return mValue > std::numeric_limits<f32>::epsilon(); }
        void update() { botw::abi::call<void>(0x037924b4u, this); }
    };
    BOTW_CHECK_SIZE(Timer, 0x0c);

    /// Attachment to a bone of another actor.
    struct Attachment {
        static constexpr s32 kVtableOffset = 0x14;

        actor::ProcLink mLink;
        BOTW_PAD(0x0c, 0x08);
        gptr<const void> mVtable;
        gptr<const char> mBoneName;
        actor::BoneKey mBoneKey;
        BOTW_PAD(0x20, 0x1c);
        actor::Mtx34 mOffset;
        BOTW_PAD(0x6c, 0x04);
    };
    BOTW_CHECK_OFFSET(Attachment, mVtable, 0x14);
    BOTW_CHECK_OFFSET(Attachment, mBoneKey, 0x1c);
    BOTW_CHECK_OFFSET(Attachment, mOffset, 0x3c);
    BOTW_CHECK_SIZE(Attachment, 0x70);

    void destroyCreatedLinks();
    void startGrowing();
    u32 resetChemical();
    void startAttack(u32 attributes);
    void fly(void* body);
    void bindToParent();
    void grow();
    void finish();

    gptr<const be<s32>> mAtAttr_s{};
    gptr<const be<f32>> mDeleteTime_s{};
    gptr<const be<f32>> mCurveAng_s{};
    gptr<const be<f32>> mReduceVelRate_s{};
    gptr<const be<f32>> mCurveAngRandomRange_s{};
    gptr<const be<f32>> mReduceVelRandomRange_s{};
    gptr<const be<f32>> mSideAmplitude_s{};
    gptr<const be<bool>> mIsBindToGeneratedActor_s{};
    gptr<const be<bool>> mIsChemicalAttack_s{};
    sead::SafeString mBindNodeName_s{};
    gptr<const sead::Vector3f> mBindOffset_s{};
    gptr<const be<s32>> mAttackPower_m{};
    gptr<const be<s32>> mAtMinDamage_m{};
    gptr<const be<s32>> mCreateLimit_m{};
    gptr<const be<f32>> mScaleTime_m{};
    be<f32> mScaleStep{};
    be<f32> mTargetScale{};
    u8 mIsBound{};
    BOTW_PAD(0x59, 0x03);
    be<f32> mVelocityRate{};
    be<f32> mCurveAngle{};
    BOTW_PAD(0x64, 0x04);
    be<s32> mCreatedNum{};
    BOTW_PAD(0x6c, 0x04);
    u8 mIsFirstCreate{};
    BOTW_PAD(0x71, 0x03);
    sead::Vector3f mLastCreatePos{};
    Timer mDeleteTimer{};
    /// The value is the phase of the sideways movement.
    Timer mSwayTimer{};
    Timer mCreateTimer{};
    Attachment mAttachment{};
    actor::ProcLink mParentLink{};
    sead::Buffer<actor::ProcLink> mCreatedLinks{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ChemicalStayObject, mAtAttr_s, 0x10);
        BOTW_CHECK_OFFSET(ChemicalStayObject, mDeleteTime_s, 0x14);
        BOTW_CHECK_OFFSET(ChemicalStayObject, mCurveAng_s, 0x18);
        BOTW_CHECK_OFFSET(ChemicalStayObject, mReduceVelRate_s, 0x1c);
        BOTW_CHECK_OFFSET(ChemicalStayObject, mCurveAngRandomRange_s, 0x20);
        BOTW_CHECK_OFFSET(ChemicalStayObject, mReduceVelRandomRange_s, 0x24);
        BOTW_CHECK_OFFSET(ChemicalStayObject, mSideAmplitude_s, 0x28);
        BOTW_CHECK_OFFSET(ChemicalStayObject, mIsBindToGeneratedActor_s, 0x2c);
        BOTW_CHECK_OFFSET(ChemicalStayObject, mIsChemicalAttack_s, 0x30);
        BOTW_CHECK_OFFSET(ChemicalStayObject, mBindNodeName_s, 0x34);
        BOTW_CHECK_OFFSET(ChemicalStayObject, mBindOffset_s, 0x3c);
        BOTW_CHECK_OFFSET(ChemicalStayObject, mAttackPower_m, 0x40);
        BOTW_CHECK_OFFSET(ChemicalStayObject, mAtMinDamage_m, 0x44);
        BOTW_CHECK_OFFSET(ChemicalStayObject, mCreateLimit_m, 0x48);
        BOTW_CHECK_OFFSET(ChemicalStayObject, mScaleTime_m, 0x4c);
        BOTW_CHECK_OFFSET(ChemicalStayObject, mScaleStep, 0x50);
        BOTW_CHECK_OFFSET(ChemicalStayObject, mTargetScale, 0x54);
        BOTW_CHECK_OFFSET(ChemicalStayObject, mIsBound, 0x58);
        BOTW_CHECK_OFFSET(ChemicalStayObject, mVelocityRate, 0x5c);
        BOTW_CHECK_OFFSET(ChemicalStayObject, mCurveAngle, 0x60);
        BOTW_CHECK_OFFSET(ChemicalStayObject, mCreatedNum, 0x68);
        BOTW_CHECK_OFFSET(ChemicalStayObject, mIsFirstCreate, 0x70);
        BOTW_CHECK_OFFSET(ChemicalStayObject, mLastCreatePos, 0x74);
        BOTW_CHECK_OFFSET(ChemicalStayObject, mDeleteTimer, 0x80);
        BOTW_CHECK_OFFSET(ChemicalStayObject, mSwayTimer, 0x8c);
        BOTW_CHECK_OFFSET(ChemicalStayObject, mCreateTimer, 0x98);
        BOTW_CHECK_OFFSET(ChemicalStayObject, mAttachment, 0xa4);
        BOTW_CHECK_OFFSET(ChemicalStayObject, mParentLink, 0x114);
        BOTW_CHECK_OFFSET(ChemicalStayObject, mCreatedLinks, 0x120);
    }
};
BOTW_CHECK_SIZE(ChemicalStayObject, 0x128);

} // namespace uking::action
