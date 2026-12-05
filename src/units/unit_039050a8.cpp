#include "botw/runtime_tag_query.h"

extern "C" void fn_039021a0(int, void*) {}

extern "C" bool fn_039021a4(void* p) { return false; }

extern "C" bool fn_039021ac(void* p) { return false; }

extern "C" int fn_03902374(int value, int index) { return (((unsigned)value) == index) ? 0 : -1; }

extern "C" const float data_103375c0;

extern "C" char* data_1047c390;

extern "C" void fn_03ba9d2c(int, float);

extern "C" void* fn_03baa330(int);

namespace {
struct Settings {
    unsigned char padding_0[44];
    float scale;
};

struct Globals {
    unsigned char padding_0[32];
    Settings* settings;
};

struct Entry {
    unsigned char padding_0[104];
    float value;
};
} // namespace

extern "C" void fn_039039ac(int owner, int handle) {
    float scale;
    Entry* entry;

    if (handle != 0) {
        entry = (Entry*)fn_03baa330(handle);
        if (entry != 0) {
            scale = data_103375c0;
            if ((void*)data_1047c390 != 0) {
                scale = ((Globals*)data_1047c390)->settings->scale;
            }
            fn_03ba9d2c(handle, entry->value * scale);
        }
    }
}

extern "C" unsigned data_104876d4;

extern "C" RuntimeTag data_104876d0;

extern "C" const RuntimeVTable data_10337058;

inline void* operator new(__typeof__(sizeof(0)), void* where) { return where; }

struct TypeInfo : RuntimeTag {
    TypeInfo() { vtable = &data_10337058; }
};

static inline const RuntimeTag* getTypeInfo() {
    RuntimeTag& token = data_104876d0;
    if (data_104876d4 == 0) {
        data_104876d4 = 1;
        new (&token) TypeInfo;
    }
    return &token;
}

extern "C" bool fn_03905ac4(const void*, const RuntimeTag* other) { return other == getTypeInfo(); }

extern "C" const float data_103376cc;

extern "C" float fn_03905b3c(void* p) { return data_103376cc; }

extern "C" const float data_103375c4;

extern "C" float fn_03905b48(void* p) { return data_103375c4; }

extern "C" float fn_03905b54(void* p) { return data_103375c0; }

extern "C" float fn_03905b60(void* p) { return data_103375c4; }

extern "C" float fn_03905b6c(void* p) { return data_103375c0; }

extern "C" void fn_03905b78(int, void*) {}

extern "C" const float data_103376f0;

extern "C" float fn_03905d54(void* p) { return data_103376f0; }

extern "C" const float data_103376f4;

extern "C" float fn_03905d60(void* p) { return data_103376f4; }

extern "C" const float data_103376f8;

extern "C" float fn_03905df4(void* p) { return data_103376f8; }

extern "C" const float data_103376fc;

extern "C" float fn_03905e00(void* p) { return data_103376fc; }

extern "C" const float data_10337700;

extern "C" float fn_03905e94(void* p) { return data_10337700; }

extern "C" const float data_10337704;

extern "C" float fn_03905ea0(void* p) { return data_10337704; }
