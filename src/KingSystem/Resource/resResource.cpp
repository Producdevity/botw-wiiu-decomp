#include "botw/abi.h"
#include "botw/globals.h"

namespace sead {
class Heap;
}

namespace ksys::res {
namespace {

struct ResourceView {
    static void setCurrentHeap(sead::Heap* heap);
    static void clearCurrentHeap();
    u32 parse(sead::Heap*, void* context);
    bool prepare();
    u32 finishParsing(sead::Heap* heap);

    gptr<be<u32>> mVtable;
    gptr<u8> mRawData;
    be<u32> mRawSize;
    BOTW_PAD(0x0c, 0x10);
    gptr<sead::Heap> mHeap;
};
BOTW_CHECK_SIZE(ResourceView, 0x20);
BOTW_CHECK_OFFSET(ResourceView, mRawData, 0x04);
BOTW_CHECK_OFFSET(ResourceView, mRawSize, 0x08);
BOTW_CHECK_OFFSET(ResourceView, mHeap, 0x1c);

u32 ResourceView::parse(sead::Heap*, void* context) {
    const u32 target = mVtable[0x4c / sizeof(u32)];
    return botw::abi::tail_call<u32>(target, this, static_cast<u8*>(mRawData),
                                     static_cast<u32>(mRawSize), context);
}

bool ResourceView::prepare() {
    botw::abi::call<void>(mVtable[0x54 / sizeof(u32)], this);
    return true;
}

u32 ResourceView::finishParsing(sead::Heap* heap) {
    const u32 result = botw::abi::call<u32>(mVtable[0x5c / sizeof(u32)], this, heap);
    mHeap = nullptr;
    return result;
}

void ResourceView::setCurrentHeap(sead::Heap* heap) {
    botw::global_at<gptr<sead::Heap>, 0x1047c3b8>() = heap;
}

void ResourceView::clearCurrentHeap() { setCurrentHeap(nullptr); }

BOTW_EXPORT(0x037e59a8, &ResourceView::parse);
BOTW_EXPORT(0x037e59c4, &ResourceView::prepare);
BOTW_EXPORT(0x037e59f4, &ResourceView::finishParsing);
BOTW_EXPORT(0x037e5a44, &ResourceView::setCurrentHeap);
BOTW_EXPORT(0x037e5a50, &ResourceView::clearCurrentHeap);

} // namespace
} // namespace ksys::res
