namespace {
struct InferredInner {
    unsigned char unknown_0[24];
    float value;
};

struct InferredObject {
    unsigned char unknown_0[8];
    InferredInner* inner;
};
} // namespace

extern "C" float fn_0409679c(const InferredObject* object) { return object->inner->value; }

typedef int s32;

struct ThreadAllocatorContext;

extern "C" ThreadAllocatorContext** fn_0434d168(void*);

extern "C" unsigned char data_1045cc14[];

namespace {
struct Allocator {
    void** vtable;
};

struct ThreadContext {
    char unknown_0[0x2C];
    Allocator* allocator;
};
} // namespace

extern "C" void fn_04099d2c(void) {
    ThreadContext* context = (ThreadContext*)*fn_0434d168(data_1045cc14);
    Allocator* allocator = context->allocator;

    ((s32 (*)(Allocator*, s32))allocator->vtable[5])(allocator, 0x2C);
}
