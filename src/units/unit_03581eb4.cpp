typedef unsigned char u8;

typedef unsigned short u16;

typedef int s32;

extern "C" void fn_03581858(void*);

namespace {
struct ActiveCounterTarget {
    unsigned char unknown_0[0x40];
    u8 active;
    unsigned char unknown_41[0x27D9];
    u16 counter;
};
} // namespace

extern "C" void fn_03581900(void* object) {
    u16 counter;

    if (static_cast<ActiveCounterTarget*>(object)->active != 0) {
        fn_03581858(object);
        counter = static_cast<ActiveCounterTarget*>(object)->counter;
        if (counter != 0) {
            static_cast<ActiveCounterTarget*>(object)->counter = counter - 1;
        }
    }
}
