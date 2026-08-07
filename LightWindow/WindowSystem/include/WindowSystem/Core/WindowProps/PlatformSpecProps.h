#pragma once

namespace WindowSystem {

	struct PlatformSpecProps {
		~PlatformSpecProps() = default;
	};

	struct WindowsSpecProps : public PlatformSpecProps {
		
		void OwnDC(bool f);
	};

} // ::WindowSystem