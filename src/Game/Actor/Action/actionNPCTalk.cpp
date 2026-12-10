// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCTalk.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void NPCTalk::loadParams_() {
    getStaticParam(&mIsRemainOpeningDialog_s, "IsRemainOpeningDialog");
    getStaticParam(&mMinTalkTime_s, "MinTalkTime");
    getDynamicParam(&mIsCloseMessageDialog_d, "IsCloseMessageDialog");
    getDynamicParam(&mIsBecomingSpeaker_d, "IsBecomingSpeaker");
    getDynamicParam(&mIsOverWriteLabelActorName_d, "IsOverWriteLabelActorName");
    getDynamicParam(&mMessageId_d, "MessageId");
    getDynamicParam(&mASName_d, "ASName");
}

bool NPCTalk::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489e28u, 0x10489e2cu, 0x10086748u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10086658u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10086648u>>(type);
}

bool NPCTalk::init_(sead::Heap* heap) {
    (void)heap;
    auto* gval_1 = detail::readGlobalPtr(0x104868f4u);
    if (gval_1 != nullptr) {
        if (detail::ptrOf(mActor) == nullptr) {
            detail::writeField<u32>(this, 0x88, static_cast<u32>(0u));
            return true;
        } else {
            u32 res_2 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc,
                                             detail::globalPtr(0x104868f8u));
            if (res_2 != 0) {
                detail::writePtr(this, 0x88, detail::ptrOf(mActor));
                return true;
            }
            detail::writeField<u32>(this, 0x88, static_cast<u32>(0u));
            return true;
        }
    } else {
        detail::writeGlobal<u32>(0x104868f4u, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x104868f8u, static_cast<u32>(0x10086768u));
        if (detail::ptrOf(mActor) == nullptr) {
            detail::writeField<u32>(this, 0x88, static_cast<u32>(0u));
            return true;
        } else {
            u32 res_3 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc,
                                             detail::globalPtr(0x104868f8u));
            if (res_3 != 0) {
                detail::writePtr(this, 0x88, detail::ptrOf(mActor));
                return true;
            }
            detail::writeField<u32>(this, 0x88, static_cast<u32>(0u));
            return true;
        }
    }
}

void NPCTalk::leave_() {
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0x394);
    botw::abi::call<void>(0x03713120u, val_1, 0x42u, 14u);
    u32 val_2 = detail::readField<u32>(this, 0x88);
    if (val_2 == 0) {
        return;
    }
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_2), 0xb34);
    detail::writeField<u32>(detail::globalPtr(val_2), 0xb34,
                            static_cast<u32>((val_3 & 0xffff7fffu)));
    void* ptr_4 = detail::readPtr(this, 0x88);
    u32 val_5 = detail::readField<u32>(ptr_4, 0xb34);
    detail::writeField<u32>(ptr_4, 0xb34, static_cast<u32>((val_5 & 0xbfffffffu)));
}

BOTW_EXPORT(0x02328184, &NPCTalk::init_);
BOTW_EXPORT(0x0232af80, &NPCTalk::leave_);
BOTW_EXPORT(0x0232afec, &NPCTalk::loadParams_);

BOTW_EXPORT(0x02328130, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0232beec, &NPCTalk::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
