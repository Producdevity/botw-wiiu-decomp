extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030bb614(void*, unsigned);

namespace {
struct MemberDestroyTarget {
    char unknown_0[0x14];
    char member[1];
};
} // namespace

extern "C" void fn_02e25908(void* object, int flags) {
    if (object != 0) {
        fn_030bb614(static_cast<MemberDestroyTarget*>(object)->member, 2U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" unsigned char fn_02e2595c(void* p) { return *((unsigned char*)p + 17); }
