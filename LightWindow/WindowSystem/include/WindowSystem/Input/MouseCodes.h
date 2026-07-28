#pragma once
#include <cstdint>

namespace WindowSystem {

namespace Input {

	using MouseCode = std::uint16_t;

	namespace Mouse {
	enum : MouseCode {
		Unknown		= 255, // -1
		None		= 0,

		Button0		= 1,
		Button1		= 2,
		Button2		= 3,
		Button3		= 4,
		Button4		= 5,
		Button5		= 6,
		Button6		= 7,
		Button7		= 8,

		Left		= Button0,
		Right		= Button1,
		Middle		= Button2,

		Back		= Button3,
		Forward		= Button4,

		Last		= Button7
	};
	} // ::Mouse

	const char* MouseCodeToString(MouseCode code);

} // ::Input

} // ::WindowSystem