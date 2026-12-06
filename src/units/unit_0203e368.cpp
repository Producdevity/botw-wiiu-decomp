typedef int s32;

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_03464014(void*, int);

namespace {
struct ChildHolder {
    char unknown_0[4];
    void* child;
};
} // namespace

extern "C" void fn_0203d7d4(void* object, s32 flags) {
    void* child;

    if (object != 0) {
        child = static_cast<ChildHolder*>(object)->child;
        if (child != 0) {
            fn_03464014(child, 3);
        }
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" void fn_0203d7d4(void*, int);

extern "C" void fn_0203d8f8(int value) { fn_0203d7d4((void*)value, 3); }
