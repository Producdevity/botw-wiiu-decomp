extern "C" void fn_030bb668(void*);

extern "C" void fn_030bb69c(void*);

extern "C" void fn_03bc35f0(void*, void*);

namespace {
struct LockedTargetCallTarget {
    char unknown_0[0x44];
    void* argument;
    char mutex[1];
    char unknown_49[0x88 - 0x49];
    void* target;
};
} // namespace

extern "C" void fn_03ba992c(void* object) {
    if (static_cast<LockedTargetCallTarget*>(object)->target != 0) {
        void* mutex = static_cast<LockedTargetCallTarget*>(object)->mutex;

        fn_030bb668(mutex);
        fn_03bc35f0(static_cast<LockedTargetCallTarget*>(object)->target,
                    static_cast<LockedTargetCallTarget*>(object)->argument);
        fn_030bb69c(mutex);
    }
}

extern "C" int fn_03ba9bbc() { return 0; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" unsigned* fn_03ba9bc4(unsigned* context) {
    if (!context)
        context = static_cast<unsigned*>(fn_0308e578(8));
    if (context) {
        context[1] = 0;
        context[0] = 0;
    }
    return context;
}
