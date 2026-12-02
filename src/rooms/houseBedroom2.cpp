#include "houseBedroom2.h"

#include "bn_sprite_items_molly.h"
#include "bn_sprite_items_teddy.h"

#include "bn_regular_bg_items_bg_house_3.h"
#include "bn_regular_bg_items_bg_house_3_b.h"
#include "bn_regular_bg_items_bg_house_3_c.h"
#include "bn_regular_bg_items_bg_house_3_d.h"
#include "bn_regular_bg_items_bg_house_3_e.h"
#include "bn_regular_bg_items_bg_house_3_f.h"
#include "bn_regular_bg_items_bg_house_3_g.h"
#include "bn_regular_bg_items_bg_house_3_h.h"
#include "bn_regular_bg_items_bg_house_3_i.h"

#include "bn_log.h"

namespace game{

HouseBedroom2::HouseBedroom2(Player& _player,DIRECTION entering_from,GlobalVariables& _global_var):
    Room(bn::regular_bg_items::bg_house_3.create_bg(8,48),bn::fixed_rect(6,0,228,131),_player,_global_var.getDayVariant(_global_var.currentDay())),
    global_var(_global_var),
    molly(bn::sprite_items::molly.create_sprite(-77,39)),teddy_bear(bn::sprite_items::teddy.create_sprite(-24,43)){

    player.setMovementBox(bn::fixed_rect(22.5,0,215,160));

    switch(entering_from){
        case DIRECTION::RIGHT:
            player.setPos(108,29);
            break;
        default:
            player.setPos(0,29);
            break;
    }

    exits.push_back(RoomExit("house_hall",bn::fixed_rect(120,26,4,64),DIRECTION::DOOR1,false));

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

void HouseBedroom2::loadDay1(){
    molly.set_position(bn::fixed_point(-77,39));
    teddy_bear.set_position(bn::fixed_point(-24,43));

    {
    DialogTrigger* molly_dialog = new DialogTrigger(global_var,bn::fixed_rect(0,0,40,60),true,true);
    molly_dialog->addDialog(Pair<int,int>(2,120));  
    molly.addDialog(molly_dialog);
    }
}

void HouseBedroom2::loadDay2(){
    molly.set_position(bn::fixed_point(-27,39));
    teddy_bear.set_position(bn::fixed_point(-15,43));

    {
    DialogTrigger* molly_dialog = new DialogTrigger(global_var,bn::fixed_rect(0,0,40,60),false,false);
    molly_dialog->addDialog(Pair<int,int>(8,192));  
    molly.addDialog(molly_dialog);
    }
}

void HouseBedroom2::loadDay3(){
    molly.setVisibility(false);
    teddy_bear.set_visible(false);

    if(global_var.roofCheckedDay3()){
        showing_go_home_option = true;
        global_var.getDialogManager().resetBg();
        global_var.getDialogManager().resetBottomText();
        global_var.setDayChoice(global_var.currentDay(),CHOICE::GO_HOME);
        bg->set_item(bn::regular_bg_items::bg_house_3_b);
        bg->set_visible(false);
        bg_paper->set_visible(false);
        player.setVisible(false);
        timer = bn::make_unique<Timer>();
    }
}

void HouseBedroom2::loadDay4(){
    molly.setVisibility(false);
    teddy_bear.set_visible(false);

    if(global_var.dayChoice(4) == CHOICE::SKIP_WORK){
        bg->set_item(bn::regular_bg_items::bg_house_3_d);
    }else if(global_var.dayChoice(4) == CHOICE::GO_HOME){
        showing_go_home_option = true;
        global_var.getDialogManager().resetBg();
        global_var.getDialogManager().resetBottomText();
        bg->set_item(bn::regular_bg_items::bg_house_3_b);
        bg->set_visible(false);
        bg_paper->set_visible(false);
        player.setVisible(false);
        timer = bn::make_unique<Timer>();
    }else{
        if(Room::variant == 2){ //B variant
            if(global_var.dayChoice(4) == CHOICE::WORK) bg->set_item(bn::regular_bg_items::bg_house_3_d);
            else bg->set_item(bn::regular_bg_items::bg_house_3_e);
        }else{
            bg->set_item(bn::regular_bg_items::bg_house_3_c);
        }
    }
}

void HouseBedroom2::loadDay5(){
    molly.setVisibility(false);
    teddy_bear.set_visible(false);

    if(global_var.dayChoice(5) == CHOICE::DEFEND){
        bg->set_item(bn::regular_bg_items::bg_house_3_g); // Night
    }else{
        switch (Room::variant){
        case 2: // B variant
            bg->set_item(bn::regular_bg_items::bg_house_3_h);
            break;
        case 3:
        case 4:
        case 5:
        case 6:
        case 11:
        case 12:
        default: // A,C,D,E,K variant
            bg->set_item(bn::regular_bg_items::bg_house_3_f); 
            break;
        }
    }
}

void HouseBedroom2::loadDay6(){
    molly.setVisibility(false);
    teddy_bear.set_visible(false);

    switch(Room::variant){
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
        bg->set_item(bn::regular_bg_items::bg_house_3_i);
        break;
    }
}

bn::optional<RoomExit> HouseBedroom2::update(){
    player.update();

    molly.checkDialog(player.boundaries());

    Room::update();

    if(global_var.currentDay() == 3 || global_var.currentDay() == 4){
        return updateDay3_4A();
    }

    return checkExits();
}

bn::optional<RoomExit> HouseBedroom2::updateDay3_4A(){
    if(showing_go_home_option){
        if(timer && timer->elapsedFrames() == 92){
            bg->set_visible(true);
            bg_paper->set_visible(true);
        }

        if(timer && timer->elapsedFrames() >= 308){
            return RoomExit("day_change",DIRECTION::RIGHT);
        }

        return bn::nullopt;
    }

    return checkExits();
}

}