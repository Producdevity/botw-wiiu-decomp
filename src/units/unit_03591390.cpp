#include "botw/runtime_tag_query.h"

extern "C" const float data_102e66cc;

extern "C" float fn_03590350(void* p) { return data_102e66cc; }

extern "C" const float data_102e6674;

extern "C" float fn_0359035c(void* p) { return data_102e6674; }

extern "C" const float data_102e66d0;

extern "C" float fn_03590368(void* p) { return data_102e66d0; }

extern "C" float fn_03590374(void* p) { return data_102e6674; }

extern "C" float fn_03590380(void* p) { return data_102e66d0; }

extern "C" {
extern float data_102e66d4;
}

extern "C" float fn_0359038c(void) { return data_102e66d4; }

extern "C" void fn_0359137c(void* object) {
    *(unsigned char*)((char*)object + 76) = 1;
    *(int*)((char*)object + 84) = 2;
}

extern "C" void fn_03591aa8(int, void*) {}

extern "C" unsigned data_1048657c;

extern "C" RuntimeTag data_104896f0;

extern "C" const RuntimeVTable data_102e66f0;

inline void* operator new(__typeof__(sizeof(0)), void* where) { return where; }

struct TypeInfo : RuntimeTag {
    TypeInfo() { vtable = &data_102e66f0; }
};

static inline const RuntimeTag* getTypeInfo() {
    RuntimeTag& token = data_104896f0;
    if (data_1048657c == 0) {
        data_1048657c = 1;
        new (&token) TypeInfo;
    }
    return &token;
}

extern "C" bool fn_03591aac(const void*, const RuntimeTag* other) { return other == getTypeInfo(); }
