/* Host adapter of retail shop data_0216cb60: text IDs, prices and unlock operations.
 * Assets are loaded locally from the ROM. No DS pointers are executed. */
enum ShopCondition { SC_BeatCampaign,SC_BeatHardCampaign,SC_BeatMoneySurvival,SC_BeatTimeSurvival,SC_BeatTurnSurvival,SC_CombatAdder,SC_CombatFlak,SC_CombatHawke,SC_CombatLash,SC_CombatLevel,SC_Gallery,SC_GalleryAw1,SC_GalleryAw2,SC_HardCampaign,SC_MapAw1,SC_MapAw2,SC_MapVersus,SC_MapWarRoom,SC_Oozium,SC_SmashedCrystal,SC_SmashedObelisk,SC_SoundRoom,SC_UnlockedCo };
enum ShopAction { SA_CoColor_Set,SA_GameFlag_Set,SA_Map_SetFlag,SA_Map_SetSingleFlag,SA_Unlock_Set };
typedef struct NativeShopItem { unsigned icon,text,price,condition,action,arg; } NativeShopItem;
static const NativeShopItem shop_catalog[]={
 {24,0xc00001bc,1,SC_MapAw1,SA_Map_SetSingleFlag,41},
 {24,0xc00001bd,1,SC_MapAw1,SA_Map_SetSingleFlag,42},
 {24,0xc00001be,1,SC_MapAw2,SA_Map_SetSingleFlag,43},
 {24,0xc00001bf,1,SC_MapAw2,SA_Map_SetSingleFlag,44},
 {20,0xc0000199,1,SC_GalleryAw1,SA_GameFlag_Set,64},
 {20,0xc000019a,1,SC_GalleryAw2,SA_GameFlag_Set,65},
 {20,0xc0000192,1000,SC_HardCampaign,SA_GameFlag_Set,32},
 {20,0xc0000195,1500,SC_CombatLevel,SA_GameFlag_Set,41},
 {20,0xc0000193,2000,SC_SoundRoom,SA_GameFlag_Set,38},
 {20,0xc0000194,2000,SC_Gallery,SA_GameFlag_Set,37},
 {20,0xc0000196,1000,SC_BeatTimeSurvival,SA_GameFlag_Set,47},
 {20,0xc0000197,1000,SC_BeatTurnSurvival,SA_GameFlag_Set,48},
 {20,0xc0000198,1000,SC_BeatMoneySurvival,SA_GameFlag_Set,49},
 {20,0xc0000019,1000,SC_Oozium,SA_GameFlag_Set,43},
 {25,0xf0000001,2000,SC_BeatCampaign,SA_Unlock_Set,1},
 {25,0xf0000010,2000,SC_BeatCampaign,SA_Unlock_Set,16},
 {25,0xf0000016,600,SC_SmashedObelisk,SA_Unlock_Set,22},
 {25,0xf0000017,600,SC_SmashedObelisk,SA_Unlock_Set,24},
 {25,0xf0000018,600,SC_SmashedObelisk,SA_Unlock_Set,23},
 {25,0xf000001a,1000,SC_BeatCampaign,SA_Unlock_Set,26},
 {25,0xf000000d,1000,SC_BeatCampaign,SA_Unlock_Set,13},
 {25,0xf000001b,1000,SC_BeatCampaign,SA_Unlock_Set,27},
 {25,0xf000000f,1000,SC_BeatCampaign,SA_Unlock_Set,15},
 {25,0xf000000c,3000,SC_BeatCampaign,SA_Unlock_Set,12},
 {25,0xf000000e,3500,SC_BeatCampaign,SA_Unlock_Set,14},
 {25,0xf0000019,4000,SC_BeatCampaign,SA_Unlock_Set,25},
 {25,0xf000000b,5000,SC_BeatHardCampaign,SA_Unlock_Set,11},
 {26,0xf0000015,150,SC_SmashedCrystal,SA_CoColor_Set,21},
 {26,0xf0000002,150,SC_UnlockedCo,SA_CoColor_Set,2},
 {26,0xf0000003,150,SC_SmashedCrystal,SA_CoColor_Set,3},
 {26,0xf0000005,150,SC_UnlockedCo,SA_CoColor_Set,5},
 {26,0xf0000001,200,SC_UnlockedCo,SA_CoColor_Set,1},
 {26,0xf0000010,200,SC_UnlockedCo,SA_CoColor_Set,16},
 {26,0xf0000004,150,SC_UnlockedCo,SA_CoColor_Set,4},
 {26,0xf0000006,150,SC_UnlockedCo,SA_CoColor_Set,6},
 {26,0xf0000011,150,SC_SmashedCrystal,SA_CoColor_Set,17},
 {26,0xf0000016,150,SC_UnlockedCo,SA_CoColor_Set,22},
 {26,0xf0000007,150,SC_UnlockedCo,SA_CoColor_Set,7},
 {26,0xf0000008,150,SC_UnlockedCo,SA_CoColor_Set,8},
 {26,0xf0000013,150,SC_UnlockedCo,SA_CoColor_Set,19},
 {26,0xf0000017,150,SC_UnlockedCo,SA_CoColor_Set,24},
 {26,0xf0000009,150,SC_UnlockedCo,SA_CoColor_Set,9},
 {26,0xf000000a,150,SC_UnlockedCo,SA_CoColor_Set,10},
 {26,0xf0000012,150,SC_UnlockedCo,SA_CoColor_Set,18},
 {26,0xf0000018,150,SC_UnlockedCo,SA_CoColor_Set,23},
 {26,0xf000001a,200,SC_UnlockedCo,SA_CoColor_Set,26},
 {26,0xf000000d,200,SC_UnlockedCo,SA_CoColor_Set,13},
 {26,0xf000001b,200,SC_UnlockedCo,SA_CoColor_Set,27},
 {26,0xf000000f,200,SC_UnlockedCo,SA_CoColor_Set,15},
 {26,0xf000000c,300,SC_UnlockedCo,SA_CoColor_Set,12},
 {26,0xf000000e,300,SC_UnlockedCo,SA_CoColor_Set,14},
 {26,0xf0000019,300,SC_UnlockedCo,SA_CoColor_Set,25},
 {26,0xf000000b,300,SC_UnlockedCo,SA_CoColor_Set,11},
 {20,0xf000001a,1000,SC_CombatFlak,SA_GameFlag_Set,50},
 {20,0xf000000d,1500,SC_CombatLash,SA_GameFlag_Set,51},
 {20,0xf000001b,2000,SC_CombatAdder,SA_GameFlag_Set,52},
 {20,0xf000000f,2500,SC_CombatHawke,SA_GameFlag_Set,53},
 {24,0xc00001a6,500,SC_MapWarRoom,SA_Map_SetSingleFlag,169},
 {24,0xc00001a7,500,SC_MapWarRoom,SA_Map_SetSingleFlag,170},
 {24,0xc00001a8,500,SC_MapWarRoom,SA_Map_SetSingleFlag,171},
 {24,0xc00001a9,500,SC_MapWarRoom,SA_Map_SetSingleFlag,172},
 {24,0xc00001aa,500,SC_MapWarRoom,SA_Map_SetSingleFlag,173},
 {24,0xc00001ab,500,SC_MapWarRoom,SA_Map_SetSingleFlag,174},
 {24,0xc00001ac,500,SC_MapWarRoom,SA_Map_SetSingleFlag,175},
 {24,0xc00001ad,500,SC_MapWarRoom,SA_Map_SetSingleFlag,176},
 {24,0xc00001ae,500,SC_MapWarRoom,SA_Map_SetSingleFlag,177},
 {24,0xc00001ca,1000,SC_MapWarRoom,SA_Map_SetFlag,180},
 {24,0xc00001cb,1000,SC_MapWarRoom,SA_Map_SetFlag,181},
 {24,0xc00001cc,1000,SC_MapWarRoom,SA_Map_SetFlag,182},
 {24,0xc00001af,500,SC_MapVersus,SA_Map_SetSingleFlag,65},
 {24,0xc00001b0,500,SC_MapVersus,SA_Map_SetSingleFlag,66},
 {24,0xc00001b1,500,SC_MapVersus,SA_Map_SetSingleFlag,67},
 {24,0xc00001b2,500,SC_MapVersus,SA_Map_SetSingleFlag,68},
 {24,0xc00001b3,500,SC_MapVersus,SA_Map_SetSingleFlag,69},
 {24,0xc00001b4,500,SC_MapVersus,SA_Map_SetSingleFlag,70},
 {24,0xc00001b5,500,SC_MapVersus,SA_Map_SetSingleFlag,71},
 {24,0xc00001b6,500,SC_MapVersus,SA_Map_SetSingleFlag,72},
 {24,0xc00001b7,500,SC_MapVersus,SA_Map_SetSingleFlag,73},
 {24,0xc00001b8,500,SC_MapVersus,SA_Map_SetSingleFlag,74},
 {24,0xc00001b9,500,SC_MapVersus,SA_Map_SetSingleFlag,75},
 {24,0xc00001ba,500,SC_MapVersus,SA_Map_SetSingleFlag,39},
 {24,0xc00001bb,500,SC_MapVersus,SA_Map_SetSingleFlag,40},
 {24,0xc00001c0,500,SC_MapVersus,SA_Map_SetSingleFlag,100},
 {24,0xc00001c1,500,SC_MapVersus,SA_Map_SetSingleFlag,101},
 {24,0xc00001c2,500,SC_MapVersus,SA_Map_SetSingleFlag,102},
 {24,0xc00001c3,500,SC_MapVersus,SA_Map_SetSingleFlag,128},
 {24,0xc00001c4,500,SC_MapVersus,SA_Map_SetSingleFlag,129},
 {24,0xc00001c5,500,SC_MapVersus,SA_Map_SetSingleFlag,130},
 {24,0xc00001c6,500,SC_MapVersus,SA_Map_SetSingleFlag,131},
 {24,0xc00001c7,500,SC_MapVersus,SA_Map_SetSingleFlag,132},
 {24,0xc000019e,500,SC_MapVersus,SA_Map_SetSingleFlag,133},
 {24,0xc000019f,500,SC_MapVersus,SA_Map_SetSingleFlag,134},
 {24,0xc00001a0,500,SC_MapVersus,SA_Map_SetSingleFlag,135},
 {24,0xc000019b,500,SC_MapVersus,SA_Map_SetSingleFlag,136},
 {24,0xc000019c,500,SC_MapVersus,SA_Map_SetSingleFlag,137},
 {24,0xc000019d,500,SC_MapVersus,SA_Map_SetSingleFlag,138},
};
static unsigned shop_items[ARRAY_COUNT(shop_catalog)],shop_count,shop_page,shop_row,shop_prompt,shop_no;
static const char *shop_message;
static u8 shop_hachi[0x3600],shop_layer[2048];
static int shop_assets_ready;
static unsigned shop_bit(unsigned offset,unsigned arg){return (gGameFlagsMid.value[offset+arg/8]>>(arg%8))&1;}
static void shop_set_bit(unsigned offset,unsigned arg,int value){u8 *b=&gGameFlagsMid.value[offset+arg/8];*b=(u8)((*b&~(1u<<(arg%8)))|(!!value<<(arg%8)));}
static int shop_owned(const NativeShopItem *it){
 switch(it->action){
 case SA_GameFlag_Set:return GameFlag_IsSet(it->arg);
 case SA_Unlock_Set:return shop_bit(44,it->arg);
 case SA_CoColor_Set:return shop_bit(48,it->arg);
 default:return shop_bit(10,it->arg);
 }
}
static void shop_apply(const NativeShopItem *it,int value){
 switch(it->action){
 case SA_GameFlag_Set:GameFlag_Set(it->arg,value);break;
 case SA_Unlock_Set:shop_set_bit(44,it->arg,value);break;
 case SA_CoColor_Set:shop_set_bit(48,it->arg,value);break;
 case SA_Map_SetFlag:shop_set_bit(10,Ov000_gMapHeaders[it->arg].variantMapIds[0],value);/* fall through */
 case SA_Map_SetSingleFlag:shop_set_bit(10,it->arg,value);break;
 }
}
/* Older native profiles have zero map flags. Seed just the missing unlock
 * arrays using Unlocks_ResetToNewGame's algorithm; retain earned progress. */
