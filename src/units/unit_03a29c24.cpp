extern "C" void* fn_0308e578(unsigned);

extern "C" void fn_03a26258(void*);

extern "C" void fn_03a2706c(void*, void*, void*, void*);

extern "C" int data_1035b7c4;

namespace {
struct VtableFlagsInitTarget {
    char unknown_0[0x10];
    int* vtable;
    char unknown_14[0xA];
    unsigned short flags;
};
} // namespace

extern "C" void* fn_03a29a78(void* object, void* first, void* second, void* third) {
    if ((object != 0) || (object = fn_0308e578(0x3CU), object != 0)) {
        fn_03a26258(object);
        static_cast<VtableFlagsInitTarget*>(object)->vtable = &data_1035b7c4;
        fn_03a2706c(object, first, second, third);
        static_cast<VtableFlagsInitTarget*>(object)->flags |= 0x20;
    }
    return object;
}
