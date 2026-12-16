
#include "device.h"
#include "resources.h"



void engine_resource::RefCounted::increase()
{
	++m_ref_count;
}

void engine_resource::RefCounted::dicrease()
{
	--m_ref_count;
}


engine_resource::Resource::Resource(const std::string& name)
{

}

engine_resource::Resource::~Resource()
{

}