static void shop_seed_co_flags(void){
 unsigned have=0;for(unsigned i=44;i<48;++i)have|=gGameFlagsMid.value[i];if(have)return;
 for(unsigned i=0;i<CO_COUNT;++i)shop_set_bit(44,i,1);
 for(unsigned i=0;i<ARRAY_COUNT(shop_catalog);++i)if(shop_catalog[i].action==SA_Unlock_Set)shop_apply(&shop_catalog[i],0);
}
static void shop_seed_flags(void){
 unsigned have=0;for(unsigned i=0;i<34;++i)have|=gGameFlagsMid.value[10+i];if(have)return;
 for(unsigned i=0;i<MAP_COUNT;++i)shop_set_bit(10,i,1);
 for(unsigned i=0;i<CO_COUNT;++i){shop_set_bit(44,i,1);shop_set_bit(48,i,1);}
 gGameFlagsMid.value[8]|=0xff;gGameFlagsMid.value[9]|=7;
 for(unsigned i=0;i<ARRAY_COUNT(shop_catalog);++i)if(shop_catalog[i].action!=SA_GameFlag_Set)shop_apply(&shop_catalog[i],0);
}
static int shop_for_sale(const NativeShopItem *it){
 if(shop_owned(it))return 0;
 switch(it->condition){
 case SC_MapAw1:case SC_MapAw2:case SC_GalleryAw1:case SC_GalleryAw2:return 0; /* no GBA cartridge slot on host */
 case SC_BeatCampaign:case SC_HardCampaign:case SC_SoundRoom:case SC_Gallery:return GameFlag_IsSet(0x21);
 case SC_BeatHardCampaign:return GameFlag_IsSet(0x22);
 case SC_BeatTimeSurvival:return GameFlag_IsSet(0x2c);
 case SC_BeatTurnSurvival:return GameFlag_IsSet(0x2d);
 case SC_BeatMoneySurvival:return GameFlag_IsSet(0x2e);
 case SC_CombatAdder:case SC_CombatFlak:case SC_CombatHawke:case SC_CombatLash:case SC_CombatLevel:return GameFlag_IsSet(0x2a);
 case SC_Oozium:case SC_SmashedObelisk:return GameFlag_IsSet(0x24);
 case SC_SmashedCrystal:return shop_bit(44,it->arg)&&GameFlag_IsSet(0x23);
 case SC_UnlockedCo:return shop_bit(44,it->arg);
 case SC_MapWarRoom:return shop_bit(8,7);
 case SC_MapVersus:return 1;
 default:return 0;
 }
}
static unsigned shop_pages(void){return (shop_count+5)/6;}
static unsigned shop_rows(void){unsigned n=shop_count-shop_page*6;return n<6?n:6;}
static const NativeShopItem *shop_selected(void){return shop_count?&shop_catalog[shop_items[shop_page*6+shop_row]]:NULL;}
static void shop_refresh(void){shop_count=0;for(unsigned i=0;i<ARRAY_COUNT(shop_catalog);++i)if(shop_for_sale(&shop_catalog[i]))shop_items[shop_count++]=i;if(!shop_count)shop_page=shop_row=0;else{if(shop_page>=shop_pages())shop_page=shop_pages()-1;if(shop_row>=shop_rows())shop_row=shop_rows()-1;}}
static int shop_open(void){
 if(!shop_assets_ready){u8 *data=NULL;size_t size,written,used;if(load("syogun/00f",shop_hachi,sizeof(shop_hachi),1)||read_file("rikiishi/044",&data,&size))return -1;
 int ok=!port_lz77(data,size,shop_layer,sizeof(shop_layer),&written,&used)&&written<=sizeof(shop_layer);free(data);if(!ok)return -1;shop_assets_ready=1;}
 shop_seed_flags();shop_page=shop_row=shop_no=0;shop_refresh();shop_prompt=1;shop_message=shop_count?"Welcome to Battle Maps!":"I'm outta everything.\rMy shelves are bare.";screen=PORT_FRONT_SHOP;return 0;
}
static void shop_leave(void){screen=PORT_FRONT_MODES;build_page(6);}
static void shop_change_page(int delta){if(shop_count){shop_page=(shop_page+shop_pages()+delta)%shop_pages();if(shop_row>=shop_rows())shop_row=shop_rows()-1;}}
static void shop_ask(void){if(shop_selected()){shop_prompt=2;shop_no=0;}}
static void shop_buy(void){const NativeShopItem *it=shop_selected();if(!it||!shop_for_sale(it))return;
 if(gPlayRecords.points<it->price){shop_message="You don't have enough points.";shop_prompt=3;return;}
 SaveGameFlagsMid old=gGameFlagsMid;u32 points=gPlayRecords.points;
 shop_apply(it,1);gPlayRecords.points-=it->price;
 if(!port_war_progress_save()){gGameFlagsMid=old;gPlayRecords.points=points;shop_message="Could not save your purchase.";}
 else{shop_refresh();shop_message="Thanks for your business!";}
 shop_prompt=3;
}
static void shop_keys(unsigned pressed,unsigned repeat){
 if(shop_prompt==2){if(repeat&(PAD_KEY_LEFT|PAD_KEY_RIGHT|PAD_KEY_UP|PAD_KEY_DOWN))shop_no^=1;if(pressed&PAD_BUTTON_B)shop_prompt=0;else if(pressed&PAD_BUTTON_A){if(shop_no)shop_prompt=0;else shop_buy();}return;}
 if(shop_prompt){if(pressed&(PAD_BUTTON_A|PAD_BUTTON_B)){if(!shop_count&&(pressed&PAD_BUTTON_B))shop_leave();else shop_prompt=0;}return;}
 if(pressed&PAD_BUTTON_B){shop_leave();return;}
 if(!shop_count)return;
 if((pressed&(PAD_BUTTON_L|PAD_BUTTON_Y))||(repeat&PAD_KEY_LEFT))shop_change_page(-1);
 else if((pressed&(PAD_BUTTON_R|PAD_BUTTON_X))||(repeat&PAD_KEY_RIGHT))shop_change_page(1);
 if(repeat&PAD_KEY_UP)shop_row=(shop_row+shop_rows()-1)%shop_rows();
 if(repeat&PAD_KEY_DOWN)shop_row=(shop_row+1)%shop_rows();
 if(pressed&PAD_BUTTON_A)shop_ask();
}
static void shop_click(int x,int y){
 if(shop_prompt==2){if(y>=160&&x>=56){shop_no=x>=100;if(shop_no)shop_prompt=0;else shop_buy();}return;}
 if(shop_prompt){shop_prompt=0;return;}
 if(x>=224&&y>=64){if(y>=128)shop_leave();else shop_change_page(y>=96?1:-1);return;}
 if(x>=12&&x<220&&y>=40&&y<136){unsigned row=(y-40)/16;if(row<shop_rows()){if(row==shop_row)shop_ask();else shop_row=row;}}
}
static void shop_box(u32 *p,int x,int y,int w,int h,u32 fill){for(int yy=y;yy<y+h;++yy)for(int xx=x;xx<x+w;++xx)if(xx>=0&&xx<256&&yy>=0&&yy<192)p[yy*256+xx]=fill;}
static int shop_draw(u32 *p,int upper){
 if(wallpaper(p,upper))return -1;
 if(upper){mode_heading(p,0x7d000001);campaign_cells(p,shop_hachi,sizeof(shop_hachi),campaign_face_palettes[CO_HACHI],power_portrait_oam,0,200,128,256,0);return 0;}
 /* Original bmap/09f and retail layer1 map. */
 if(!port_text_bg(map_frame_tiles,sizeof(map_frame_tiles),shop_layer,sizeof(shop_layer),ui_palette,32,4,32,32,0,0,scratch))for(unsigned i=0;i<256*192;++i)if(scratch[i])p[i]=scratch[i];
 /* Funds bar and six rows at retail coordinates. */
 shop_box(p,12,4,208,24,0xfff8f8f8);shop_box(p,12,4,208,3,0xffff3030);shop_box(p,12,25,208,3,0xff5050ff);
 selector_map_name(p,16,7,48,"FUNDS",0);char n[24];snprintf(n,sizeof(n),"%u",gPlayRecords.points);clipped_name(p,212-(int)strlen(n)*6,7,(unsigned)strlen(n)*6+8,n,0xff103020);
 shop_box(p,12,36,208,104,0xfff8f8f8);shop_box(p,12,36,208,3,0xffff3030);shop_box(p,12,137,208,3,0xff5050ff);
 for(unsigned i=0;i<6;++i){int y=40+(int)i*16;shop_box(p,16,y,200,15,0xffedf0f1);shop_box(p,16,y+14,200,1,0xffb8c5cd);if(i>=shop_rows())continue;
 const NativeShopItem *it=&shop_catalog[shop_items[shop_page*6+i]];
 /* Icon bank 0's original IDs are not in the map selector bank; simple category marker until its atlas is integrated. */
 shop_box(p,20,y+3,6,10,it->icon==26?0xffd0a051:it->icon==24?0xff5c9dcc:0xff6ca269);
 selector_map_name(p,32,y,145,Text_Get(it->text),0);snprintf(n,sizeof(n),"%u",it->price);clipped_name(p,208-(int)strlen(n)*6,y,40,n,0xff101010);
 }
 snprintf(n,sizeof(n),"%u/%u",shop_count?shop_page+1:0,shop_pages());selector_map_name(p,184,28,32,n,0);
 if(!shop_prompt&&shop_count){int y=40+shop_row*16;corner(p,12,y-2,0,0);corner(p,208,y-2,1,0);corner(p,12,y+14,0,1);corner(p,208,y+14,1,1);}
 sprite(p,224,64,32,32,map_tp3+512,common_palette);sprite(p,224,96,32,32,map_tp3+1024,common_palette);sprite(p,224,128,32,32,common_controls+512,common_palette);
 if(shop_prompt){port_front_draw_dialogue_frame(p,144);port_front_draw_dialogue_portrait(p,CO_HACHI,144,0);
 if(shop_prompt==2){const NativeShopItem *it=shop_selected();snprintf(n,sizeof(n),"Buy for %u points?",it?it->price:0);port_ui_text(p,56,152,n,0xff101010);port_ui_text(p,64,168,shop_no?" Yes   >No":">Yes    No",0xff101010);}
 else port_ui_text(p,56,152,shop_message,0xff101010);
 }
 return 0;
}

unsigned port_front_shop_count(void){return shop_count;}
unsigned port_front_shop_price(void){const NativeShopItem *it=shop_selected();return it?it->price:0;}
unsigned port_front_shop_page(void){return shop_page;}
unsigned port_front_shop_prompt(void){return shop_prompt;}
