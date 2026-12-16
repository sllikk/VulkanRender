#pragma once

#include <vma/vk_mem_alloc.h>
#include "utils.hpp"
#include <type_traits>
#include <atomic>

namespace engine_resource {

	enum class EResManagerTypeError : uint8_t {

		None = 0,
		RESOURCE_NOT_FOUND,
		RESOURCE_DAMAGED,

	};


	class RefCounted {

		mutable std::atomic<uint32_t> m_ref_count = 0;
		
	public:

		RefCounted() = default;
		virtual ~RefCounted() = default;

		void increase();
		void dicrease();

		inline uint32_t get_count() const { return m_ref_count.load(); }

	};


	class Resource : public RefCounted
	{

	public:
		
		std::string m_id;

		explicit Resource(const std::string& name);
		virtual ~Resource();

	public: 


	};

	template<typename T>
	class ResourceRef final {

		T* ptr = nullptr;

	public:

		explicit ResourceRef(T* p = nullptr) : ptr(p) {

			if (!std::derived_from<T, RefCounted>) {
				throw std::runtime_error("Class wasn't inherit from RefCounted");
			}
		}

		T& operator*() const {
			return *ptr;
		}
		

		T* operator->() const {
			return ptr;
		}

		bool is_valid() {
			if (ptr == nullptr)
				return false;
			return true;
		}

	};


	template<typename T>
	class ResourceManager {




	};

}