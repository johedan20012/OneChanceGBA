#ifndef JOHNFINDSCURE_H
#define JOHNFINDSCURE_H

#include "bn_sprite_ptr.h"

#include "bn_regular_bg_ptr.h"
#include "bn_bg_palettes_actions.h"

#include "bn_optional.h"

#include "animation.h"

namespace game{
class JohnFindsCure : public Animation{
private:
    bn::optional<bn::regular_bg_ptr> bg;
    bn::sprite_ptr john;
    bn::sprite_ptr molly;

    bn::optional<bn::bg_palettes_fade_to_action> bg_fade_to_black;

    int frame;
public:
    JohnFindsCure();
    ~JohnFindsCure() = default;

    void update();

    bool isFinished();
};
}
#endif