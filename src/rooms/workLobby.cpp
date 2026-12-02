#include "workLobby.h"

#include "bn_sprite_items_molly.h"
#include "bn_sprite_items_work_people.h"

#include "bn_regular_bg_items_bg_work_lobby.h"
#include "bn_regular_bg_items_bg_work_lobby_b.h"
#include "bn_regular_bg_items_bg_work_lobby_c.h"
#include "bn_regular_bg_items_bg_work_lobby_d.h"
#include "bn_regular_bg_items_bg_work_lobby_e.h"

namespace game{
WorkLobby::WorkLobby(Player& _player,DIRECTION entering_from,GlobalVariables& _global_var):
    Room(bn::regular_bg_items::bg_work_lobby.create_bg(8,48),bn::fixed_rect(0,1,240,118),_player,_global_var.getDayVariant(_global_var.currentDay())),
    global_var(_global_var){

    player.setMovementBox(bn::fixed_rect(11.5,0,237,160));

    switch (entering_from){
        case DIRECTION::LEFT:
            player.setPos(-106,28);
            break;
        case DIRECTION::RIGHT:
            player.setPos(106,28);
            break;
        default:
            player.setPos(0,0);
            break;
    }
    
    exits.push_back(RoomExit("work_hall",bn::fixed_rect(128,20,7,64),DIRECTION::LEFT,false));

    switch (global_var.currentDay()){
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
    
    #ifdef DEBUG_GAME
    Room::createExitsDebug();
    #endif
}

void WorkLobby::loadDay1(){
    npcs.push_back(NPC(bn::sprite_items::work_people.create_sprite(-48,25,0)));
    {
        DialogTrigger* dialog = new DialogTrigger(global_var,bn::fixed_rect(0,0,30,64),false);
        dialog->addDialog(Pair<int,int>(4,180));
        npcs.back().addDialog(dialog);
    }
    npcs.push_back(NPC(bn::sprite_items::work_people.create_sprite(-24,17,1)));
    npcs.push_back(NPC(bn::sprite_items::work_people.create_sprite(-3,17,2)));
    npcs.push_back(NPC(bn::sprite_items::work_people.create_sprite(20,18,3)));
    npcs.push_back(NPC(bn::sprite_items::work_people.create_sprite(43,19,4)));
    npcs.push_back(NPC(bn::sprite_items::work_people.create_sprite(65,20,5)));
    npcs.push_back(NPC(bn::sprite_items::work_people.create_sprite(88,20,6)));
    npcs.push_back(NPC(bn::sprite_items::work_people.create_sprite(111,20,7)));
}

void WorkLobby::loadDay2(){
    bg = bn::regular_bg_items::bg_work_lobby_b.create_bg(8,48);
    bg->set_palette(bn::regular_bg_items::bg_work_lobby_b.palette_item());

    npcs.push_back(NPC(bn::sprite_items::work_people.create_sprite(-8,15,0)));
    {
        DialogTrigger* dialog = new DialogTrigger(global_var,bn::fixed_rect(0,0,30,64),false);
        dialog->addDialog(Pair<int,int>(11,150));
        dialog->addDialog(Pair<int,int>(12,120));
        npcs.back().addDialog(dialog);
    }
}

void WorkLobby::loadDay3(){
    bg->set_item(bn::regular_bg_items::bg_work_lobby_c);

    if(!global_var.roofCheckedDay3()){
        npcs.push_back(NPC(bn::sprite_items::work_people.create_sprite(-9,12,5)));
        npcs[0].getPalette().set_color(12,bn::color(6,3,2)); //Change hair color
        npcs[0].getPalette().set_color(19,bn::color(0,0,0)); //Change shirt color
        DialogTrigger* dialog = new DialogTrigger(global_var,bn::fixed_rect(0,0,30,64),false,false);
        dialog->addDialog(Pair<int,int>(25,210));
        npcs[0].addDialog(dialog);

    }else{
        exits.push_back(RoomExit("house_molly",bn::fixed_rect(-110,20,30,64),DIRECTION::LEFT,true));
        exits.back().info = "Go home";
    }
}

void WorkLobby::loadDay4(){
    bg->set_item(bn::regular_bg_items::bg_work_lobby_c);
}

void WorkLobby::loadDay5(){
    bg->set_item(bn::regular_bg_items::bg_work_lobby_d);
}

void WorkLobby::loadDay6(){
    bg->set_item(bn::regular_bg_items::bg_work_lobby_e);

    switch(Room::variant){
    case 6:
    case 14: // F,N variant
        player.setHflip(true);
        npcs.push_back(bn::sprite_items::molly.create_sprite(-76,31,2));
        break;
    case 2:
    case 3:
    case 4:
    case 5:
    case 7:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 15:
    default: // A,B,C,D,E,G,I,J,K,L,M,O variant
        player.carryMolly(true);
        player.setHflip(true);
        break;
    }
}

bn::optional<RoomExit> WorkLobby::update(){
    player.update();

    for(auto& npc : npcs){
        npc.lookAt(player.getPos(),true);
    }

    if(npcs.size() > 0) npcs[0].checkDialog(player.boundaries());

    if(global_var.currentDay() == 6){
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
            if(bn::keypad::left_pressed() || bn::keypad::right_pressed()) player.carryMolly(false);
            break;
        }
    }

    Room::update();
    Room::updateExitsInfo();

    auto exit = checkExits();
    if(global_var.currentDay() == 3 && global_var.roofCheckedDay3() && exit && exit->name == bn::string<15>("work_hall"))
        global_var.setRoofCheckedDay3(false);
    return exit;
}
}