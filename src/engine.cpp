#include "engine.h"
#include "render_manager.h"
#include "window.h"

using namespace engine_resource;

Engine::Engine()
{
	m_window = std::make_unique<Window>(1200, 764);
	m_timer = std::make_unique<Timer>();
	m_render_manager = std::make_unique<RenderManager>(m_window.get(), m_timer.get());
	
}

Engine::~Engine()
{
	

}


void Engine::init()
{
	

	m_render_manager->init();
}


void Engine::update()
{
	while (!m_window->is_closed()) {
		
		m_window->update();
		m_timer->update();
		m_render_manager->update();
	}
}


void Engine::shutdown()
{

}



int main() {

	Engine* engine = new Engine();
	engine->init();
	engine->update();
	engine->shutdown();
	delete engine;


}

