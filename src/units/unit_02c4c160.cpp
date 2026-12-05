#include "botw/ghs_intrinsics.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" int fn_02c48798(int unused, int value) {
    if (value == 0) {
        return 2;
    }
    return 0;
}

extern "C" bool fn_02c487c0(void* p) { return false; }

extern "C" bool fn_02c487c8(void* p) { return false; }

extern "C" bool fn_02c487dc(void* p) { return false; }

extern "C" void* fn_02c488fc(void* p) { return (char*)p + 76; }

extern "C" void* fn_02c48904(void* p, unsigned v) {
    *(unsigned*)((char*)p + 12) = v;
    return (char*)p + 4;
}

extern "C" void fn_02c48910(void*, void* q) { *(int*)((char*)q + 0) = 0; }

extern "C" unsigned fn_02c4891c(void* p) { return *(unsigned*)((char*)p + 8); }

typedef void (*Action)(void*, void*);

extern "C" void fn_02c48948(void* p) {
    char* self = (char*)p;
    void* target = *(void**)(self + 8);
    ((Action)(*(void* const* const*)((char*)target + 8))[11])(target, *(void**)(self + 4));
    *(int*)(self + 12) += 1;
}

extern "C" void fn_02c48994(void* p) {
    char* self = (char*)p;
    void* target = *(void**)(self + 8);
    ((Action)(*(void* const* const*)((char*)target + 8))[13])(target, *(void**)(self + 4));
    *(int*)(self + 12) = 0;
    __schedule_barrier();
    *(int*)(self + 8) = 0;
}

extern "C" void fn_02c4c388(void* object, unsigned flags) {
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

extern "C" void* fn_02c4c518(void* memory, void* payload) {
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

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030bbd6c(void*, void*);

extern "C" unsigned char data_101c5954[];

extern "C" void fn_02c4cb50(void* self, int flags) {
    unsigned char* vtable = data_101c5954;
    if (self != 0) {
        *(unsigned char**)((char*)self + 24) = vtable;
        fn_030bbd6c(self, 0);
        if (flags & 1)
            fn_0308e6d0(self);
    }
}

extern "C" void fn_02c4cdc8(void* p, unsigned v) { *(unsigned*)((char*)p + 12) = v; }

extern "C" void fn_02c4db68(void* p) { *(int*)((char*)p + 16) = 0; }

extern "C" void fn_02c4dbf4(void* p) { *(int*)((char*)p + 16) = 0; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10490d64, data_10490d68, data_101c5a1c, Token,
                            data_10486200, data_10490d3c, data_101c5984, Token, data_104861f8,
                            data_10490b20, data_101c5944);

extern "C" bool fn_02c4dc78(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
