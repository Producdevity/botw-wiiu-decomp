extern "C" void* fn_04194a8c(void* p) { return (char*)p + 48; }

extern "C" unsigned fn_04194a94(void* p) { return *(unsigned*)((char*)p + 4); }

struct Opaque_04194a9c;

extern "C" {
extern Opaque_04194a9c* data_10480394;
}

extern "C" Opaque_04194a9c* fn_04194a9c(void) { return data_10480394; }

extern "C" void* fn_04194fb0(void* p, int i) { return *(char**)((char*)p + 0) + i * 8; }
