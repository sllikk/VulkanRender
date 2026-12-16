#include "device.h"
#include "swapchain.h"

class Window;
class VulkanContext;
class Swap_chain;
class FrameInFlight;
class Timer;


class RenderItem {
	
	


};


class RenderManager {

	std::unique_ptr<VulkanContext> m_vk_context = nullptr;
	std::unique_ptr<Swap_chain> m_swapchain = nullptr;
	std::array<std::unique_ptr<FrameInFlight>, FRAME_IN_FLIGHTS> m_frames_in_flight{};

	Window* m_window = nullptr;
	Timer* m_timer = nullptr;
	FrameInFlight* m_current_frame_in_flight = nullptr;

	uint32_t m_frame_count = 0;

	

public:
	
 	RenderManager(Window* window, Timer* timer);
	~RenderManager();

	void init();
	void update();
	void destroy();
	
protected: 

	void render();

};