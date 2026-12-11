// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDelete.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

namespace {

struct DeleteSubView {
    BOTW_PAD(0x00, 0x04);
    be<u32> mFlag4{};
};
BOTW_CHECK_OFFSET(DeleteSubView, mFlag4, 0x04);

} // namespace

void Delete::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    const u32 type = static_cast<u32>(*detail::ptrOf(mDeleteType_s));
    void* actor = detail::ptrOf(mActor);
    switch (type) {
    case 0:
        if (detail::vcallAt<void*>(actor, 0xe8, 0x43c)) {
            detail::vcallAt<DeleteSubView*>(actor, 0xe8, 0x43c)->mFlag4 = 1;
        }
        botw::abi::call<void>(0x0294ba9cu, actor, 0u);
        break;
    case 1:
        botw::abi::call<void>(0x0378a374u, actor, 0u);
        break;
    case 2:
    case 3:
        botw::abi::call<void>(0x037970d4u, actor, type == 3u ? 1u : 0u);
        break;
    case 4:
        botw::abi::call<void>(0x03797a04u, actor, 1u, 0u, 0u);
        break;
    case 5:
        botw::abi::call<void>(0x0294ba9cu, actor, 1u);
        break;
    default:
        break;
    }
}

void Delete::loadParams_() { getStaticParam(&mDeleteType_s, "DeleteType"); }

bool Delete::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487dc8u, 0x10487dccu, 0x1002f084u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1002f074u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1002f064u>>(type);
}

BOTW_EXPORT(0x02151810, &constructAction<Delete, 0x1002f0a8u>);
BOTW_EXPORT(0x0215187c, &Delete::enter_);
BOTW_EXPORT(0x021519bc, &Delete::loadParams_);
BOTW_EXPORT(0x02151af8, &Delete::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02151bbc, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
