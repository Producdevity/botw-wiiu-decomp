#include "botw/teardown.h"

extern "C" void fn_04217fd4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_042180b8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434c638(void*, void*);

extern "C" void fn_042181b4(void* object) { fn_0434c638(*(void**)((char*)object + 1704), 0); }

extern "C" void fn_0434c790(int);

extern "C" void fn_042181c0(void* object) { fn_0434c790(*(int*)((char*)object + 1704)); }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_042181c8(void* context) {
    if (!context)
        context = fn_0308e578(60);
    return context;
}

extern "C" void fn_042181f4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0421827c(int, int) {}

namespace {
struct State {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_04218444(void* context) {
    State* state = static_cast<State*>(context);
    state->first = 0;
    state->second = 0;
    return context;
}

extern "C" void fn_04347ca8(int, int);

extern "C" void fn_0421a394(void* object) {
    int value = *(int*)((char*)object + 164);
    if (value)
        fn_04347ca8(*(int*)((char*)object + 156), value);
}
