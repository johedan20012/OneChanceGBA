#include "HouseBedroom1.h"

#include "bn_sprite_items_penny.h"
#include "bn_sprite_items_molly.h"
#include "bn_sprite_items_lab_coat.h"
#include "bn_sprite_items_character.h"

#include "bn_regular_bg_items_bg_house_1.h"
#include "bn_regular_bg_items_bg_house_1b.h"
#include "bn_regular_bg_items_bg_house_1c.h"
#include "bn_regular_bg_items_bg_house_1d.h"
#include "bn_regular_bg_items_bg_house_1e.h"
#include "bn_regular_bg_items_bg_house_1f.h"
#include "bn_regular_bg_items_bg_house_1g.h"
#include "bn_regular_bg_items_bg_house_1h.h"
#include "bn_regular_bg_items_bg_house_1i.h"
#include "bn_regular_bg_items_bg_graveyard.h"

namespace game{

HouseBedroom1::HouseBedroom1(Player& _player,DIRECTION entering_from,GlobalVariables& _global_var):
    Room(bn::regular_bg_items::bg_house_1.create_bg(8,48),bn::fixed_rect(0,0,240,131),_player,_global_var.getDayVariant(_global_var.currentDay())),
    global_var(_global_var),
    player_reflexion(bn::sprite_items::character.create_sprite(0,0)),
    white_lab_coat(bn::sprite_items::lab_coat.create_sprite(0,0)){

    player_reflexion.set_bg_priority(3);
    bg->set_priority(2);

    white_lab_coat.set_bg_priority(2);
    white_lab_coat.set_z_order(2);

    player.setMovementBox(bn::fixed_rect(14.5,0,231,160));
    player.resetAnim();
    player.setHflip(true);

    switch(entering_from){
        case DIRECTION::RIGHT:
            player.setPos(108,29);
            break;
        default:
            player.setPos(-88,29);
            break;
    }

    exits.push_back(RoomExit(
        "house_hall",bn::fixed_rect(120,26,4,64),DIRECTION::LEFT,false));

    global_var.getDialogManager().resetBg();
    global_var.getDialogManager().resetBottomText();
    switch(global_var.currentDay()){
        case 2:
            loadDay2();
            break;
        case 3:
            loadDay3();
            break;
        case 4:
            loadDay4();
            break;
        case 5:
            loadDay5();
            break;
        case 6:
            loadDay6();
            break;
        default:
            loadDay1();
            break;
    }
}

void HouseBedroom1::loadDay1(){
    white_lab_coat.set_position(bn::fixed_point(82,11));
}

void HouseBedroom1::loadDay2(){
    white_lab_coat.set_rotation_angle(90);
    white_lab_coat.set_position(bn::fixed_point(23,48));
}

void HouseBedroom1::loadDay3(){
    bg->set_item(bn::regular_bg_items::bg_house_1b);

    white_lab_coat.set_rotation_angle(90);
    white_lab_coat.set_position(bn::fixed_point(23,48));

    white_lab_coat2 = bn::sprite_items::lab_coat.create_sprite(75,60);
    white_lab_coat2->set_rotation_angle(90);
    white_lab_coat2->set_bg_priority(2);
    white_lab_coat2->set_z_order(2);
    
    penny = bn::sprite_items::penny.create_sprite(-24,32);
    DialogTrigger* dialog = new DialogTrigger(global_var,bn::fixed_rect(0,0,40,64),false,false);
    dialog->addDialog(Pair<int,int>(21,120));
    dialog->addDialog(Pair<int,int>(22,120));
    penny->addDialog(dialog);
    penny->setVisibility(false);
}

void HouseBedroom1::loadDay4(){
    if(Room::variant == 2){ // B variant
        if(global_var.dayChoice(4) == CHOICE::SKIP_WORK ||
           global_var.dayChoice(4) == CHOICE::WORK){
            bg->set_item(bn::regular_bg_items::bg_house_1d);
            white_lab_coat.set_visible(false);
            player_reflexion.set_palette(player.getPalettePtr());
        }else{
            bg->set_item(bn::regular_bg_items::bg_house_1e);

            white_lab_coat.set_rotation_angle(90);
            white_lab_coat.set_position(bn::fixed_point(23,48));

            white_lab_coat2 = bn::sprite_items::lab_coat.create_sprite(75,60);
            white_lab_coat2->set_rotation_angle(90);
            white_lab_coat2->set_bg_priority(2);
            white_lab_coat2->set_z_order(2);
        }
        return;
    }
    // A variant
    if(global_var.dayChoice(4) == CHOICE::SKIP_WORK){
        bg->set_item(bn::regular_bg_items::bg_house_1d);

        white_lab_coat.set_visible(false);

        penny = bn::sprite_items::penny.create_sprite(-17,26,0);
        DialogTrigger* dialog = new DialogTrigger(global_var,bn::fixed_rect(0,0,60,64),false,false);
        dialog->addDialog(Pair<int,int>(34,136));
        dialog->addDialog(Pair<int,int>(35,186));
        dialog->addDialog(Pair<int,int>(36,292));
        dialog->addDialog(Pair<int,int>(37,168));
        penny->addDialog(dialog);
        penny->setHorizontalFlip(true);
        penny->getPalette().set_colors(penny_dark_pal);

        player_reflexion.set_palette(player.getPalettePtr());
    }else{
        bg->set_item(bn::regular_bg_items::bg_house_1c);

        white_lab_coat.set_rotation_angle(90);
        white_lab_coat.set_position(bn::fixed_point(23,48));

        white_lab_coat2 = bn::sprite_items::lab_coat.create_sprite(75,60);
        white_lab_coat2->set_rotation_angle(90);
        white_lab_coat2->set_bg_priority(2);
        white_lab_coat2->set_z_order(2);
        
        penny = bn::sprite_items::penny.create_sprite(26,25,1);
        DialogTrigger* dialog = new DialogTrigger(global_var,bn::fixed_rect(-14,0,31,64),false,false);
        dialog->addDialog(Pair<int,int>(31,148));
        dialog->addDialog(Pair<int,int>(32,208));
        dialog->addDialog(Pair<int,int>(33,340));
        penny->addDialog(dialog);
    }
}

void HouseBedroom1::loadDay5(){
    if(global_var.dayChoice(global_var.currentDay()) == CHOICE::DEFEND){
        bg->set_item(bn::regular_bg_items::bg_house_1g);

        white_lab_coat.set_visible(false);

        player.setPos(108,29);

        timer = bn::make_unique<Timer>();

        exits.clear();
    }else{
        switch(Room::variant){
            case 2: // B variant
                bg->set_item(bn::regular_bg_items::bg_house_1h);
                break;
            case 5:
            case 6:
            case 11: 
            case 12: // E,F,K,L variant
                bg->set_item(bn::regular_bg_items::bg_house_1h);
                {
                molly = bn::sprite_items::molly.create_sprite(104,39);
                molly->setHorizontalFlip(true);
                DialogTrigger* dialog = new DialogTrigger(global_var,bn::fixed_rect(0,0,40,64),false,false);
                dialog->addDialog(Pair<int,int>(46,78));
                molly->addDialog(dialog);
                }
                break;
            case 3:
            case 4:
            default: // A,C,D variant
                bg->set_item(bn::regular_bg_items::bg_house_1f);
                break;
        }

        white_lab_coat.set_rotation_angle(90);
        white_lab_coat.set_position(bn::fixed_point(23,48));

        white_lab_coat2 = bn::sprite_items::lab_coat.create_sprite(75,60);
        white_lab_coat2->set_rotation_angle(90);
        white_lab_coat2->set_bg_priority(2);
        white_lab_coat2->set_z_order(2);
    }
}

void HouseBedroom1::loadDay6(){
    player.getSick();
    player_reflexion.set_palette(player.getPalettePtr());

    switch (Room::variant){
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    default: // A,B,C,D,E,F,G,I,J,K,L,M,N,O variant
        bg->set_item(bn::regular_bg_items::bg_house_1i);
        break;
    }

    white_lab_coat.set_rotation_angle(90);
    white_lab_coat.set_position(bn::fixed_point(23,48));

    white_lab_coat2 = bn::sprite_items::lab_coat.create_sprite(75,60);
    white_lab_coat2->set_rotation_angle(90);
    white_lab_coat2->set_bg_priority(2);
    white_lab_coat2->set_z_order(2);
}

bn::optional<RoomExit> HouseBedroom1::updateDay5(){
    if(global_var.dayChoice(global_var.currentDay()) != CHOICE::DEFEND){
        if(Room::variant == 5 || Room::variant == 11 ||
           Room::variant == 6 || Room::variant == 12){ // E,F,K,L variant
            molly->checkDialog(player.boundaries());
            player.update(global_var.getDialogManager().hasADialogSequence());
            if(molly->dialogTriggered() && !global_var.getDialogManager().hasADialogSequence()){
                molly->setVisibility(false);
                player.carryMolly(true);
            }
        }else player.update();
        return checkExits();
    }

    switch (state){
    case 0:
        if(timer && timer->elapsedFrames() >= 120){
            bn::bg_palettes::set_fade(bn::color(0,0,0),0.0);
            bn::sprite_palettes::set_fade(bn::color(0,0,0),0.0);
            bg_fade_to_black = bn::bg_palettes_fade_to_action(180,1);
            spr_fade_to_black = bn::sprite_palettes_fade_to_action(180,1);
            timer.reset();
        }

        if(bg_fade_to_black.has_value()){ 
            if(bg_fade_to_black->done() || spr_fade_to_black->done()){
                state = 1;
                bn::bg_palettes::set_fade(bn::color(0,0,0),0.0);
                bn::sprite_palettes::set_fade(bn::color(0,0,0),0.0);
                bg->set_item(bn::regular_bg_items::bg_graveyard);
                bn::rect_window::internal().set_boundaries(bn::fixed_rect(0,-9,240,142));
                player.setVisible(false);
                player.setPos(200,200);
                timer = bn::make_unique<Timer>();
                break;
            }
            bg_fade_to_black->update();
            spr_fade_to_black->update();
        }
        break;
    case 1:
        if(timer && timer->elapsedFrames() >= 432){
            state = 2;
            timer.reset();
            timer = bn::make_unique<Timer>();
            bg->set_visible(false);
            bg_paper->set_visible(false);
        }
        break;
    case 2:
        if(timer && timer->elapsedFrames() >= 40){
            player.setVisible(true);
            player.useNightColors(false);
            return RoomExit("day_change",DIRECTION::LEFT);
        }
        break;
    default:
        player.setVisible(true);
        player.useNightColors(false);
        return RoomExit("day_change",DIRECTION::LEFT);
    }

    return bn::nullopt;
}

bn::optional<RoomExit> HouseBedroom1::update(){
    player_reflexion.set_position(player.getPos() + bn::fixed_point(13,-10));
    player_reflexion.set_tiles(player.getTilesItem());
    player_reflexion.set_horizontal_flip(player.getHorizontalFlip());

    if(penny){
        penny->checkDialog(player.boundaries());
        penny->lookAt(player.getPos(),true);
    }

    Room::update();

    if(global_var.currentDay() == 4){
        if(global_var.dayChoice(global_var.currentDay()) == CHOICE::SKIP_WORK){
            if(global_var.getDialogManager().hasADialogSequence()) day4ADialogStarted = true;
            player.update(day4ADialogStarted);

            if(day4ADialogStarted && !global_var.getDialogManager().hasADialogSequence() && !bg_fade_to_black){
                bn::bg_palettes::set_fade(bn::color(0,0,0),0.0);
                bn::sprite_palettes::set_fade(bn::color(0,0,0),0.0);
                bg_fade_to_black = bn::bg_palettes_fade_to_action(132,1);
                spr_fade_to_black = bn::sprite_palettes_fade_to_action(132,1);
            }

            if(bg_fade_to_black.has_value()){ 
                if(bg_fade_to_black->done() || spr_fade_to_black->done()){
                    bn::bg_palettes::set_fade(bn::color(0,0,0),0.0);
                    bn::sprite_palettes::set_fade(bn::color(0,0,0),0.0);
                    player.useNightColors(false);
                    return RoomExit("day_change",DIRECTION::LEFT);
                }
                bg_fade_to_black->update();
                spr_fade_to_black->update();
            }
        }else{
            player.update(global_var.currentDay() == 4 && global_var.getDialogManager().hasADialogSequence());
        }

    }else if(global_var.currentDay() == 5){
        return updateDay5();
    }else player.update(); 

    #ifdef DEBUG_GAME
    if(mov) mov->update();
    #endif

    return checkExits();
}

}