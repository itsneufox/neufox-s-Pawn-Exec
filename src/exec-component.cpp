#include "exec-component.hpp"

#include "exec-native.hpp"
#include "version.hpp"

StringView ExecComponent::componentName() const
{
	return "samp-exec-plugin";
}

SemanticVersion ExecComponent::componentVersion() const
{
	return SemanticVersion(EXEC_VERSION_MAJOR, EXEC_VERSION_MINOR, EXEC_VERSION_PATCH);
}

void ExecComponent::onLoad(ICore*)
{
}

void ExecComponent::onInit(IComponentList* components)
{
	if (components == nullptr)
	{
		return;
	}

	pawn_ = components->queryComponent<IPawnComponent>();
	ExecNative::setOpenMpPawnComponent(pawn_);
	if (pawn_ != nullptr)
	{
		pawn_->getEventDispatcher().addEventHandler(this);
	}
}

void ExecComponent::onFree(IComponent* component)
{
	if (component == pawn_)
	{
		ExecNative::setOpenMpPawnComponent(nullptr);
		pawn_ = nullptr;
	}
}

void ExecComponent::free()
{
	ExecNative::setOpenMpPawnComponent(nullptr);
	instance_ = nullptr;
	delete this;
}

void ExecComponent::reset()
{
}

void ExecComponent::onAmxLoad(IPawnScript& script)
{
	script.Register(exec_natives, 1);
}

void ExecComponent::onAmxUnload(IPawnScript&)
{
}

ExecComponent* ExecComponent::getInstance()
{
	if (instance_ == nullptr)
	{
		instance_ = new ExecComponent();
	}
	return instance_;
}

ExecComponent::~ExecComponent()
{
	ExecNative::setOpenMpPawnComponent(nullptr);
	if (pawn_ != nullptr)
	{
		pawn_->getEventDispatcher().removeEventHandler(this);
	}
}

COMPONENT_ENTRY_POINT()
{
	return ExecComponent::getInstance();
}
