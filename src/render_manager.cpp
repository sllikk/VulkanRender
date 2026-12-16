#include "render_manager.h"
#include "timer.h"
#include "resources.h"




RenderManager::RenderManager(Window* window, Timer* timer) : m_window(window), m_timer(timer)
{
	m_vk_context = std::make_unique<VulkanContext>(window);
	m_swapchain = std::make_unique<Swap_chain>(m_vk_context.get(), window);

	for (int i = 0; i < FRAME_IN_FLIGHTS; i++) {
		m_frames_in_flight[i] = std::make_unique<FrameInFlight>(m_vk_context.get());
	}
	

}


RenderManager::~RenderManager()
{
	if (m_vk_context != nullptr)
		vkDeviceWaitIdle(m_vk_context->m_device);
}


void RenderManager::init()
{
	//engine_resource::ResourceRef<engine_resource::Resource> ref = engine_resource::ResourceRef<engine_resource::Resource>( new engine_resource::Resource(""));


}

void RenderManager::update()
{
	m_current_frame_in_flight = m_frames_in_flight[m_frame_count % FRAME_IN_FLIGHTS].get();
	m_swapchain->update();
	render();
	m_frame_count++;


}


void RenderManager::destroy()
{

}


void RenderManager::render()
{
	THROW_IF_ERROR(vkWaitForFences(m_vk_context->m_device, 1, &m_current_frame_in_flight->m_fence, VK_TRUE, UINT64_MAX));
	THROW_IF_ERROR(vkResetFences(m_vk_context->m_device, 1, &m_current_frame_in_flight->m_fence));

	VkResult res = m_swapchain->acquire_next_image(m_current_frame_in_flight->m_swap_chain_semaphore);
	if (res == VK_ERROR_OUT_OF_DATE_KHR) {
		m_swapchain->isResized = true;
		return;
	}


	THROW_IF_ERROR(vkResetCommandBuffer(m_current_frame_in_flight->m_cmd_buffer, 0));
	THROW_IF_ERROR(vkResetCommandPool(m_vk_context->m_device, m_current_frame_in_flight->m_cmd_pool, 0));

	VkCommandBufferBeginInfo cmd_begin_info = VkUtils::command_buffer_begin_info(VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT, nullptr);
	THROW_IF_ERROR(vkBeginCommandBuffer(m_current_frame_in_flight->m_cmd_buffer, &cmd_begin_info));

	VkUtils::transition_image(m_current_frame_in_flight->m_cmd_buffer, m_swapchain->m_images[m_swapchain->m_current_image_index], VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_UNDEFINED);

	VkClearValue clearValue{};
	clearValue.color = { 0.2, 0.3, 0.5, 0.5 };

	VkRenderingAttachmentInfo rendering_attachment_info{};
	rendering_attachment_info.sType = VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO;
	rendering_attachment_info.pNext = nullptr;
	rendering_attachment_info.imageLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
	rendering_attachment_info.imageView = m_swapchain->m_image_views[m_swapchain->m_current_image_index];
	rendering_attachment_info.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
	rendering_attachment_info.loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
	rendering_attachment_info.clearValue = clearValue;

	VkRenderingInfo rendering_info = {};
	rendering_info.sType = VK_STRUCTURE_TYPE_RENDERING_INFO;
	rendering_info.pNext = nullptr;
	rendering_info.layerCount = 1;
	rendering_info.colorAttachmentCount = 1;
	rendering_info.pColorAttachments = &rendering_attachment_info;
	rendering_info.renderArea.extent.width = m_window->get_window_extent().m_window_width;
	rendering_info.renderArea.extent.height = m_window->get_window_extent().m_window_height;

	vkCmdBeginRendering(m_current_frame_in_flight->m_cmd_buffer, &rendering_info);

	vkCmdEndRendering(m_current_frame_in_flight->m_cmd_buffer);
	
	VkUtils::transition_image(m_current_frame_in_flight->m_cmd_buffer, m_swapchain->m_images[m_swapchain->m_current_image_index], VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_PRESENT_SRC_KHR);

	THROW_IF_ERROR(vkEndCommandBuffer(m_current_frame_in_flight->m_cmd_buffer));

	VkCommandBufferSubmitInfo cmd_submit_info = VkUtils::command_buffer_submit(m_current_frame_in_flight->m_cmd_buffer);
	VkSemaphoreSubmitInfo render_semaphore_submit_info = VkUtils::semaphore_submit_info(m_current_frame_in_flight->m_render_semaphore, VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT);
	VkSemaphoreSubmitInfo swapchain_semaphore_submit_info = VkUtils::semaphore_submit_info(m_current_frame_in_flight->m_swap_chain_semaphore, VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT);

	VkSubmitInfo2 submit_info = VkUtils::submit_info2(&cmd_submit_info, 1, 0, &swapchain_semaphore_submit_info, &render_semaphore_submit_info);
	THROW_IF_ERROR(vkQueueSubmit2(m_vk_context->m_graphics_queue, 1, &submit_info, m_current_frame_in_flight->m_fence));

	m_swapchain->present(m_vk_context->m_graphics_queue, &m_current_frame_in_flight->m_render_semaphore, 1);

}
