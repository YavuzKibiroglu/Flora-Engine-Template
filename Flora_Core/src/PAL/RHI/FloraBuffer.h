#ifndef FLORABUFFER_H
#define FLORABUFFER_H

#include <cstdint>
#include <vector>
#include <iostream>

enum class FloraBufferType : uint8_t {
	VERTEX,
	INDEX,
	CONSTANT
};

enum class FloraBufferUsage : uint8_t {
	STATIC,
	DYNAMIC
};

class FloraBuffer {
public:

	virtual ~FloraBuffer() = default;

	template<typename T>
	void setData(const std::vector<T>& container,FloraBufferUsage usage = FloraBufferUsage::STATIC) {

		static_assert(std::is_trivially_copyable<T>::value,
			"setData(vector): Vector element type must be trivially copyable (POD)!");
		static_assert(!std::is_pointer<T>::value,
			"setData(vector): Cannot upload a vector of pointers to the GPU!");

#ifdef _DEBUG

		if (container.empty()) return;

#endif // DEBUG


		setDataRaw(container.data(), container.size() * sizeof(T),usage);
	}

	template<typename T,size_t N>
	void setData(const T(&arr)[N],FloraBufferUsage usage = FloraBufferUsage::STATIC) {

		static_assert(std::is_trivially_copyable<T>::value,
			"FloraBuffer: Array element type must be trivially copyable (POD)!");
		static_assert(!std::is_pointer<T>::value,
			"FloraBuffer: Cannot upload an array of pointers to the GPU!");
		static_assert(N > 0, "FloraBuffer: Array cannot be empty!");

		setDataRaw(arr, N * sizeof(T),usage);
	}

	template<typename T>
	void setStruct(const T& dataStruct,FloraBufferUsage usage = FloraBufferUsage::STATIC) {

		static_assert(std::is_class<T>::value, 
			"setStruct: Argument must be a struct or class!");

		static_assert(!std::is_pointer<T>::value,
			"setStruct: Cannot pass pointers to GPU buffers!");

		static_assert(std::is_trivially_copyable<T>::value, 
			"setStruct: Struct must be trivially copyable (POD) to send to GPU memory!");

		setDataRaw(&dataStruct, sizeof(T),usage);
	}

	void setData(const void* data, size_t size,FloraBufferUsage usage = FloraBufferUsage::STATIC) {
		if (data == nullptr || size == 0) return;
		setDataRaw(data, size,usage);
	}

	void updateSubData(const void* data, size_t size, size_t offset) {
#ifdef _DEBUG

		if (data == nullptr || size == 0) return;

		if (offset + size > this->size) {
			std::cerr << "FloraBuffer Error: updateSubData out of bounds! "
				<< "Offset (" << offset << ") + Size (" << size
				<< ") > Buffer capacity (" << size << ")\n";
			return;
		}
#endif

		updateSubDataRaw(data, size, offset);
	}

	FloraBufferType getType() const { return type; }
	size_t getSize() const { return size; }

protected:
	FloraBuffer(FloraBufferType type, size_t size) : type(type),size(size) {}


	//virtual void initialize() = 0; //this will go to RenderDevices vertex buffer creation function
	virtual void setDataRaw(const void* data, size_t size,FloraBufferUsage usage) = 0;
	virtual void updateSubDataRaw(const void* data, size_t size, size_t offset) = 0;

	FloraBufferType type;
	size_t size;
};




#endif // !FLORABUFFER_H

