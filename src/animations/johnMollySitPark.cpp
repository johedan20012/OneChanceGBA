#include "johnMollySitPark.h"

#include "bn_sprite_items_molly.h"
#include "bn_sprite_items_john_eyes.h"
#include "bn_sprite_items_molly_small.h"
#include "bn_sprite_items_character_day6.h"

#include "johnMollyPark_animation_bin.h"

namespace game{
JohnMollySitPark::JohnMollySitPark(bn::fixed_point init_pos):
AnimationFromData(johnMollyPark_animation_bin,johnMollyPark_animation_bin_size),
john_spr(bn::sprite_items::character_day6.create_sprite(init_pos)),
john_eyes(bn::sprite_items::john_eyes.create_sprite(init_pos)),
john_eyes_pal(john_eyes.palette()),
molly{bn::sprite_items::molly_small.create_sprite(init_pos),
      bn::sprite_items::molly_small.create_sprite(init_pos,1)},
molly_pal(molly[0].palette()){

    john_spr.set_bg_priority(2);
    john_spr.set_z_order(1);
    john_spr.set_horizontal_flip(true);

    john_eyes.set_bg_priority(2);
    john_eyes.set_z_order(-2);
    john_eyes.set_rotation_angle(270);
    john_eyes.set_horizontal_flip(true);
    john_eyes_pal.set_color(1,bn::color{25,22,18});
    john_eyes_pal.set_color(2,bn::color(0));
    john_eyes_pal.set_color(3,bn::color(0));
    john_eyes_pal.set_color(4,bn::color(0));
    john_eyes.set_visible(false);

    molly[0].set_bg_priority(2);
    molly[0].set_z_order(2);
    molly[0].set_horizontal_flip(true);
    molly[1].set_bg_priority(2);
    molly[1].set_z_order(-15);
    molly[1].set_horizontal_flip(true);
    auto molly_pale = molly[0].palette();
    molly_pale.set_color(2,bn::color{25,22,18});
    molly_pale = molly[1].palette();
    molly_pale.set_color(2,bn::color{25,22,18});

    AnimationFromData::add_object(john_spr);
    AnimationFromData::add_object(molly[0]);
    AnimationFromData::add_object(molly[1]);
}

void JohnMollySitPark::update(){
    switch (AnimationFromData::frame){
    case 34:
        john_spr.set_tiles(bn::sprite_items::character_day6.tiles_item(),1);
        break;
    case 77:
        molly[0].set_item(bn::sprite_items::molly,1);
        molly[0].set_horizontal_flip(true);
        molly_pal = molly[0].palette();
        molly_pal.set_color(9,bn::color{0});
        molly[1].set_visible(false);
        break;
    case 279:
        molly_pal.set_color(9,bn::color{25,22,18});
        john_eyes.set_visible(true);
        john_eyes.set_position(john_spr.position() + bn::fixed_point{-4,-21});
        break;
    default:
        break;
    }

    if(AnimationFromData::frame >= 713 && AnimationFromData::frame <= 820 && (AnimationFromData::frame - 713)%33 == 0){
        john_eyes.set_visible(true);
        int indx = ((AnimationFromData::frame - 713)/33) +1;
        BN_ASSERT(indx >= 1 && indx <= 4, "Invalid indx for John eyes palette", indx);
        john_eyes_pal.set_color(indx,bn::color{25,22,18});
    }

    if(!AnimationFromData::isFinished()) AnimationFromData::update();
    else AnimationFromData::frame++;
}

bool JohnMollySitPark::isFinished(){
    return AnimationFromData::frame >= 830;
}
}