#include "Guardian.h"

namespace RoguelikeGame
{
    EnemySettings Guardian::defaultSettings()
    {
        return {"Guardian", "txtr_enemy", 64, 10.f, 50.f, 100.f, "s_swordHit_2", 50.f, 0.5f, 1.f, false};
    }

    Guardian::Guardian(const CustomEngine::Vector2Df &position, std::shared_ptr<MazeNavigation> navigation,
                       const EnemySettings &settings)
        : Enemy(position, navigation, settings)
    {
    }
} // namespace RoguelikeGame
