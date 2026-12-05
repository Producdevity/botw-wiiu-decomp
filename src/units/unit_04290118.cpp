struct ThreadAllocatorContext;

extern "C" ThreadAllocatorContext** fn_0434d168(void*);

extern "C" unsigned char data_1045cc14[];

namespace {
struct Allocator {
    void* const* vtable;
};

struct ThreadContext {
    unsigned char padding_0[0x2C];
    Allocator* allocator;
};
} // namespace

extern "C" void fn_0429003c(int object) {
    Allocator* allocator;

    if (object == 0) {
        allocator = reinterpret_cast<ThreadContext*>(*fn_0434d168(data_1045cc14))->allocator;
        ((int (*)(Allocator*, int))allocator->vtable[5])(allocator, 0x10);
    }
}
