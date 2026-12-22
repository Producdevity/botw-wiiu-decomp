// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkEmitExpandFieldWithCreate.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

namespace {

struct ForkProcLink {
    be<u8> flag0{};
    u8 pad0[3]{};
    be<u32> actor{};
    be<u8> flag8{};
    u8 pad8[3]{};
};
BOTW_CHECK_SIZE(ForkProcLink, 0x0c);

} // namespace

void ForkEmitExpandFieldWithCreate::destroy(ForkEmitExpandFieldWithCreate* self, u32 flags) {
    if (!self)
        return;

    detail::setVtable(self, 0x0c, 0x10051958u);
    void* actor = detail::ptrOf(self->mActor);
    void* sub_obj = detail::vcallAt<void*>(actor, 0xe8, 0x32c);
    void* handle_ptr = detail::fieldPtr(self, 0x54);

    if (detail::readBool(*detail::ptrOf(self->mIsSetPartsLink_s)) && sub_obj != nullptr) {
        botw::abi::call<void>(0x03126cb0u, sub_obj, detail::fieldPtr(self, 0x30));
    } else if (botw::abi::call<u32>(0x0378da88u, handle_ptr) != 0u) {
        botw::GuestLocal<ForkProcLink> link{};
        link->flag0 = 0u;
        link->actor = 0u;
        link->flag8 = 0u;
        const s32 proc_id = detail::readField<s32>(self, 0x58);
        if (proc_id == -1) {
            botw::abi::call<void>(0x031f9dc0u, link.ptr(), nullptr);
        } else {
            void* mgr = detail::readPtr(self, 0x54);
            void* lock = botw::abi::call<void*>(0x0378d87cu, mgr);
            void* proc = botw::abi::call<void*>(
                0x0378d8dcu, mgr, proc_id, static_cast<u32>(detail::readField<u8>(self, 0x5c)));
            if (proc != nullptr) {
                if (detail::readGlobal<u32>(0x10485cd8u) == 0u) {
                    detail::writeGlobal<u32>(0x10485cd8u, 1u);
                    detail::writeGlobal<u32>(0x10485cdcu, 0x100518a4u);
                }
                if (detail::vcallAt<u32>(proc, 0xe8, 0x0c,
                                         botw::global_ptr_at<u8, 0x10485cdcu>()) == 0u) {
                    proc = nullptr;
                }
                botw::abi::call<void>(0x031f9dc0u, link.ptr(), proc);
            }
            if (lock != nullptr)
                botw::abi::call<void>(0x030bb69cu, lock);
        }
        if (botw::abi::call<u32>(0x030e0f04u, link.ptr()) != 0u)
            botw::abi::call<void>(0x030e0984u, link.ptr(), 0u);
        botw::abi::call<void>(0x031f9d70u, link.ptr(), 2u);
    }

    botw::abi::call<void>(0x0378da14u, handle_ptr);
    botw::abi::call<void>(0x021fffd0u, self, 0u);
    if ((flags & 1u) != 0u)
        detail::freeObject(self);
}

void ForkEmitExpandFieldWithCreate::loadParams_() {
    botw::abi::call<void>(0x02200044u, this); // uking::action::ForkEmitExpandField::loadParams_
    getStaticParam(&mScaleTime_s, "ScaleTime");
    getStaticParam(&mIsReuseActor_s, "IsReuseActor");
    getStaticParam(&mIsSetPartsLink_s, "IsSetPartsLink");
}

bool ForkEmitExpandFieldWithCreate::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488a7cu, 0x10488a80u, 0x100518c4u>,
        sead::RuntimeTypeInfo::TypeNode<0x104888ccu, 0x104888d0u, 0x100518b4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10051894u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10051884u>>(type);
}

void ForkEmitExpandFieldWithCreate::calc_() { botw::abi::tail_call<void>(0x0220003cu, this); }
void ForkEmitExpandFieldWithCreate::leave_() { botw::abi::tail_call<void>(0x02200040u, this); }

void ForkEmitExpandFieldWithCreate::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x0220002cu, this);
    botw::abi::call<void>(0x022002a4u, this, detail::fieldPtr(detail::ptrOf(mActor), 0x1f8));
}

BOTW_EXPORT(0x02200994, &ForkEmitExpandFieldWithCreate::destroy);
BOTW_EXPORT(0x02200e40, &ForkEmitExpandFieldWithCreate::enter_);
BOTW_EXPORT(0x02200e7c, &ForkEmitExpandFieldWithCreate::calc_);
BOTW_EXPORT(0x02200e80, &ForkEmitExpandFieldWithCreate::leave_);
BOTW_EXPORT(0x02200e84, &ForkEmitExpandFieldWithCreate::loadParams_);

BOTW_EXPORT(0x02201088, &ForkEmitExpandFieldWithCreate::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
