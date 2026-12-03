#include "johnFindsCure.h"

#include "bn_sprite_items_molly.h"
#include "bn_sprite_items_character_end6.h"

#include "bn_regular_bg_items_bg_work_lab_c.h"
#include "bn_regular_bg_items_bg_work_lobby_e.h"
#include "bn_regular_bg_items_bg_park_2e.h"

namespace game{
JohnFindsCure::JohnFindsCure():
john(bn::sprite_items::character_end6.create_sprite(33,30)),molly(bn::sprite_items::molly.create_sprite(-76,31,2)){
    john.set_visible(false);
    molly.set_visible(false);
    molly.set_z_order(5);
}

void JohnFindsCure::update(){
    if(frame <= 1300 )++frame;
    else return;

    switch (frame){
    case 45:
        bg = bn::regular_bg_items::bg_work_lab_c.create_bg(8,48);
        john.set_visible(true);
        break;
    case 105:
        john.set_tiles(bn::sprite_items::character_end6.tiles_item(),1);
        break;
    case 111:
        john.set_tiles(bn::sprite_items::character_end6.tiles_item(),2);
        break;
    case 237:
        john.set_tiles(bn::sprite_items::character_end6.tiles_item(),3);
        break;
    case 347:
        john.set_tiles(bn::sprite_items::character_end6.tiles_item(),0);
        break;
    case 420:
        john.set_position(175,17);
        bg->set_item(bn::regular_bg_items::bg_work_lobby_e);
        molly.set_visible(true);
        john.set_tiles(bn::sprite_items::character_end6.tiles_item(),4);
        break;
    case 911:
        john.set_visible(false);
        molly.set_visible(false);
        bg->set_item(bn::regular_bg_items::bg_park_2e);
        bg->set_visible(false);
        break;
    case 990:
        bn::bg_palettes::set_fade(bn::color(0,0,0),1);
        bg->set_visible(true);
        bg_fade_to_black = bn::bg_palettes_fade_to_action(250,0);
        break;
    default:
        break;
    }

    if(frame >= 420 && frame <= 796){
        john.set_x(john.x()-bn::fixed(0.63));
        if((frame-420)%24 == 0) john.set_tiles(bn::sprite_items::character_end6.tiles_item(),5);
        else if((frame-420)%24 == 12) john.set_tiles(bn::sprite_items::character_end6.tiles_item(),4);
    }

    if(frame >= 990 && bg_fade_to_black.has_value()){
        if(!bg_fade_to_black->done()) bg_fade_to_black->update();
    }
}

bool JohnFindsCure::isFinished(){
    return false;
}
}