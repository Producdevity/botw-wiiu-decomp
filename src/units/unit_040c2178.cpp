extern "C" unsigned fn_040b87f8(void* p) { return *(unsigned*)((char*)p + 4); }

extern "C" void* fn_040b8800(void* p, int i) { return *(char**)((char*)p + 0) + i * 4; }

extern "C" unsigned fn_040b8810(void* p) { return *(unsigned*)((char*)p + 4); }

extern "C" unsigned short fn_040b88e8(void* p) { return *(unsigned short*)((char*)p + 4); }

extern "C" void* fn_040b88f0(void* p, int offset) { return (char*)p + offset; }

typedef int s32;

namespace {
struct Allocator {
    void* const* vtable;
};

struct Context {
    unsigned char unknown_0[0x2C];
    Allocator* allocator;
};
} // namespace

struct ThreadAllocatorContext;

extern "C" ThreadAllocatorContext** fn_0434d168(void*);

extern "C" unsigned char data_1045cc14[];

extern "C" void fn_040b88f8(s32 address, s32 size) {
    Context* context = (Context*)*fn_0434d168(data_1045cc14);
    Allocator* allocator = context->allocator;
    ((s32 (*)(Allocator*, s32, s32))allocator->vtable[7])(allocator, address, size);
}

extern "C" void* fn_040b8a58(void* p, int i) { return *(char**)((char*)p + 0) + i * 8; }

extern "C" unsigned fn_040b8a68(void* p) { return *(unsigned*)((char*)p + 4); }

struct ThreadAllocator {
    void* const* vtable;
};

struct ThreadAllocatorContext {
    unsigned char unknown_0[0x2c];
    ThreadAllocator* allocator;
};

typedef void* (*ThreadAllocateFn)(ThreadAllocator* allocator, unsigned size);

extern "C" void* fn_040b8cd0(unsigned size) {
    ThreadAllocator* allocator = (*fn_0434d168(data_1045cc14))->allocator;
    return reinterpret_cast<ThreadAllocateFn>(allocator->vtable[5])(allocator, size);
}

// Observed behavior: read a 32-bit word. Original type and symbol names are unknown.
extern "C" unsigned fn_040b8dac(const unsigned* value) { return *value; }

extern "C" float fn_040b8db4(void* p) { return *(float*)((char*)p + 0); }

extern "C" unsigned char fn_040b8dbc(void* p) { return *((unsigned char*)p + 0); }

extern "C" unsigned fn_040b8ed8(void* p) { return *(unsigned*)((char*)p + 4); }

extern "C" void* fn_040b8f00(void* p, int i) { return *(char**)((char*)p + 0) + i * 4; }

extern "C" void fn_040b8f10(void* p) { *(int*)((char*)p + 4) = 0; }

extern "C" void fn_040b9190(void* object, int value) {
    *(int*)((char*)object + 4) = (*(int*)((char*)object + 4)) - value;
}

extern "C" void* fn_040b91a0(void* p, int i) { return *(char**)((char*)p + 0) + i * 4; }

extern "C" unsigned fn_040b91b0(void* p) { return *(unsigned*)((char*)p + 4); }

extern "C" void* fn_040b92a4(void* p, int i) { return *(char**)((char*)p + 0) + i * 4; }

extern "C" void* fn_040ba16c(void* p, int i) { return *(char**)((char*)p + 0) + i * 4; }

extern "C" void fn_040ba3b8(void* object, void* other) {
    unsigned short value = *(unsigned short*)object;
    *(unsigned short*)object = *(unsigned short*)other;
    *(unsigned short*)other = value;
}

extern "C" void* fn_040ba4b0(void* p, int i) { return *(char**)((char*)p + 0) + i * 4; }

extern "C" unsigned fn_040ba634(void* p) { return *(unsigned*)((char*)p + 4); }

extern "C" void fn_040ba7ac(void* p, void* q) {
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

extern "C" void fn_040bd644() {}

extern "C" void fn_040c1cd4() {}
