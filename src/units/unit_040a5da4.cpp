struct ThreadAllocatorContext;

extern "C" ThreadAllocatorContext** fn_0434d168(void*);

extern "C" unsigned char data_1045cc14[];

namespace {
struct Allocator {
    void** vtable;
};

struct ThreadContext {
    char padding_0[0x2C];
    Allocator* allocator;
};
} // namespace

extern "C" void fn_040a8f80(int first, int count) {
    ThreadContext* context = reinterpret_cast<ThreadContext*>(*fn_0434d168(data_1045cc14));
    Allocator* allocator = context->allocator;

    ((int (*)(Allocator*, int, int))allocator->vtable[7])(allocator, first, count * 4);
}

extern "C" void fn_040a9040(int first, int count) {
    ThreadContext* context = reinterpret_cast<ThreadContext*>(*fn_0434d168(data_1045cc14));
    Allocator* allocator = context->allocator;

    ((int (*)(Allocator*, int, int))allocator->vtable[7])(allocator, first, count << 5);
}

extern "C" unsigned fn_040a921c(void* p) { return *(unsigned*)((char*)p + 4); }

extern "C" void fn_040a9224(void* object, void* other) {
    int value = *(int*)object;
    *(int*)object = *(int*)other;
    *(int*)other = value;
}

extern "C" void fn_040a924c(void* p, void* q) {
    unsigned t = *(unsigned*)((char*)p + 0);
    *(unsigned*)((char*)p + 0) = *(unsigned*)((char*)q + 0);
    *(unsigned*)((char*)q + 0) = t;
    unsigned u = *(unsigned*)((char*)p + 4);
    *(unsigned*)((char*)p + 4) = *(unsigned*)((char*)q + 4);
    *(unsigned*)((char*)q + 4) = u;
    unsigned w = *(unsigned*)((char*)p + 8);
    *(unsigned*)((char*)p + 8) = *(unsigned*)((char*)q + 8);
    *(unsigned*)((char*)q + 8) = w;
}
