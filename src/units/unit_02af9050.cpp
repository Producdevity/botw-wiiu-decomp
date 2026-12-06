#include "botw/runtime_tag_query.h"

extern "C" void* fn_02af86b4(void* p) { return (char*)p + 1364; }

extern "C" void* fn_02af86c0(void* p) { return (char*)p + 1344; }

namespace {
struct Vtable {
    unsigned char unknown_0[108];
    void (*notify)(void*, int);
};

struct NotifyVtableTarget {
    unsigned char unknown_0[12];
    Vtable* vtable;
};
} // namespace

extern "C" void fn_02af8f60(void* object) {
    int index = 7;
    int remaining = 4;
    do {
        static_cast<NotifyVtableTarget*>(object)->vtable->notify(object, index);
        remaining -= 1;
        index += 1;
    } while (remaining != 0);
}

struct StateSource {
    char unknown_0[0x90];
    void* state;
};

struct StateLink {
    char unknown_0[0x39c];
    StateSource* source;
};

struct StateContext {
    char unknown_0[0x4];
    StateLink* link;
};

extern "C" void* fn_02af8fd8(void* context) {
    StateLink* link = static_cast<StateContext*>(context)->link;
    if (link == 0) {
        return 0;
    }
    StateSource* source = link->source;
    if (source == 0) {
        return 0;
    }
    return source->state;
}

extern "C" unsigned data_104862b8;

extern "C" RuntimeTag data_10486534;

extern "C" const RuntimeVTable data_101a9700;

inline void* operator new(__typeof__(sizeof(0)), void* where) { return where; }

struct TypeInfo : RuntimeTag {
    TypeInfo() { vtable = &data_101a9700; }
};

static inline const RuntimeTag* getTypeInfo() {
    RuntimeTag& token = data_10486534;
    if (data_104862b8 == 0) {
        data_104862b8 = 1;
        new (&token) TypeInfo;
    }
    return &token;
}

extern "C" bool fn_02af90a4(const void*, const RuntimeTag* other) { return other == getTypeInfo(); }
