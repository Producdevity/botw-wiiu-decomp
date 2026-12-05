extern "C" unsigned char* fn_04338b08(unsigned char* object) { return object + 16; }

extern "C" int fn_04338b10(void* object, int value) { return (*(int*)object) + value; }

extern "C" void* fn_04338b94(void* p, int i) { return *(char**)((char*)p + 0) + i * 40; }

extern "C" void* fn_04338ba4(void* p, int i) { return *(char**)((char*)p + 0) + i * 224; }
