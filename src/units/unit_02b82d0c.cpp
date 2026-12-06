typedef signed char s8;

typedef int s32;

extern "C" int fn_02a279dc(void*, void*);

extern "C" void* data_1046378c;

namespace {
struct Singleton {
    unsigned char unknown_0[0x5C0];
    unsigned char registry[4];
};

struct RegistryHandleOwner {
    unsigned char unknown_0[8];
    s32 state;
    s8 flag;
    unsigned char unknown_d[0xA3];
    void* handle;
};
} // namespace

extern "C" void fn_02b828b0(void* object_ptr) {
    void* registry = ((Singleton*)data_1046378c)->registry;
    if (registry != 0) {
        fn_02a279dc(registry, static_cast<RegistryHandleOwner*>(object_ptr)->handle);
    }
    static_cast<RegistryHandleOwner*>(object_ptr)->state = 2;
    static_cast<RegistryHandleOwner*>(object_ptr)->flag = 0;
}
