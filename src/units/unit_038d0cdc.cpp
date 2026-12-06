extern "C" void fn_030bb668(void*);

extern "C" void fn_030bb69c(void*);

extern "C" void fn_038d15dc(void*, void*);

namespace {
struct MutexMemberCallTarget {
    char unknown_0[64];
    char mutex[1];
    char unknown_41[276 - 64 - 1];
    char member[1];
};
} // namespace

extern "C" void fn_038d0bb8(int address, void* arg) {
    MutexMemberCallTarget* object = reinterpret_cast<MutexMemberCallTarget*>(address);

    void* mutex = object->mutex;

    fn_030bb668(mutex);
    fn_038d15dc(object->member, arg);
    fn_030bb69c(mutex);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" unsigned* fn_038d0cf8(unsigned* context) {
    if (!context)
        context = static_cast<unsigned*>(fn_0308e578(16));
    if (context) {
        context[3] = 0;
        context[0] = 0;
        context[2] = 0;
        context[1] = 0;
    }
    return context;
}

extern "C" unsigned* fn_038d0d40(unsigned* context) {
    if (!context)
        context = static_cast<unsigned*>(fn_0308e578(16));
    if (context) {
        context[3] = 0;
        context[0] = 0;
        context[2] = 0;
        context[1] = 0;
    }
    return context;
}

extern "C" unsigned* fn_038d0d88(unsigned* context) {
    if (!context)
        context = static_cast<unsigned*>(fn_0308e578(16));
    if (context) {
        context[3] = 0;
        context[0] = 0;
        context[2] = 0;
        context[1] = 0;
    }
    return context;
}

extern "C" unsigned* fn_038d0dd0(unsigned* context) {
    if (!context)
        context = static_cast<unsigned*>(fn_0308e578(16));
    if (context) {
        context[3] = 0;
        context[0] = 0;
        context[2] = 0;
        context[1] = 0;
    }
    return context;
}

extern "C" unsigned* fn_038d0e18(unsigned* context) {
    if (!context)
        context = static_cast<unsigned*>(fn_0308e578(16));
    if (context) {
        context[3] = 0;
        context[0] = 0;
        context[2] = 0;
        context[1] = 0;
    }
    return context;
}
