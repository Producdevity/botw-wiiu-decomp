#include "botw/runtime_type_chain.h"
#include "botw/teardown.h"

extern "C" void fn_03908f18(void*, void*, void*) {}

extern "C" int fn_0390ad68(void* p) { return 2; }

extern "C" int fn_0390adb0(void* object) { return (*(int*)((char*)object + 24)) << 1; }

extern "C" int fn_0390af50(void* p) { return 2; }

extern "C" int data_1033791c[];

extern "C" int fn_0390af58(int value, int index) { return data_1033791c[index * 5]; }

extern "C" unsigned char data_10337924[];

extern "C" unsigned short fn_0390af6c(int value, int index) {
    const int offset = index * 20;
    return *(unsigned short*)(data_10337924 + offset);
}

extern "C" unsigned char data_10337928[];

extern "C" int fn_0390af80(int value, int index) {
    const int offset = index * 20;
    return *(int*)(data_10337928 + offset);
}

extern "C" unsigned char data_1033792c[];

extern "C" int fn_0390af94(int value, int index) {
    const int offset = index * 20;
    return *(int*)(data_1033792c + offset);
}

extern "C" unsigned char data_10337920[];

extern "C" int fn_0390afa8(int value, int index) {
    const int offset = index * 20;
    return *(int*)(data_10337920 + offset);
}

extern "C" int fn_0390afbc(void* p) { return 2; }

extern "C" unsigned char data_10337944[];

extern "C" int fn_0390afc4(int value, int index) {
    const int offset = index << 3;
    return *(int*)(data_10337944 + offset);
}

extern "C" unsigned char data_10337948[];

extern "C" int fn_0390afd8(int value, int index) {
    const int offset = index << 3;
    return *(int*)(data_10337948 + offset);
}

extern "C" int fn_0390afec(void* p) { return 6; }

extern "C" unsigned char data_10337954[];

extern "C" int fn_0390aff4(int value, int index) {
    const int offset = index << 3;
    return *(int*)(data_10337954 + offset);
}

extern "C" unsigned char data_10337958[];

extern "C" int fn_0390b008(int value, int index) {
    const int offset = index << 3;
    return *(int*)(data_10337958 + offset);
}

extern "C" int fn_0390bfac(void* p) { return 2; }

extern "C" int fn_0390bff4(void* object) { return (*(int*)((char*)object + 24)) << 1; }

extern "C" int fn_0390c194(void* p) { return 3; }

extern "C" int data_10337c08[];

extern "C" int fn_0390c19c(int value, int index) { return data_10337c08[index * 5]; }

extern "C" unsigned char data_10337c10[];

extern "C" unsigned short fn_0390c1b0(int value, int index) {
    const int offset = index * 20;
    return *(unsigned short*)(data_10337c10 + offset);
}

extern "C" unsigned char data_10337c14[];

extern "C" int fn_0390c1c4(int value, int index) {
    const int offset = index * 20;
    return *(int*)(data_10337c14 + offset);
}

extern "C" unsigned char data_10337c18[];

extern "C" int fn_0390c1d8(int value, int index) {
    const int offset = index * 20;
    return *(int*)(data_10337c18 + offset);
}

extern "C" unsigned char data_10337c0c[];

extern "C" int fn_0390c1ec(int value, int index) {
    const int offset = index * 20;
    return *(int*)(data_10337c0c + offset);
}

extern "C" int fn_0390c200(void* p) { return 2; }

extern "C" unsigned char data_103379c4[];

extern "C" int fn_0390c208(int value, int index) {
    const int offset = index << 3;
    return *(int*)(data_103379c4 + offset);
}

extern "C" unsigned char data_103379c8[];

extern "C" int fn_0390c21c(int value, int index) {
    const int offset = index << 3;
    return *(int*)(data_103379c8 + offset);
}

extern "C" int fn_0390c230(void* p) { return 6; }

extern "C" unsigned char data_103379d4[];

extern "C" int fn_0390c238(int value, int index) {
    const int offset = index << 3;
    return *(int*)(data_103379d4 + offset);
}

extern "C" unsigned char data_103379d8[];

extern "C" int fn_0390c24c(int value, int index) {
    const int offset = index << 3;
    return *(int*)(data_103379d8 + offset);
}

extern "C" int fn_0390d194(void* p) { return 2; }

extern "C" int fn_0390d1dc(void* object) { return (*(int*)((char*)object + 24)) << 1; }

extern "C" int fn_0390d37c(void* p) { return 3; }

extern "C" int data_10337c80[];

extern "C" int fn_0390d384(int value, int index) { return data_10337c80[index * 5]; }

extern "C" unsigned char data_10337c88[];

extern "C" unsigned short fn_0390d398(int value, int index) {
    const int offset = index * 20;
    return *(unsigned short*)(data_10337c88 + offset);
}

extern "C" unsigned char data_10337c8c[];

extern "C" int fn_0390d3ac(int value, int index) {
    const int offset = index * 20;
    return *(int*)(data_10337c8c + offset);
}

extern "C" unsigned char data_10337c90[];

extern "C" int fn_0390d3c0(int value, int index) {
    const int offset = index * 20;
    return *(int*)(data_10337c90 + offset);
}

