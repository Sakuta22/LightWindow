#pragma once
#include <memory>
#include "WindowProps.h"

namespace ws {

	class Window {
	public:
		virtual ~Window() = default;

		static std::unique_ptr<Window> Create(const WindowProps& props = {});

		virtual void PollEvents() = 0;

		//virtual int32_t GetWidth()  const = 0;
		//virtual int32_t GetHeight() const = 0;

		//virtual void SetTitle(const std::string& title) = 0;

		//virtual void* GetNativeHandle() const = 0;

		//virtual void ShouldClose() const = 0;
	};

} // namespace ws