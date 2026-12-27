// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiEnemyRoamSelect.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

struct InlineParamPackStorage {
    u8 raw[0x684];
};

class ScopedInlineParamPack {
  public:
    ScopedInlineParamPack() {
        botw::abi::call<void>(0x0420cbd8u, mPack.ptr(), 32u, 52u, 0x025e59ecu);
        fieldAt<be<s32>>(mPack.ptr(), 0x680) = 0;
    }

    ~ScopedInlineParamPack() {
        botw::abi::call<void>(0x0420cd64u, mPack.ptr(), 32u, 52u, 0x025e5a88u, 0u, 0u);
    }

    ksys::act::ai::InlineParamPack* ptr() {
        return reinterpret_cast<ksys::act::ai::InlineParamPack*>(mPack.ptr());
    }

    void addVec3(const void* vec, const char* name) {
        botw::GuestCString cs(name);
        botw::GuestLocal<sead::SafeString> key(cs.cstr());
        botw::abi::call<void>(0x030ec7dcu, mPack.ptr(), vec, key.ptr(), -1);
    }

    void addBaseProcLink(const void* link, const char* name) {
        botw::GuestCString cs(name);
        botw::GuestLocal<sead::SafeString> key(cs.cstr());
        botw::abi::call<void>(0x030ec8d0u, mPack.ptr(), link, key.ptr(), -1);
    }

    void addBool(u32 val, const char* name) {
        botw::GuestCString cs(name);
        botw::GuestLocal<sead::SafeString> key(cs.cstr());
        botw::abi::call<void>(0x030ec860u, mPack.ptr(), val, key.ptr(), -1);
    }

  private:
    botw::GuestLocal<InlineParamPackStorage> mPack;
};

void changeToSimpleRoam(EnemyRoamSelect* self, const sead::Vector3f* central_pos,
                        const char* child_name) {
    ScopedInlineParamPack pack;
    pack.addVec3(central_pos, "CentralPos");
    pack.addVec3(central_pos, "TargetPos");
    aiChangeChildRaw(self, child_name, pack.ptr());
}

template <typename IsChangedFn>
void changeToSmallGroup(EnemyRoamSelect* self, const char* child_name, IsChangedFn&& is_changed_fn,
                        bool copy_prev_link) {
    ScopedInlineParamPack pack;
    auto* link = &fieldAt<u8>(self, 0x2C);
    pack.addBaseProcLink(link, "TargetActor");
    botw::GuestLocal<sead::Vector3f> target_pos;
    botw::abi::call<void>(0x0339f404u, target_pos.ptr(), link);
    pack.addVec3(target_pos.ptr(), "TargetPos");
    pack.addBool(is_changed_fn(), "IsChanged");
    aiChangeChildRaw(self, child_name, pack.ptr());
    if (copy_prev_link)
        botw::abi::call<void>(0x0378dc60u, &fieldAt<u8>(self, 0x38), link);
}

} // namespace

bool EnemyRoamSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048be14u, 0x1048be18u, 0x100f0f50u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f0f40u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f0f30u>>(type);
}

bool EnemyRoamSelect::init_(sead::Heap* heap) { return true; }

void EnemyRoamSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x0378da14u, &fieldAt<u8>(this, 0x2C));
    fieldAt<be<bool>>(this, 0x4C) = false;
    fieldAt<be<s32>>(this, 0x48) = -1;
    auto& actor_flags = fieldAt<be<u32>>(static_cast<void*>(mActor), 0x364);
    actor_flags = static_cast<u32>(actor_flags) & ~0x03000000u;
    fieldAt<be<f32>>(this, 0x44) = 0.0f;

    if (fieldAt<gptr<void>>(static_cast<void*>(mActor), 0x4FC) != nullptr) {
        if (botw::abi::call<bool>(0x025e4700u, this)) {
            changeToSimpleRoam(this, static_cast<sead::Vector3f*>(mCentralPos_d),
                               rodataStr<0x100f0fd0u>("Unexplored"));
            return;
        }
        if (botw::abi::call<bool>(0x0294f4f4u, static_cast<void*>(mActor))) {
            aiChangeChildRaw(this, rodataStr<0x100f0fa8u>("Rail"));
            return;
        }
        if (botw::abi::call<bool>(0x025e4850u, this)) {
            changeToSmallGroup(this, rodataStr<0x100f0ff4u>("Group"), []() { return 0u; }, false);
            return;
        }
    }

    botw::GuestLocal<be<f32>> grass_height(0.0f);
    botw::GuestLocal<sead::Vector3f> pos;
    const void* actor = mActor;
    pos->x = fieldAt<be<f32>>(actor, 0x204);
    pos->y = fieldAt<be<f32>>(actor, 0x214);
    pos->z = fieldAt<be<f32>>(actor, 0x224);
    const s32 grass_ret = botw::abi::call<s32>(0x02b63720u, grass_height.ptr(), pos.ptr());
    const f32 hide_grass_height = *mHideGrassHeight_s;
    if (!(hide_grass_height < 0.0f) &&
        (grass_ret == 1 || static_cast<f32>(*grass_height) > hide_grass_height)) {
        aiChangeChildRaw(this, rodataStr<0x100f1004u>("Wait"));
        return;
    }
    changeToSimpleRoam(this, static_cast<sead::Vector3f*>(mCentralPos_d),
                       rodataStr<0x100f1014u>("Single"));
}

void EnemyRoamSelect::calc_() {
    if (botw::abi::call<u32>(0x0378da88u, &fieldAt<u8>(this, 0x2C)) == 0u)
        fieldAt<be<s32>>(this, 0x48) = -1;

    auto* child = vcallGetCurrentChild();
    if (!aiIsChildChangeable(child))
        return;

    if (botw::abi::call<u32>(0x0294f4f4u, static_cast<void*>(mActor)) != 0u) {
        if (aiIsCurrentChildRaw(this, rodataStr<0x100f104cu>("")) &&
            !botw::abi::call<bool>(0x025e4700u, this)) {
            aiChangeChildRaw(this, rodataStr<0x100f1030u>(""));
        }
        return;
    }

    const f32 c_fa0 = static_cast<f32>(botw::global_at<be<f32>, 0x100f0fa0u>());
    if (aiIsCurrentChildRaw(this, rodataStr<0x100f1070u>(""))) {
        botw::GuestLocal<be<f32>> grass_height(c_fa0);
        botw::GuestLocal<sead::Vector3f> pos;
        const void* actor = mActor;
        fieldAt<be<u32>>(pos.ptr(), 0x0u) = fieldAt<be<u32>>(actor, 0x204u);
        fieldAt<be<u32>>(pos.ptr(), 0x4u) = fieldAt<be<u32>>(actor, 0x214u);
        fieldAt<be<u32>>(pos.ptr(), 0x8u) = fieldAt<be<u32>>(actor, 0x224u);
        const s32 grass_ret = botw::abi::call<s32>(0x02b63720u, grass_height.ptr(), pos.ptr());
        if (grass_ret != 1 &&
            static_cast<f32>(*grass_height) < static_cast<f32>(*mHideGrassHeight_s)) {
            changeToSimpleRoam(this, static_cast<sead::Vector3f*>(mCentralPos_d),
                               rodataStr<0x100f108cu>("Single"));
        }
    } else if (fieldAt<be<bool>>(this, 0x4C)) {
        fieldAt<be<bool>>(this, 0x4C) = false;
        botw::abi::call<void>(0x025e4850u, this);
        if (botw::abi::call<u32>(0x0378db34u, &fieldAt<u8>(this, 0x2C)) == 0u) {
            changeToSimpleRoam(this, static_cast<sead::Vector3f*>(mCentralPos_d),
                               rodataStr<0x100f108cu>("Single"));
        } else {
            changeToSmallGroup(
                this, rodataStr<0x100f109cu>("Group"),
                [this]() {
                    botw::GuestLocal<sead::SafeString> group_key(rodataStr<0x100f109cu>("Group"));
                    return botw::abi::call<u32>(kAiIsCurrentChild, this, group_key.ptr());
                },
                false);
        }
    }

    if (!aiIsCurrentChildRaw(this, rodataStr<0x100f109cu>("Group"))) {
        bool skip = false;
        if (aiIsCurrentChildRaw(this, rodataStr<0x100f104cu>("")) &&
            botw::abi::call<bool>(0x025e4700u, this)) {
            skip = true;
        }
        if (!skip && botw::abi::call<u32>(0x025e4850u, this) != 0u) {
            changeToSmallGroup(this, rodataStr<0x100f109cu>("Group"), []() { return 0u; }, false);
        }
        return;
    }

    if (fieldAt<be<bool>>(this, 0x4C)) {
        if (static_cast<f32>(fieldAt<be<f32>>(this, 0x44)) > c_fa0) {
            botw::abi::call<void>(0x0379241cu, &fieldAt<be<f32>>(this, 0x44),
                                  static_cast<f32>(botw::global_at<be<f32>, 0x100f1024u>()));
            return;
        }
        fieldAt<be<bool>>(this, 0x4C) = false;
        botw::abi::call<void>(0x025e4850u, this);
        if (botw::abi::call<u32>(0x0378db34u, &fieldAt<u8>(this, 0x2C)) == 0u) {
            changeToSimpleRoam(this, static_cast<sead::Vector3f*>(mCentralPos_d),
                               rodataStr<0x100f108cu>("Single"));
            return;
        }
        changeToSmallGroup(
            this, rodataStr<0x100f109cu>("Group"),
            [this]() {
                const u32 same = botw::abi::call<u32>(0x0378daccu, &fieldAt<u8>(this, 0x38),
                                                      &fieldAt<u8>(this, 0x2C));
                return (same ^ 1u) & 0xffu;
            },
            true);
        return;
    }

    botw::abi::call<void>(0x0378dc60u, &fieldAt<u8>(this, 0x38), &fieldAt<u8>(this, 0x2C));
    bool flag = true;
    if (botw::abi::call<u32>(0x025e4850u, this) == 0u &&
        botw::abi::call<u32>(0x0378db34u, &fieldAt<u8>(this, 0x2C)) != 0u) {
        flag = false;
    }
    fieldAt<be<bool>>(this, 0x4C) = flag;
    if (flag) {
        const u32 r = globalRandom()->getU32();
        fieldAt<be<f32>>(this, 0x44) = static_cast<f32>(static_cast<s32>((r >> 29u) + 7u));
    }
}

