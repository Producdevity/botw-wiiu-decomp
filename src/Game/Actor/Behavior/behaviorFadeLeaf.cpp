// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorFadeLeaf.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct ModelListView {
    BOTW_PAD(0x00, 0x1c);
    be<s32> mCount;
    BOTW_PAD(0x20, 0x04);
    gptr<gptr<const be<u32>>> mItems;
};
BOTW_CHECK_OFFSET(ModelListView, mCount, 0x1c);
BOTW_CHECK_OFFSET(ModelListView, mItems, 0x24);

struct ActorModelView {
    BOTW_PAD(0x00, 0x330);
    gptr<ModelListView> mModel;
};
BOTW_CHECK_OFFSET(ActorModelView, mModel, 0x330);

struct FixedString16Local {
    gptr<char> mStringTop;
    gptr<const void> mVtable;
    be<s32> mBufferSize;
    char mBuffer[16];

    void init() {
        mStringTop = gptr<char>::from_raw(botw::host_to_guest(mBuffer));
        mVtable = gptr<const void>::from_raw(0x10263950u);
        mBufferSize = 16;
        botw::abi::call<void>(0x030b0fbcu, this);
        *mStringTop = '\0';
        mVtable = gptr<const void>::from_raw(0x1017be2cu);
    }
};
BOTW_CHECK_SIZE(FixedString16Local, 0x1c);
#endif
} // namespace

bool FadeLeaf::init_(sead::Heap*) {
    for (s32 i = 0; i < 6; ++i)
        mLeafIndices[i] = -1;
    return true;
}

void FadeLeaf::enter() {
#if BOTW_GUEST_LAYOUT
    auto* actor = reinterpret_cast<ActorModelView*>(static_cast<void*>(mActor));
    auto* model = static_cast<ModelListView*>(actor->mModel);
    const u32 tag = botw::abi::call<u32>(0x033a4354u);
    botw::abi::call<void>(0x0339d5e4u, actor, tag);
    if (!model)
        return;

    const be<u32>* first = static_cast<s32>(model->mCount) != 0
                               ? static_cast<const be<u32>*>(model->mItems[0])
                               : nullptr;
    if (static_cast<u32>(*first) == 0u)
        return;

    botw::GuestLocal<FixedString16Local> name;
    name->init();
    for (s32 i = 0; i < 6; ++i) {
        botw::abi::call<void>(0x030b0e10u, name.ptr(),
                              botw::guest_to_host<const char>(0x1017be70u));
        botw::abi::call<void>(0x030b0f34u, name.ptr(), botw::guest_to_host<const char>(0x1017be68u),
                              i);
        const s32 res = botw::abi::call<s32>(0x039860ecu, model, name.ptr());
        if ((res >> 16) != -1 && static_cast<s16>(res) != -1)
            mLeafIndices[i] = static_cast<s32>(static_cast<s16>(res));
    }
#endif
}

BOTW_EXPORT(0x029bac40, &FadeLeaf::init_);
BOTW_EXPORT(0x029bac60, &FadeLeaf::enter);

FadeLeaf* FadeLeaf::construct(FadeLeaf* self, const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        self = botw::abi::call<FadeLeaf*>(kOperatorNew, static_cast<u32>(sizeof(FadeLeaf)));
    if (self) {
        botw::abi::call<void>(kBehaviorCtor, self, arg);
        self->mVtable = gptr<const void>::from_raw(0x1017bea8u);
        self->mParam0 = gptr<void>::from_raw(0u);
        self->mParam1 = gptr<void>::from_raw(0u);
        self->mRate = 1.0f;
    }
    return self;
#else
    (void)arg;
    return self;
#endif
}

BOTW_EXPORT(0x029babb0, &FadeLeaf::construct);

} // namespace uking::behavior
