#include "Creeper.h"

namespace RoguelikeGame
{
    EnemySettings Creeper::defaultSettings()
    {
        return {"Creeper", "txtr_wisp", 64, 10.f, 100.f, 100.f, "s_explosion", 50.f, 1.5f, std::nullopt, true, 160.f};
    }

    Creeper::Creeper(const CustomEngine::Vector2Df &position, std::shared_ptr<MazeNavigation> navigation,
                     const EnemySettings &settings)
        : Enemy(position, navigation, settings)
    {
    }
} // namespace RoguelikeGame
