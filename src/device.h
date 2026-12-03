#pragma once

#include  "utils.hpp"
#include  "window.h"
#include <VkBootstrap.h>
#include <vma/vk_mem_alloc.h>

class FrameInFlight;


class VulkanContext {

public:

	VkDevice m_device = VK_NULL_HANDLE;
	VkInstance m_instance = VK_NULL_HANDLE;
	VkPhysicalDevice m_physical_device = VK_NULL_HANDLE;
	VkDebugUtilsMessengerEXT m_debug_utils_messenger_ext = VK_NULL_HANDLE;
	VkSurfaceKHR m_surface_khr = VK_NULL_HANDLE;
	VkQueue m_graphics_queue = VK_NULL_HANDLE;
	VkQueue m_compute_queue = VK_NULL_HANDLE;
	uint32_t m_graphics_family_index = 0;
	uint32_t m_compute_family_index = 0;
	vkb::Device m_vkb_device{};
	VmaAllocator m_allocator = nullptr;


public:

  VulkanContext(const VulkanContext& rhs) = delete;
  VulkanContext& operator=(const VulkanContext& rhs) = delete;
  
  VulkanContext(const VulkanContext&& rhs) = delete;
  VulkanContext&& operator=(const VulkanContext&& rhs) = delete;

  VulkanContext(Window* pWindow);
  ~VulkanContext();
  void immediate_submit(const std::function<void(const VkCommandBuffer cmd)>&& function) const;
  

private:

	void create_immediate_primitives();
	void init();
	void destroy() const;


	Window* m_window;

	// stuff for immediate execute
	VkCommandPool m_command_pool = VK_NULL_HANDLE;
	VkCommandBuffer m_command_buffer = VK_NULL_HANDLE;
	VkFence m_fence = VK_NULL_HANDLE;

};



class FrameInFlight {

public:
  VkFence m_fence = VK_NULL_HANDLE;
  VkSemaphore m_render_semaphore = VK_NULL_HANDLE;
  VkSemaphore m_swap_chain_semaphore = VK_NULL_HANDLE;
  VkCommandBuffer m_cmd_buffer = VK_NULL_HANDLE;
  VkCommandPool m_cmd_pool = VK_NULL_HANDLE;

public:

  uint32_t frame_counter = 0;

public:

  FrameInFlight(const FrameInFlight& other) = delete;
  FrameInFlight& operator=(const FrameInFlight& other) = delete;

  FrameInFlight(const FrameInFlight&& other) = delete;
  FrameInFlight&& operator=(const FrameInFlight&& other) = delete;

  FrameInFlight(VulkanContext* context);
  ~FrameInFlight();


private:
  
	void init();
	void destroy() const;

	VulkanContext* m_vulkan_context = nullptr;


};