void EnemyRoamSelect::leave_() { fieldAt<be<bool>>(this, 0x4C) = false; }

void EnemyRoamSelect::loadParams_() {
    getStaticParam(&mHideGrassHeight_s, "HideGrassHeight");
    getDynamicParam(&mCentralPos_d, "CentralPos");
    getStaticParam(&mNotReturnDist_s, "NotReturnDist");
}

bool EnemyRoamSelect::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool EnemyRoamSelect::isFailed() const { return forwardChildBool<0x24u>(this); }

bool EnemyRoamSelect::isChangeable() const { return forwardChildBool<0x34u>(this); }

BOTW_EXPORT(0x025e5d04, &EnemyRoamSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x025e46f8, &EnemyRoamSelect::init_);
BOTW_EXPORT(0x025e4ab4, &EnemyRoamSelect::enter_);
BOTW_EXPORT(0x025e4e64, &EnemyRoamSelect::calc_);
BOTW_EXPORT(0x025e55e8, &EnemyRoamSelect::leave_);
BOTW_EXPORT(0x025e55f4, &EnemyRoamSelect::loadParams_);
BOTW_EXPORT(0x025e5dc0, &EnemyRoamSelect::isFinished);
BOTW_EXPORT(0x025e5dfc, &EnemyRoamSelect::isFailed);
BOTW_EXPORT(0x025e5e38, &EnemyRoamSelect::isChangeable);

} // namespace uking::ai