extern "C" unsigned char data_10337c84[];

extern "C" int fn_0390d3d4(int value, int index) {
    const int offset = index * 20;
    return *(int*)(data_10337c84 + offset);
}

extern "C" int fn_0390d3e8(void* p) { return 2; }

extern "C" unsigned char data_10337a44[];

extern "C" int fn_0390d3f0(int value, int index) {
    const int offset = index << 3;
    return *(int*)(data_10337a44 + offset);
}

extern "C" unsigned char data_10337a48[];

extern "C" int fn_0390d404(int value, int index) {
    const int offset = index << 3;
    return *(int*)(data_10337a48 + offset);
}

extern "C" int fn_0390d418(void* p) { return 6; }

extern "C" unsigned char data_10337a54[];

extern "C" int fn_0390d420(int value, int index) {
    const int offset = index << 3;
    return *(int*)(data_10337a54 + offset);
}

extern "C" unsigned char data_10337a58[];

extern "C" int fn_0390d434(int value, int index) {
    const int offset = index << 3;
    return *(int*)(data_10337a58 + offset);
}

extern "C" int fn_0390fe44(void* p) { return 2; }

extern "C" int fn_0390fe8c(void* object) { return (*(int*)((char*)object + 24)) << 1; }

extern "C" int fn_0391002c(void* p) { return 3; }

extern "C" int data_10337dac[];

extern "C" int fn_03910034(int value, int index) { return data_10337dac[index * 5]; }

extern "C" unsigned char data_10337db4[];

extern "C" unsigned short fn_03910048(int value, int index) {
    const int offset = index * 20;
    return *(unsigned short*)(data_10337db4 + offset);
}

extern "C" unsigned char data_10337db8[];

extern "C" int fn_0391005c(int value, int index) {
    const int offset = index * 20;
    return *(int*)(data_10337db8 + offset);
}

extern "C" unsigned char data_10337dbc[];

extern "C" int fn_03910070(int value, int index) {
    const int offset = index * 20;
    return *(int*)(data_10337dbc + offset);
}

extern "C" unsigned char data_10337db0[];

extern "C" int fn_03910084(int value, int index) {
    const int offset = index * 20;
    return *(int*)(data_10337db0 + offset);
}

extern "C" int fn_03910098(void* p) { return 2; }

extern "C" unsigned char data_10337bb4[];

extern "C" int fn_039100a0(int value, int index) {
    const int offset = index << 3;
    return *(int*)(data_10337bb4 + offset);
}

extern "C" unsigned char data_10337bb8[];

extern "C" int fn_039100b4(int value, int index) {
    const int offset = index << 3;
    return *(int*)(data_10337bb8 + offset);
}

extern "C" int fn_039100c8(void* p) { return 6; }

extern "C" unsigned char data_10337bc4[];

extern "C" int fn_039100d0(int value, int index) {
    const int offset = index << 3;
    return *(int*)(data_10337bc4 + offset);
}

extern "C" unsigned char data_10337bc8[];

extern "C" int fn_039100e4(int value, int index) {
    const int offset = index << 3;
    return *(int*)(data_10337bc8 + offset);
}

extern "C" bool fn_039109d8(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10495d78, data_10496bd0, data_1033790c, Token,
                            data_10495d74, data_10496be0, data_103378fc, Token, data_10490490,
                            data_104957dc, data_103378ec);

extern "C" bool fn_039109e0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" void fn_03908f1c(void* object, unsigned flags);

extern "C" void fn_03910a9c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_03908f1c, 0, 0>(object, release_flags);
}

extern "C" unsigned char data_10337e60[];

extern "C" void* fn_03910af0() { return data_10337e60; }

extern "C" unsigned char data_103378d4[];

extern "C" void* fn_03910afc() { return data_103378d4; }

extern "C" const float data_10595254;

extern "C" float fn_03910b08(void* p) { return data_10595254; }

extern "C" bool fn_03910b14(void* p) { return false; }

extern "C" void fn_03910d1c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_03908f1c, 0, 0>(object, release_flags);
}

extern "C" unsigned char data_10337e84[];

extern "C" void* fn_03910d70() { return data_10337e84; }

extern "C" unsigned char data_103378b4[];

extern "C" void* fn_03910d7c() { return data_103378b4; }

extern "C" const float data_1059525c;

extern "C" float fn_03910d88(void* p) { return data_1059525c; }

extern "C" bool fn_03910d94(void* p) { return true; }

extern "C" void fn_03910f94(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_03908f1c, 0, 0>(object, release_flags);
}

extern "C" unsigned char data_10337eac[];

extern "C" void* fn_03910fe8() { return data_10337eac; }

extern "C" unsigned char data_103378e4[];

extern "C" void* fn_03910ff4() { return data_103378e4; }

extern "C" const float data_10595264;

extern "C" float fn_03911000(void* p) { return data_10595264; }

extern "C" int fn_0391100c(void* p) { return 3; }

extern "C" void fn_039115c0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_03908f1c, 0, 0>(object, release_flags);
}

extern "C" unsigned char data_10337f40[];

extern "C" void* fn_03911614() { return data_10337f40; }

extern "C" unsigned char data_103378cc[];

extern "C" void* fn_03911620() { return data_103378cc; }
