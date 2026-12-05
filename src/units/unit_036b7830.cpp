#include "botw/teardown.h"
#include "botw/ghs_intrinsics.h"

extern "C" int fn_036aaff8(void* p, void* q) {
    if (*(unsigned*)((char*)p + 4) < *(unsigned*)((char*)q + 4))
        return -1;
    return *(unsigned*)((char*)p + 4) > *(unsigned*)((char*)q + 4);
}

extern "C" int fn_036af480(void* p, void* q) {
    if (*(unsigned*)((char*)p + 4) < *(unsigned*)((char*)q + 0))
        return -1;
    return *(unsigned*)((char*)p + 4) > *(unsigned*)((char*)q + 0);
}

extern "C" void fn_036b789c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" const unsigned char data_10263910;

namespace {
struct Context {
    void* payload;
    const void* dispatch;
};
} // namespace

extern "C" void* fn_036b791c(void* memory, void* payload) {
    __schedule_barrier();
    if (!memory) {
        memory = fn_0308e578(sizeof(Context));
        if (!memory)
            return memory;
    }
    Context* context = static_cast<Context*>(memory);
    context->payload = payload;
    context->dispatch = &data_10263910;
    return memory;
}
