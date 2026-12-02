#include "houseHall.h"

#include "bn_sprite_items_penny.h"
#include "bn_sprite_items_molly.h"
#include "bn_sprite_items_teddy.h"

#include "bn_regular_bg_items_bg_house_2.h"
#include "bn_regular_bg_items_bg_house_2b.h"
#include "bn_regular_bg_items_bg_house_2c.h"
#include "bn_regular_bg_items_bg_house_2d.h"
#include "bn_regular_bg_items_bg_house_2e.h"
#include "bn_regular_bg_items_bg_house_2f.h"
#include "bn_regular_bg_items_bg_house_2g.h"
#include "bn_regular_bg_items_bg_house_2h.h"
#include "bn_regular_bg_items_bg_house_2i.h"
#include "bn_regular_bg_items_bg_house_2j.h"

namespace game{

HouseHall::HouseHall(Player& _player,DIRECTION entering_from,GlobalVariables& _global_var):
    Room(bn::regular_bg_items::bg_house_2.create_bg(8,48),bn::fixed_rect(0,9,239,113),_player,_global_var.getDayVariant(_global_var.currentDay())),
    global_var(_global_var),npc(bn::sprite_items::penny.create_sprite(54,23)){

    player.setMovementBox(bn::fixed_rect(-10.5,0,239,160));

    switch(entering_from){
    case DIRECTION::LEFT:
        player.setPos(-108,29);
        break;
    case DIRECTION::DOOR1:
        player.setPos(-92,29);
        break;
    case DIRECTION::DOOR2:
        player.setPos(-8,29);
        break;
    case DIRECTION::RIGHT:
        player.setPos(106,29);
        break;
    default:
        player.setPos(0,29);
        break;
    }
    
    exits.push_back(RoomExit("house_bedroom",bn::fixed_rect(-120,26,4,64),DIRECTION::RIGHT,false));
    exits.push_back(RoomExit("house_molly",bn::fixed_rect(-84,26,20,64),DIRECTION::RIGHT,true)); 
    exits[1].info = "Molly's Room";
    exits.push_back(RoomExit("house_bath",bn::fixed_rect(-16,26,20,64),DIRECTION::RIGHT,true));
    exits[2].info = "Bathroom";
    exits.push_back(RoomExit("house_entrance",bn::fixed_rect(100,26,25,64),DIRECTION::LEFT,true));
    exits[3].info = "Outside";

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
            loadDay1(entering_from);
            break;
    }

    #ifdef DEBUG_GAME
    createExitsDebug();
    #endif
}

void HouseHall::loadDay1(DIRECTION entering_from){
    if(entering_from == DIRECTION::LEFT) global_var.getDialogManager().setBottomText(0,120);

    {
    DialogTrigger* penny_dialog = new DialogTrigger(global_var,bn::fixed_rect(0,0,30,64),false);
    penny_dialog->addDialog({1,90});
    npc->addDialog(penny_dialog);
    }
}

void HouseHall::loadDay2(){
    npc->setVisibility(false);
}

void HouseHall::loadDay3(){
    npc = bn::sprite_items::molly.create_sprite(-55,41);
    prop = bn::sprite_items::teddy.create_sprite(-44,44);

    DialogTrigger* molly_dialog = new DialogTrigger(global_var,bn::fixed_rect(0,0,30,64),false,false);
    molly_dialog->addDialog(Pair<int,int>(23,180));
    npc->addDialog(molly_dialog);
}

void HouseHall::loadDay4(){
    if(Room::variant == 2){ // B variant
        if(global_var.dayChoice(global_var.currentDay()) == CHOICE::SKIP_WORK ||
           global_var.dayChoice(global_var.currentDay()) == CHOICE::WORK){
            exits.pop_back(); // Delete exit "Go to Work"
            bg->set_item(bn::regular_bg_items::bg_house_2e);
        }else bg->set_item(bn::regular_bg_items::bg_house_2d);
    }else{ // A variant
        if(global_var.dayChoice(global_var.currentDay()) == CHOICE::SKIP_WORK){
            exits.pop_back(); // Delete exit "Go to Work"
            bg->set_item(bn::regular_bg_items::bg_house_2c);
        }else bg->set_item(bn::regular_bg_items::bg_house_2b);
    }
    npc->setVisibility(false);
}

void HouseHall::loadDay5(){
    if(global_var.dayChoice(5) == CHOICE::DEFEND){
        exits.pop_back(); // Delete exit "Go to Work"
        bg->set_item(bn::regular_bg_items::bg_house_2g); // Night
    
    }else{
        switch (Room::variant){
        case 5:
        case 6:
        case 11:
        case 12: // E,F,K,L variant
            bg->set_item(bn::regular_bg_items::bg_house_2h);
            break;
        default: // A,B,C,D variant
            bg->set_item(bn::regular_bg_items::bg_house_2f);
            break;
        }
    }

    npc->setVisibility(false);
}

void HouseHall::loadDay6(){
    npc.reset();

    switch(Room::variant){
    case 6:
    case 14: // F,N variant
        bg->set_item(bn::regular_bg_items::bg_house_2j);
        if(player.carryingMolly()) break;
        npc = bn::sprite_items::molly.create_sprite(-42,41,1);
        npc->setHorizontalFlip(true);
        npc->setVisibility(true);
        {
            DialogTrigger* dialog = new DialogTrigger(global_var,bn::fixed_rect(0,0,50,64),false);
            npc->addDialog(dialog);
        }
        break;
    case 5:
    case 7:
    case 13:
    case 15: // E,G,M,O variant
        bg->set_item(bn::regular_bg_items::bg_house_2j);
        break;
    case 2:
    case 3:
    case 4:
    case 9:
    case 10:
    case 11:
    case 12:
    default: // A,B,C,D,I,J,K,L variant
        bg->set_item(bn::regular_bg_items::bg_house_2i);
        break;
    }
}

bn::optional<RoomExit> HouseHall::update(){
    player.update();

    if(global_var.currentDay() <= 2 && npc) npc->lookAt(player.getPos(),true);
    if(npc) npc->checkDialog(player.boundaries());
    if(global_var.currentDay() == 6 && npc && npc->dialogTriggered()){
        npc.reset();
        player.carryMolly(true);
    }

    Room::updateExitsInfo();
    Room::update();

    return checkExits();
}
}
