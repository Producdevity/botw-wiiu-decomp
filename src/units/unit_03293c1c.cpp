extern "C" bool fn_0328d560(void* p) { return false; }

extern "C" const float data_102a1cd4;

extern "C" float fn_0328d5a4(void* p) { return data_102a1cd4; }

extern "C" bool fn_0328d5b0(void* p) { return false; }

extern "C" bool fn_0328d5b8(void* p) { return false; }

extern "C" bool fn_0328d5c8(void* p) { return false; }

extern "C" bool fn_0328d5d0(void* p) { return false; }

extern "C" void fn_0328dcf8(void* p, unsigned v) { *(unsigned*)((char*)p + 176) = v; }

extern "C" int fn_0328e9f0(void*);

extern "C" void fn_033a18f0(void*, void*);

namespace {
struct ValuePairTarget {
    char unknown_0[0xB8];
    int value_b8;
    int value_bc;
};
} // namespace

extern "C" void fn_0328eb88(void* object) {
    static_cast<ValuePairTarget*>(object)->value_b8 = 0;
    if (fn_0328e9f0(object) != 0) {
        fn_033a18f0(&static_cast<ValuePairTarget*>(object)->value_b8,
                    &static_cast<ValuePairTarget*>(object)->value_bc);
    }
}

extern "C" void* fn_03290c40(void* p) { return (char*)p + 184; }

extern "C" unsigned data_1054cdc0;

extern "C" float data_1054cdc4;

extern "C" float data_1054cdc8;

extern "C" unsigned data_1054cdcc;

extern "C" const float data_102a23b4;

extern "C" const float data_102a23b8;

extern "C" void fn_03293c1c() {
    data_1054cdc0 = 0;
    data_1054cdc4 = data_102a23b4;
    data_1054cdc8 = data_102a23b8;
    data_1054cdcc = 0x8004efu;
}
