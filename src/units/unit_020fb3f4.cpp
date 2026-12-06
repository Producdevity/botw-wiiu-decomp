#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"

extern "C" void fn_020fca24(void* object, unsigned flags);

extern "C" void fn_020fac08(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_020fca24, 0, 0>(object, release_flags);
}

namespace {
struct OwnerMemberView {
    void* owner;
    char unknown_4[0x90];
    char member_94[0x3C];
    int value_d0;
};
} // namespace

extern "C" void fn_020fcabc(void*);

extern "C" void fn_0294f720(void*, int, void*);

extern "C" void fn_020fadcc(void* object) {
    OwnerMemberView* view = static_cast<OwnerMemberView*>(object);
    fn_020fcabc(object);
    view->value_d0 = -1;
    fn_0294f720(view->owner, 4, view->member_94);
}

extern "C" void fn_020fc1b8(void*);

extern "C" void fn_02b744a0(void*, float);

extern "C" void* fn_037966a8(void*);

extern "C" float data_100201d0;

namespace {
struct Owner {
    void* target;
    char unknown_4[0xCC];
    int state;
};
} // namespace

extern "C" void fn_020fb39c(void* object) {
    if (((Owner*)object)->state == -1) {
        fn_020fc1b8(object);
        return;
    }
    void* target = fn_037966a8(((Owner*)object)->target);
    if (target != 0) {
        fn_02b744a0(target, data_100201d0);
    }
}

extern "C" bool fn_020fb448(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020fb454(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020fb460(void* p) { return false; }

extern "C" bool fn_020fb468(void* p) { return false; }

extern "C" bool fn_020fb470(void* p) { return true; }

extern "C" bool fn_020fb478(void* p) { return false; }

extern "C" bool fn_020fb480(void* p) { return false; }

extern "C" bool fn_020fb488(void* p) { return true; }

extern "C" void* fn_020fb494(void*, void*) { return 0; }

extern "C" int fn_020fb49c(const void*) { return 0; }

extern "C" bool fn_020fb4a4(void* p) { return true; }

extern "C" void* fn_020fb4ac(const void*) { return 0; }

extern "C" bool fn_020fb4b4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020fb4c8(void*) {}

extern "C" void* fn_020fb4cc(const void*, unsigned int) { return 0; }

extern "C" bool fn_020fb4d4(void*, const void*) { return true; }

extern "C" bool fn_020fb4dc(const unsigned char*) { return false; }

extern "C" float fn_020fb4e4(void* p) { return *(float*)(*(char**)((char*)p + 28) + 0); }
