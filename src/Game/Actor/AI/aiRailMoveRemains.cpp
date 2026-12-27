// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiRailMoveRemains.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

using RailMoveRemainsTypeNode =
    sead::RuntimeTypeInfo::TypeNode<0x1048a240u, 0x1048b98cu, 0x10144848u>;

bool isCurrentChildNamed(const ksys::act::ai::Ai* self, u32 str_addr) {
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(str_addr));
    return botw::abi::call<u32>(kAiIsCurrentChild, self, key.ptr()) != 0u;
}

void setDynamicParamVec3(ksys::act::ai::ActionBase* child, const void* vec, u32 key_addr) {
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(key_addr));
    ksys::act::ai::GhsPmf pmf{};
    pmf.delta = 0;
    pmf.index = -1;
    pmf.fn_or_vptr_off = 0x0284a940u;

    ksys::act::ai::ActionBase* node = child;
    while (true) {
        if (node->mFlags.isOn(ksys::act::ai::ActionBase::Flag_80)) {
            const s32 count = node->vcallGetNumChildren();
            for (s32 i = 0; i < count; ++i) {
                ksys::act::ai::ActionBase* sub = node->vcallGetChild(i);
                botw::GuestLocal<ksys::act::ai::GhsPmf> pmf_copy(pmf);
                botw::abi::call<bool>(0x0284ab00u, sub, vec, key.ptr(), pmf_copy.ptr());
            }
            break;
        }
        botw::abi::call<bool>(0x0284a940u, &node->mParams, vec, key.ptr());
        if (node->mFlags.isOff(ksys::act::ai::ActionBase::Flag_DynamicParamChild))
            break;
        node = node->vcallGetCurrentChild();
        if (!node)
            break;
    }
}

} // namespace

bool RailMoveRemains::reenter_(ksys::act::ai::ActionBase* other) {
    if (botw::abi::call<u32>(0x030ea334u, this, other, 1) == 0u)
        return false;
    if (auto* prev =
            reinterpret_cast<RailMoveRemains*>(dynamicCast<RailMoveRemainsTypeNode>(other, 0xcu))) {
        void* rail = vcallSelf<void*, 0x16cu>(this);
        mRail34 = rail;
        botw::abi::call<void>(0x033a6300u, rail, rawPtr(prev->mRail34));
        mField38 = prev->mField38;
        mField3c = prev->mField3c;
        mField40 = prev->mField40;
        mField44 = -1.0f;
        mField48 = -1.0f;
        mField4c = -1.0f;
        return true;
    }
    return false;
}

void RailMoveRemains::loadParams_() {
    getStaticParam(&mReactivateTime_s, "ReactivateTime");
    getStaticParam(&mFrontCheckMinDist_s, "FrontCheckMinDist");
    getStaticParam(&mFrontDirUpdateInterval_s, "FrontDirUpdateInterval");
    getStaticParam(&mSpeedScale_s, "SpeedScale");
    getStaticParam(&mInitPosByRailRatio_s, "InitPosByRailRatio");
}

bool RailMoveRemains::init_(sead::Heap* heap) { return true; }

void RailMoveRemains::calc_() {
    void* rail = rawPtr(mRail34);
    if (fieldAt<be<u32>>(rail, 0x1cu) == 0u)
        return;
    if (callVirtual<u32>(0x2cu) != 0u || callVirtual<u32>(0x24u) != 0u)
        return;

    ksys::act::ai::ActionBase* child = vcallGetCurrentChild();
    if (isCurrentChildNamed(this, 0x10144884u)) {
        vcallSelf<void, 0x164u>(this);
        botw::GuestLocal<sead::Vector3f> pos_buf;
        vcallSelf<void, 0x17cu>(this, pos_buf.ptr());
        setDynamicParamVec3(child, pos_buf.ptr(), 0x10144894u);
        setDynamicParamVec3(child, &mField38, 0x101448acu);
    }

    if (isCurrentChildNamed(this, 0x10144884u) && vcallSelf<u32, 0x13cu>(this) != 0u) {
        vcallSelf<void, 0x11cu>(this);
        return;
    }

    if (child->callVirtual<u32>(0x2cu) != 0u || child->callVirtual<u32>(0x24u) != 0u) {
        if (isCurrentChildNamed(this, 0x10144884u)) {
            void* cur_rail = rawPtr(mRail34);
            const s32 idx_cur = toS32(static_cast<f32>(fieldAt<be<f32>>(cur_rail, 0x38u)));
            const s32 idx_prev = toS32(static_cast<f32>(fieldAt<be<f32>>(cur_rail, 0x18u)));
            if (idx_cur != idx_prev) {
                const f32 dist = botw::abi::call<f32>(
                    0x033aa804u, rawPtr(fieldAt<gptr<void>>(cur_rail, 0x1cu)), idx_cur);
                const f32 thresh = static_cast<f32>(botw::global_at<be<f32>, 0x10144858u>());
                if (dist > thresh) {
                    vcallSelf<void, 0x124u>(this);
                    return;
                }
            }
            vcallSelf<void, 0x12cu>(this);
            return;
        }
        if (isCurrentChildNamed(this, 0x1014488cu) || isCurrentChildNamed(this, 0x101448a0u))
            vcallSelf<void, 0x12cu>(this);
        return;
    }

    if (child->callVirtual<u32>(0x34u) != 0u) {
        if (isCurrentChildNamed(this, 0x1014488cu)) {
            vcallSelf<void, 0x12cu>(this);
            return;
        }
        if (isCurrentChildNamed(this, 0x101448bcu) && vcallSelf<u32, 0x144u>(this) != 0u)
            vcallSelf<void, 0x134u>(this);
    }
}

bool RailMoveRemains::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a240u, 0x1048b98cu, 0x10144848u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10144838u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10144828u>>(type);
}

void RailMoveRemains::leave_() {}

BOTW_EXPORT(0x02849d20, &RailMoveRemains::loadParams_);

BOTW_EXPORT(0x02848cb0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02848d04, &RailMoveRemains::init_);
BOTW_EXPORT(0x028496cc, &RailMoveRemains::reenter_);
BOTW_EXPORT(0x028497d4, &RailMoveRemains::calc_);
BOTW_EXPORT(0x0284ac4c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0284ac94, &RailMoveRemains::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0284ad50, &RailMoveRemains::leave_);

} // namespace uking::ai
