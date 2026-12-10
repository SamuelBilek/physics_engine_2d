#pragma once
namespace Constants
{
inline constexpr int FPS{60};
inline constexpr int MILISECS_PER_FRAME{1000 / FPS};

inline constexpr int PIXELS_PER_METER{50};
} // namespace Constants

namespace Color
{
inline constexpr Uint32 SKY_BLUE{0xFF82C8E5};
inline constexpr Uint32 STONE_GRAY{0xFF737373};
inline constexpr Uint32 DARK_GRAY{0xFF424242};
inline constexpr Uint32 DEBUG_GREEN{0xFF00FF00};
} // namespace Color