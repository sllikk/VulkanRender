#pragma once

#include "device.h"

	
class VulkanContext;
class Window;

class Swap_chain {

public:
  
  VkSwapchainKHR m_swap_chain = VK_NULL_HANDLE;
  VkFormat m_format = VK_FORMAT_B8G8R8A8_SRGB;
  uint32_t m_current_image_index = 0;
  bool isResized = false;
  std::vector<VkImage> m_images{};
  std::vector<VkImageView> m_image_views{};

 

public:

  Swap_chain(const Swap_chain& rhs) = delete;
  Swap_chain& operator=(const Swap_chain& rhs) = delete;

  Swap_chain(const Swap_chain&& rhs) = delete;
  Swap_chain&& operator=(const Swap_chain&& rhs) = delete;

  Swap_chain(VulkanContext* vulkan_context, Window* pWindow);
  ~Swap_chain();

  VkResult acquire_next_image(VkSemaphore semaphore, VkFence fence = nullptr);
  void present(VkQueue queue, const VkSemaphore* wait_semaphore, const uint32_t& wait_semaphore_count);
  void update();

private: 

	void init();
	void destroy() const;

	VulkanContext* m_vulkan_context = nullptr;
	Window* m_window = nullptr;


};

