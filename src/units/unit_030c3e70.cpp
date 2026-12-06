#include "botw/teardown.h"
#include "botw/runtime_tag_query.h"

extern "C" void fn_030c0778(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_030a5ab4(void* object, unsigned flags);

extern "C" void fn_030c07fc(void* object, unsigned flags) {
    teardown::destroy<fn_030a5ab4, 0, 0>(object, flags);
}

extern "C" void fn_043483c8(int);

extern "C" void fn_030c0b3c(int value) { fn_043483c8(value + 16); }

extern "C" void fn_04348690(int);

extern "C" void fn_030c0b7c(int value) { fn_04348690(value + 108); }

namespace {
struct Table {
    char unknown_0[0x5C];
    int (*prepare)(void*, void*);
    char unknown_60[4];
    int (*run)(void*, void*, void*, int);
};

struct PendingRunTarget {
    unsigned char pending;
    unsigned char running;
    char unknown_2[2];
    char first_region[0x40];
    char second_region[0x40];
    int value_84;
    char unknown_88[8];
    Table* table;
};

inline PendingRunTarget* fields(void* object) {
    return reinterpret_cast<PendingRunTarget*>(object);
}
} // namespace

extern "C" void fn_030c0f4c(void* object) {
    if (fields(object)->pending != 0) {
        fields(object)->table->prepare(object, fields(object)->first_region);
        fields(object)->pending = 0;
        fields(object)->running = 1;
        fields(object)->table->run(object, fields(object)->second_region,
                                   fields(object)->first_region, fields(object)->value_84);
        fields(object)->running = 0;
        return;
    }
    if (fields(object)->running != 0) {
        fields(object)->table->run(object, fields(object)->second_region,
                                   fields(object)->first_region, fields(object)->value_84);
        fields(object)->running = 0;
    }
}

extern "C" void fn_030c0f4c(void* object);

extern "C" void* fn_030c1008(void* object) {
    fn_030c0f4c(object);
    return static_cast<char*>(object) + 4;
}

extern "C" void* fn_030c1038(void* object) {
    fn_030c0f4c(object);
    return static_cast<char*>(object) + 68;
}

extern "C" void fn_030c18dc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" float fn_030c195c(void* p) { return *(float*)((char*)p + 148); }

extern "C" float fn_030c1964(void* p) { return *(float*)((char*)p + 152); }

extern "C" float fn_030c196c(void* p) { return *(float*)((char*)p + 156); }

extern "C" float fn_030c1974(void* p) { return *(float*)((char*)p + 172); }

extern "C" void fn_030c197c(void* object, void* other) {
    *(float*)other = *(float*)((char*)object + 176);
    *(float*)((char*)other + 4) = *(float*)((char*)object + 180);
}

extern "C" void fn_030c1dd4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" float fn_030c1de8(void* p) { return *(float*)((char*)p + 148); }

extern "C" float fn_030c1df0(void* p) { return *(float*)((char*)p + 152); }

extern "C" void fn_030c20f0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" float fn_030c2254(void* p) { return *(float*)((char*)p + 148); }

extern "C" float fn_030c225c(void* p) { return *(float*)((char*)p + 152); }

extern "C" void fn_030c2724(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" float fn_030c2738(void* p) { return *(float*)((char*)p + 212); }

extern "C" float fn_030c2740(void* p) { return *(float*)((char*)p + 216); }

extern "C" float fn_030c2748(void* p) { return *(float*)((char*)p + 220); }

extern "C" float fn_030c2750(void* p) { return *(float*)((char*)p + 224); }

extern "C" void fn_030c2758(void* object, void* other) {
    *(float*)other = *(float*)((char*)object + 228);
    *(float*)((char*)other + 4) = *(float*)((char*)object + 232);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_030c2d68(void* storage) {
    if (!storage)
        return fn_0308e578(12);
    return storage;
}

extern "C" unsigned data_10485d68;

extern "C" RuntimeTag data_10492004;

extern "C" const RuntimeVTable data_1027b498;

inline void* operator new(__typeof__(sizeof(0)), void* where) { return where; }

struct TypeInfo : RuntimeTag {
    TypeInfo() { vtable = &data_1027b498; }
};

static inline const RuntimeTag* getTypeInfo() {
    RuntimeTag& token = data_10492004;
    if (data_10485d68 == 0) {
        data_10485d68 = 1;
        new (&token) TypeInfo;
    }
    return &token;
}

extern "C" bool fn_030c2d94(const void*, const RuntimeTag* other) { return other == getTypeInfo(); }

extern "C" bool fn_030c2e48(void* p) { return false; }

extern "C" const float data_1027b490;

extern "C" float fn_030c2ec8(void* p) { return data_1027b490; }

extern "C" bool fn_030c2ed4(void* p) { return true; }

extern "C" bool fn_030c2f54(void* p) { return false; }

extern "C" int fn_030c2fd4(void* p) { return 2; }

extern "C" int data_1046c944;

extern "C" void fn_030c37a8(int value) { data_1046c944 = value; }
