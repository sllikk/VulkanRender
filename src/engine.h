
#include "resources.h"
#include "timer.h"

class Window;
class RenderManager;

class Engine {

	std::unique_ptr<Window> m_window = nullptr;
	std::unique_ptr<Timer> m_timer = nullptr;
	std::unique_ptr<RenderManager> m_render_manager = nullptr;
	

public:
	
	Engine(const Engine& other) = delete;
	Engine& operator=(const Engine& other) = delete;

	Engine(const Engine&& other) = delete;
	Engine&& operator=(const Engine&& other) = delete;

	explicit Engine();
	~Engine();

	void init();
	void update();
	void shutdown();


};






