#ifndef FLORA_MEMORY_COMMON_H
#define FLORA_MEMORY_COMMON_H

#include <cstdint>
#include <cassert>

#define FLORA_KB(x) ((size_t)(x) * 1024ULL)
#define FLORA_MB(x) (FLORA_KB(x) * 1024ULL)
#define FLORA_GB(x) (FLORA_MB(x) * 1024ULL)

#define FLORA_DEFAULT_ALIGNMENT    16
#define FLORA_CACHE_LINE_ALIGNMENT 64

enum class FloraMemoryTag : uint8_t {
	GENERAL = 0,
	CORE,
	RENDERING,
	PHYSICS,
	SCENE,
	TEMPORARY,
	COUNT
};

inline uintptr_t floraAlignForward(uintptr_t ptr, size_t alignment) {
	assert((alignment & (alignment - 1)) == 0 && "Aligment must be power of 2");
	return (ptr + (alignment - 1)) & ~(alignment - 1);
}

inline void* floraAlignForward(void* ptr, size_t aligment) {
	return reinterpret_cast<void*>(floraAlignForward(reinterpret_cast<uintptr_t>(ptr), aligment));
}

inline bool floraIsAligned(const void* ptr, size_t alignment) {
	return (reinterpret_cast<uintptr_t>(ptr) & (alignment - 1)) == 0;
}

#endif // !FLORA_MEMORY_COMMON_H

