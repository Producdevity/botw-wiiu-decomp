// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/Effect/Actor/Action/actionEmitEffectLoopAction.h"

#include <cstring>

namespace ksys::eft {

namespace {

template <u32 GuestAddr> inline const char* rodataStr(const char* literal) {
#if BOTW_GUEST_LAYOUT
    (void)literal;
    return botw::guest_to_host<const char>(GuestAddr);
#else
    return literal;
#endif
}

template <typename T> inline T readAt(const void* base, u32 offset) {
#if BOTW_GUEST_LAYOUT
    be<T> val{};
    const u32 ea = botw::host_to_guest(base) + offset;
    std::memcpy(&val, botw::guest_to_host<const void>(ea), sizeof(val));
    return static_cast<T>(val);
#else
    (void)base;
    (void)offset;
    return T{};
#endif
}

inline void* readPtrAt(const void* base, u32 offset) {
#if BOTW_GUEST_LAYOUT
    const u32 raw = readAt<u32>(base, offset);
    return raw ? botw::guest_to_host<void>(raw) : nullptr;
#else
    (void)base;
    (void)offset;
    return nullptr;
#endif
}

inline u32 readCutChangeState() {
#if BOTW_GUEST_LAYOUT
    be<u32> raw_mgr{};
    std::memcpy(&raw_mgr, botw::guest_to_host<const void>(0x1047c210u), sizeof(raw_mgr));
    const u32 mgr = static_cast<u32>(raw_mgr);
    be<u32> state{};
    std::memcpy(&state, botw::guest_to_host<const void>(mgr + 0x13600u), sizeof(state));
    return static_cast<u32>(state);
#else
    return 0u;
#endif
}

inline void* rawPtr(const gptr<void>& p) {
#if BOTW_GUEST_LAYOUT
    return p.get();
#else
    return p;
#endif
}

inline bool readBoolFlag(const gptr<const be<bool>>& flag) {
#if BOTW_GUEST_LAYOUT
    return flag.get()->raw_be() != 0;
#else
    return flag != nullptr && static_cast<bool>(*flag);
#endif
}

} // namespace

void EmitEffectLoopAction::calc_() {
    if (!readBoolFlag(mCutChangeReset_d))
        return;
    if (readCutChangeState() != 2u)
        return;

    mKillHandle = mHandle;
    botw::abi::call<void>(0x031ac3e4u, this);

    if (readCutChangeState() != 2u)
        return;

    void* node = rawPtr(mKillHandle.node);
    if (node != nullptr && readAt<u32>(node, 0x0cu) == static_cast<u32>(mKillHandle.id)) {
        void* elink_mgr = readPtrAt(node, 0x10u);
        const u32 name_addr = readAt<u32>(readPtrAt(node, 0x14u), 0x0u);
        const char* fmt = rodataStr<0x1028de3cu>("HandleELink::kill(%s)");
        botw::abi::call<void>(0x03b9f470u, elink_mgr, fmt, name_addr);
        node = rawPtr(mKillHandle.node);
        const u32 name_addr2 = readAt<u32>(readPtrAt(node, 0x14u), 0x0u);
        botw::abi::call<void>(0x03ba12a8u, elink_mgr, node, fmt, name_addr2);
        botw::abi::call<void>(0x03b95524u, rawPtr(mKillHandle.node));
    }
    mKillHandle.node = nullptr;
    mKillHandle.id = 0u;
}

void EmitEffectLoopAction::leave_() {
    if (readBoolFlag(mNoFade_d))
        return;

    void* node = rawPtr(mHandle.node);
    if (node != nullptr && readAt<u32>(node, 0x0cu) == static_cast<u32>(mHandle.id)) {
        void* elink_mgr = readPtrAt(node, 0x10u);
        const u32 name_addr = readAt<u32>(readPtrAt(node, 0x14u), 0x0u);
        const char* fmt = rodataStr<0x1028de54u>("HandleELink::fade(%s)");
        botw::abi::call<void>(0x03b9f470u, elink_mgr, fmt, name_addr);
        node = rawPtr(mHandle.node);
        const u32 name_addr2 = readAt<u32>(readPtrAt(node, 0x14u), 0x0u);
        botw::abi::call<void>(0x03ba12a8u, elink_mgr, node, fmt, name_addr2);
        botw::abi::call<void>(0x03b95ad8u, rawPtr(mHandle.node), -1);
    }
}

void EmitEffectLoopAction::loadParams_() {
#if BOTW_GUEST_LAYOUT
    auto load_f32 = [this](gptr<const be<f32>>* out, const char* name) {
        botw::GuestLocal<sead::SafeString> key(botw::guest_rodata_cstr(name));
        botw::GuestLocal<gptr<const be<f32>>> def(
            botw::abi::call<const be<f32>*>(kGetDefaultFloat));
        botw::GuestLocal<act::ai::GhsPmf> pmf;
        pmf->delta = 0;
        pmf->index = -1;
        pmf->fn_or_vptr_off = 0x031ae6e0u;
        getDynamicParamImpl<0x031ae9b0u, false>(out, key.ptr(), pmf.ptr(), def.ptr());
    };
    auto load_bool = [this](gptr<const be<bool>>* out, const char* name) {
        botw::GuestLocal<sead::SafeString> key(botw::guest_rodata_cstr(name));
        botw::GuestLocal<gptr<const be<bool>>> def(
            botw::abi::call<const be<bool>*>(kGetDefaultBool));
        botw::GuestLocal<act::ai::GhsPmf> pmf;
        pmf->delta = 0;
        pmf->index = -1;
        pmf->fn_or_vptr_off = 0x031ae724u;
        getDynamicParamImpl<0x031aeb40u, false>(out, key.ptr(), pmf.ptr(), def.ptr());
    };
    auto load_str = [this](sead::SafeString* out, const char* name) {
        botw::GuestLocal<sead::SafeString> key(botw::guest_rodata_cstr(name));
        const auto* def = botw::abi::call<const sead::SafeString*>(kGetDefaultString);
        botw::GuestLocal<act::ai::GhsPmf> pmf;
        pmf->delta = 0;
        pmf->index = -1;
        pmf->fn_or_vptr_off = act::ai::ParamPack::kGetString;
        getDynamicParamImpl<0x031ae800u, true>(out, key.ptr(), pmf.ptr(), def);
    };

    load_f32(&mScale_d, "Scale");
    load_f32(&mX_d, "X");
    load_f32(&mY_d, "Y");
    load_f32(&mZ_d, "Z");
    load_f32(&mRX_d, "RX");
    load_f32(&mRY_d, "RY");
    load_f32(&mRZ_d, "RZ");
    load_f32(&mR_d, "R");
    load_f32(&mG_d, "G");
    load_f32(&mB_d, "B");
    load_f32(&mA_d, "A");
    load_bool(&mOverWrite_d, "OverWrite");
    load_bool(&mNoFade_d, "NoFade");
    load_str(&mActor_d, "Actor");
    load_str(&mInstanceName_d, "InstanceName");
    load_str(&mELinkKey_d, "ELinkKey");
    load_str(&mOption_d, "Option");
    load_bool(&mCutChangeReset_d, "CutChangeReset");
#endif
}

BOTW_EXPORT(0x031ac854, &EmitEffectLoopAction::calc_);
BOTW_EXPORT(0x031ac94c, &EmitEffectLoopAction::leave_);
BOTW_EXPORT(0x031ac9f8, &EmitEffectLoopAction::loadParams_);

} // namespace ksys::eft
