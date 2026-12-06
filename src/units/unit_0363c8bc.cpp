extern "C" const float data_102fecfc;

extern "C" float fn_0363af8c(void* p) { return data_102fecfc; }

namespace {
struct VtableDestroyTarget {
    char unknown_0[0xC];
    int* vtable;
};
} // namespace

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_03670f78(void*, void*);

extern "C" int data_102ff150;

extern "C" void fn_0363b5b4(void* object, int flags) {
    if (object != 0) {
        static_cast<VtableDestroyTarget*>(object)->vtable = &data_102ff150;
        fn_03670f78(object, 0);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
