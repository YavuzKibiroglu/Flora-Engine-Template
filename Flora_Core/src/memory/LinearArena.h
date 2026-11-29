#ifndef FLORA_LINEAR_ARENA_H
#define FLORA_LINEAR_ARENA_H

#include "MemoryCommon.h"
#include <cstdlib>
#include <new>

class FloraLinearArena {
public:
	struct Marker {
		size_t offset;
	};

	explicit FloraLinearArena(size_t capacity, size_t alignment = FLORA_CACHE_LINE_ALIGNMENT)
		: m_capacity(capacity), m_offset(0), m_ownsMemory(true) 
	{
#if defined(_MSC_VER)
		m_buffer = static_cast<uint8_t*>(_aligned_malloc(capacity, alignment));
#else
		// std::aligned_alloc takes (alignment, size)
		m_buffer = static_cast<uint8_t*>(std::aligned_alloc(alignment, capacity));
#endif
		assert(m_buffer && "FloraLinearArena: Failed to allocate backing buffer!");

	}

	FloraLinearArena(void* externalBuffer, size_t capacity)
		: m_buffer(static_cast<uint8_t*>(externalBuffer)), m_capacity(capacity), m_offset(0),
		m_ownsMemory(false)
	{
		assert(m_buffer && "FloraLinearArena: Invalid external buffer!");
	}

	~FloraLinearArena() {
		if (m_ownsMemory && m_buffer) {
#if defined(_MSC_VER)
			_aligned_free(m_buffer);
#else
			std::free(m_buffer);
#endif
			m_buffer = nullptr;
		}
	}

	FloraLinearArena(const FloraLinearArena&) = delete;
	FloraLinearArena& operator=(const FloraLinearArena&) = delete;

	FloraLinearArena(FloraLinearArena&& other) noexcept
		: m_buffer(other.m_buffer), m_capacity(other.m_capacity), m_offset(other.m_offset),
		m_ownsMemory(other.m_ownsMemory) 
	{
		other.m_buffer = nullptr;
		other.m_capacity = 0;
		other.m_offset = 0;
		other.m_ownsMemory = false;
	}

	FloraLinearArena& operator=(FloraLinearArena&& other) noexcept {
		if (this != &other) {
			if (m_ownsMemory && m_buffer) {
#if defined(_MSC_VER)
				_aligned_free(m_buffer);
#else
				std::free(m_buffer);
#endif
			}

			m_buffer = other.m_buffer;
			m_capacity = other.m_capacity;
			m_offset = other.m_offset;
			m_ownsMemory = other.m_ownsMemory;

			other.m_buffer = nullptr;
			other.m_capacity = 0;
			other.m_offset = 0;
			other.m_ownsMemory = false;
		}

		return *this;
	}

	inline void* allocate(size_t bytes, size_t alignment = FLORA_DEFAULT_ALIGNMENT) {
		uintptr_t currentPtr = reinterpret_cast<uintptr_t>(m_buffer + m_offset);
		uintptr_t alignedPtr = floraAlignForward(currentPtr, alignment);
		size_t newOffset = (alignedPtr - reinterpret_cast<uintptr_t>(m_buffer)) + bytes;

		if (newOffset > m_capacity) {
			assert(false && "FloraLinearArena: Out of memory!");
			return nullptr;
		}

		m_offset = newOffset;
		return reinterpret_cast<void*>(alignedPtr);
	}

	inline void deallocate(void* ptr, size_t bytes = 0) {

	}

	inline void reset() {
		m_offset = 0;
	}

	template<typename T, typename... Args>
	T* push(Args&&... args) {
		void* mem = allocate(sizeof(T), alignof(T));
		if (!mem) return nullptr;
		return new (mem) T(std::forward<Args>(args)...);
	}

	template<typename T>
	T* pushArray(size_t count, size_t alignment = alignof(T)) {
		void* mem = allocate(sizeof(T) * count, alignment);
		if (!mem) return nullptr;

		if constexpr (!std::is_trivially_default_constructible_v<T>) {
			T* elements = reinterpret_cast<T*>(mem);
			for (size_t i = 0; i < count; i++) {
				new (&elements[i]) T();
			}
		}

		return reinterpret_cast<T*>(mem);
	}

	inline Marker getMarker() const { return Marker{ m_offset }; }
	inline void freeToMarker(Marker marker) {
		assert(marker.offset <= m_offset && "FloraLinearArena: Invalid marker rewind!");
		m_offset = marker.offset;
	}

	inline size_t getUsedMemory() const { return m_offset; }
	inline size_t getCapacity() const { return m_capacity; }
	inline size_t getAvailableMemory() const { return m_capacity - m_offset; }
	inline uint8_t* getRawBuffer() const { return m_buffer; }


private:
	uint8_t* m_buffer = nullptr;
	size_t m_capacity = 0;
	size_t m_offset = 0;
	bool m_ownsMemory = false;
};


class FloraScopedArenaMarker {
public:
	explicit FloraScopedArenaMarker(FloraLinearArena& arena)
		: m_arena(arena), m_marker(arena.getMarker()) {
	}
	~FloraScopedArenaMarker() {
		m_arena.freeToMarker(m_marker);
	}
	FloraScopedArenaMarker(const FloraScopedArenaMarker&) = delete;
	FloraScopedArenaMarker& operator=(const FloraScopedArenaMarker&) = delete;
private:
	FloraLinearArena& m_arena;
	FloraLinearArena::Marker m_marker;
};

#endif // !FLORA_LINEAR_ARENA_H


