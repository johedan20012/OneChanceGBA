#ifndef JOHNMOLLYSITPARK_H
#define JOHNMOLLYSITPARK_H

#include "bn_sprite_ptr.h"
#include "bn_sprite_palette_ptr.h"

#include "timer.h"
#include "animationFromData.h"

namespace game{
class JohnMollySitPark : public AnimationFromData<ROMDataAccess,13,3>{
private:
    bn::sprite_ptr john_spr;
    bn::sprite_ptr john_eyes;
    bn::sprite_palette_ptr john_eyes_pal;

    bn::sprite_ptr molly[2];
    bn::sprite_palette_ptr molly_pal;

public:
    JohnMollySitPark(bn::fixed_point init_pos);
    ~JohnMollySitPark() = default;

    void update() override;

    bool isFinished() override;
};
}
#endif