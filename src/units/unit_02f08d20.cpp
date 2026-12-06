extern "C" void fn_02f0816c(void* p, void* q) {
    *(unsigned*)((char*)p + 180) = (unsigned)q;
    if (q)
        *((unsigned char*)q + 72) = 0;
}

extern "C" void fn_03083708(void*, void*);

extern "C" void fn_03a2b0d4(void* p);

extern "C" void fn_03a2b1e0(int, void*, int);

extern "C" unsigned* fn_03a38bf4(unsigned* context);

namespace {
struct HandleOwnerTarget {
    char unknown_0[0xB0];
    int handle;
};

inline HandleOwnerTarget* fields(void* object) {
    return reinterpret_cast<HandleOwnerTarget*>(object);
}
} // namespace

extern "C" void fn_02f0826c(void* object, void* target) {
    unsigned context;

    if (fields(object)->handle != 0) {
        fn_03a38bf4(&context);
        fn_03083708(target, &context);
        fn_03a2b1e0(fields(object)->handle, &context, 0);
        fn_03a2b0d4(reinterpret_cast<void*>(fields(object)->handle));
    }
}

extern "C" void fn_02f08184(void*, void*, int);

extern "C" void fn_02f0826c(void*, void*);

extern "C" void fn_02f082d8(void* object, void* context) {
    fn_02f08184(object, context, 0);
    fn_02f0826c(object, context);
}

extern "C" void fn_02f08320(void* object, void* context) {
    fn_02f08184(object, context, 1);
    fn_02f0826c(object, context);
}
