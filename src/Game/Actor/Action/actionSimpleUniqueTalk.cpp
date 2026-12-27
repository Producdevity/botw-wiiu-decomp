// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSimpleUniqueTalk.h"

#include <cstring>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionUiEventHelpers.h"

namespace uking::action {

void SimpleUniqueTalk::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02dc8934u, detail::readGlobalPtr(0x1046407cu), detail::ptrOf(mActor));
    if (void* ui = detail::readGlobalPtr(0x1047b054u); ui != nullptr) {
        if (botw::abi::call<u32>(0x035fd7c8u, ui) != 0)
            botw::abi::call<void>(0x035fede0u, ui, 0u);
    }
}

void SimpleUniqueTalk::calc_() {
    const f32 rate = detail::readGlobal<f32>(0x1009ff34u);
    botw::GuestLocal<sead::Vector3f> neg_ey{};
    neg_ey->x = -detail::readGlobal<f32>(0x10549de8u);
    neg_ey->y = -detail::readGlobal<f32>(0x10549decu);
    neg_ey->z = -detail::readGlobal<f32>(0x10549df0u);
    void* actor = detail::ptrOf(mActor);
    botw::abi::call<void>(0x02b74230u, actor, neg_ey.ptr(), rate);
    botw::abi::call<void>(0x02b746c0u, actor, rate);

    void* ui = detail::readGlobalPtr(ui_detail::kUiManagerPtrAddr);
    if (ui == nullptr) {
        setFailed();
        return;
    }

    if (detail::vcallAt<u32>(this, 0x0c, 0x24) != 0u ||
        detail::vcallAt<u32>(this, 0x0c, 0x2c) != 0u) {
        return;
    }

    if (botw::abi::call<u32>(0x035fd78cu, ui) != 0u) {
        if (botw::abi::call<u32>(0x035fdcacu, ui) != 0u) {
            setFinished();
            mFlags.set(Flag_Changeable);
        }
        return;
    }

    botw::GuestLocal<sead::FixedSafeString<256>> file_name;
    ui_detail::initFixedSafeString(file_name, 0x1009fca8u, true);
    botw::GuestLocal<sead::FixedSafeString<256>> label_name;
    ui_detail::initFixedSafeString(label_name, 0x1009fca8u, true);

    botw::GuestLocal<sead::SafeString> prefix(botw::global_ptr_at<const char, 0x1009ff3cu>());
    file_name->assignCopy(*prefix);

    file_name->callAssureTermination();
    const s32 cur_len_raw = ui_detail::calcSafeStringLength(file_name->cstr());
    const s32 cur_len = cur_len_raw < 0 ? 0 : cur_len_raw;

    mMstxtName_d.callAssureTermination();
    s32 append_len = ui_detail::calcSafeStringLength(mMstxtName_d.cstr());
    const s32 avail = static_cast<s32>(file_name->mBufferSize) - cur_len;
    if (append_len >= avail) {
        append_len = avail - 1;
    }
    if (append_len > 0) {
        mMstxtName_d.callAssureTermination();
        char* dst_ptr = const_cast<char*>(file_name->cstr()) + cur_len;
#if BOTW_GUEST_LAYOUT
        botw::abi::call<void>(0x04004fd0u, dst_ptr, mMstxtName_d.cstr(),
                              static_cast<u32>(append_len), 0u);
#else
        std::memmove(dst_ptr, mMstxtName_d.cstr(), static_cast<size_t>(append_len));
#endif
        if (cur_len + append_len > cur_len_raw) {
            const_cast<char*>(file_name->cstr())[cur_len + append_len] = ui_detail::nullChar();
        }
    }

    void* entry = botw::abi::call<void*>(0x0379a190u, actor);
    if (entry == nullptr) {
        botw::GuestLocal<sead::FixedSafeString<64>> err_a;
        ui_detail::initFixedSafeString(err_a, 0x1009fc40u, true);
        botw::GuestLocal<sead::FixedSafeString<64>> err_b;
        ui_detail::initFixedSafeString(err_b, 0x1009fc40u, true);
        botw::abi::call<void>(0x033a0184u, actor, err_a.ptr(), err_b.ptr());
        setFailed();
        return;
    }

    if (void* event_mgr = detail::readGlobalPtr(ui_detail::kEventManagerPtrAddr);
        event_mgr != nullptr) {
        botw::GuestLocal<sead::FixedSafeString<128>> event_name;
        ui_detail::initFixedSafeString(event_name, 0x1009fd10u, true);
        if (botw::abi::call<u32>(0x031cb4fcu, event_mgr, event_name.ptr()) != 0u) {
            label_name->assignCopy(*event_name);
            botw::abi::call<void>(0x030b0f34u, label_name.ptr(),
                                  botw::global_ptr_at<const char, 0x1009ff38u>(), entry);
        }
    }

    botw::abi::call<void>(0x035fdeacu, ui, file_name.ptr(), label_name.ptr(), actor, 0u, 0u, 0u,
                          rate);
    if (botw::abi::call<u32>(0x035fd78cu, ui) == 0u) {
        setFailed();
        return;
    }
    if (void* mgr2 = detail::readGlobalPtr(0x1047c390u); mgr2 != nullptr) {
        if (void* sub = detail::readPtr(mgr2, 0x48); sub != nullptr) {
            botw::abi::call<void>(0x0358765cu, sub);
        }
    }
}

void SimpleUniqueTalk::loadParams_() { getDynamicParam(&mMstxtName_d, "MstxtName"); }

bool SimpleUniqueTalk::init_(sead::Heap* heap) { return true; }

void SimpleUniqueTalk::leave_() {}

bool SimpleUniqueTalk::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a6a4u, 0x1048a6a8u, 0x1009fc00u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1009fbf0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1009fbe0u>>(type);
}

BOTW_EXPORT(0x023bb15c, &SimpleUniqueTalk::loadParams_);

BOTW_EXPORT(0x023bab18, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023bab6c, &SimpleUniqueTalk::init_);
BOTW_EXPORT(0x023bab74, &SimpleUniqueTalk::enter_);
BOTW_EXPORT(0x023babd4, &SimpleUniqueTalk::calc_);
BOTW_EXPORT(0x023bb158, &SimpleUniqueTalk::leave_);
BOTW_EXPORT(0x023bc1d8, &SimpleUniqueTalk::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
