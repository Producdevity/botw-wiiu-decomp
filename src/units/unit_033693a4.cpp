extern "C" void fn_033645c8(void*) {}

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_0333bcec(void*, unsigned);

namespace {
struct MemberDestroyTarget {
    char unknown_0[0x3C];
    char member[1];
};
} // namespace

extern "C" void fn_03364cf0(void* object, int flags) {
    if (object != 0) {
        fn_0333bcec(static_cast<MemberDestroyTarget*>(object)->member, 2U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" void fn_03368f18(void* p) { *((unsigned char*)p + 104) = 10; }
