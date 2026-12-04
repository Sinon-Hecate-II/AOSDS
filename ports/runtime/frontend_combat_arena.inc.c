/* Software presentation of overlay 3's original 2D tiles and linear 4bpp
 * textures. The native simulation remains independent of DS VRAM. */
static CmArena cm_arena;
static u8 ca_bg[32768],ca_lower[4096],ca_upper[4096],ca_bgpal[512],ca_tex[3456],ca_texpal[352],ca_units[23040],ca_unitpal[160];
static u8 ca_control[3072],ca_controlpal[32],ca_panel[640],ca_panelpal[32],ca_panelmap[384],ca_roster[4480],ca_rosterpal[160];
static u8 ca_items[640],ca_itempal[32];
static u8 ca_hud_obj[5504],ca_hud_pal[32],ca_hud_cycle[32];
static int ca_loaded;
static int ca_load_graphics(void){
 if(ca_loaded)return 0;u8 *p=NULL;size_t n;
 if(load("combat/res_combat_mappnl_main",ca_bg,sizeof(ca_bg),1)||read_file("combat/res_combat_map",&p,&n))return -1;
 int bad=n<0x1bf0||cm_unpack(p,n,0x770,ca_lower,sizeof(ca_lower),sizeof(ca_lower))||cm_unpack(p,n,0x1078,ca_upper,sizeof(ca_upper),sizeof(ca_upper))||cm_unpack(p,n,0x1524,ca_tex,sizeof(ca_tex),sizeof(ca_tex));
 if(!bad){memcpy(ca_bgpal+64,p+0x1384,0x180);memcpy(ca_texpal,p+0x1a90,sizeof(ca_texpal));}free(p);p=NULL;if(bad)return -1;
 if(read_file("combat/res_combat_unit",&p,&n))return -1;bad=n<0x1124||cm_unpack(p,n,0,ca_units,sizeof(ca_units),sizeof(ca_units));if(!bad){bad=n<0x24f0||cm_unpack(p,n,0x2310,ca_items,sizeof(ca_items),sizeof(ca_items));if(!bad){memcpy(ca_unitpal,p+0x1084,sizeof(ca_unitpal));memcpy(ca_itempal,p+0x24d0,sizeof(ca_itempal));}}free(p);if(bad)return -1;p=NULL;
 if(read_file("combat/res_combat_other",&p,&n))return -1;if(n<32){free(p);return -1;}memcpy(ca_controlpal,p,32);free(p);p=NULL;
 if(load("combat/res_combat_other_lang_E",ca_control,sizeof(ca_control),1)||read_file("combat/res_combat_sub",&p,&n))return -1;
 bad=n<0xb20||p[0x97c]!=7||p[0x97d]!=23||cm_unpack(p,n,0x98,ca_roster,sizeof(ca_roster),sizeof(ca_roster));if(!bad){memcpy(ca_panelpal,p+0xb00,32);memcpy(ca_hud_pal,p+0x93c,32);memcpy(ca_hud_cycle,p+0x95c,32);memcpy(ca_rosterpal,p+0x89c,160);memcpy(ca_panelmap,p+0x97e,384);}free(p);p=NULL;if(bad)return -1;
 if(read_file("combat/res_combat_sub_lang_E",&p,&n))return -1;bad=cm_unpack(p,n,0x3c8,ca_panel,sizeof(ca_panel),sizeof(ca_panel))||cm_unpack(p,n,0,ca_hud_obj,sizeof(ca_hud_obj),sizeof(ca_hud_obj));free(p);if(bad)return -1;ca_loaded=1;return 0;
}
static int ca_begin(void){
 u8 data[CM_ARENA_PACK_SIZE];CmArenaRules rules;FILE *f=port_native_data_open("combat_arena.bin");if(!f)return -1;size_t n=fread(data,1,sizeof(data),f);int end=fgetc(f);fclose(f);
 if(end!=EOF||!cm_arena_rules_decode(&rules,data,n,cm_stage)||ca_load_graphics()||!cm_arena_init(&cm_arena,&cm_map,cm_terrain,&rules,&cm_setup))return -1;cm_arena.difficulty=(uint8_t)cm_difficulty;
 for(unsigned i=0;i<cm_arena.roster_count;++i)cm_arena.used[i]=!!(cm_dead&(1u<<i));
 for(unsigned i=0;i<cm_arena.roster_count;++i)if(!cm_arena.used[i]){cm_arena.selected=i;return 0;}return -1;
}
static void ca_pixel(u32 *p,int x,int y,u32 c){if(x>=0&&x<256&&y>=0&&y<192)p[y*256+x]=c;}
static void ca_texture(u32 *p,int x,int y,unsigned w,unsigned h,const u8 *d,size_t n,unsigned tile,const u8 *pal,int flip){
 size_t off=(size_t)tile*32;if(off+w*h/2>n)return;d+=off;for(unsigned j=0;j<h;++j)for(unsigned i=0;i<w;++i){unsigned px=flip?w-1-i:i,at=j*w+px,ink=(d[at/2]>>((at&1)*4))&15;if(ink)ca_pixel(p,x+i,y+j,colour(pal,ink));}
}
static void ca_metatile(u32 *p,int x,int y,unsigned code,const u8 *map,int override,int transparent){
 if(code>=512)return;unsigned at=(code>>5)*64+(code&15)*2+((code&16)?1024:0);for(unsigned j=0;j<2;++j)for(unsigned i=0;i<2;++i){unsigned o=2*(at+j*32+i),entry=map[o]|(map[o+1]<<8),tile=entry&1023,pal=override>=0?(unsigned)override:((entry>>12)+2)&15;
 for(unsigned dy=0;dy<8;++dy)for(unsigned dx=0;dx<8;++dx){unsigned xx=(entry&0x400)?7-dx:dx,yy=(entry&0x800)?7-dy:dy,ink=(ca_bg[tile*32+yy*4+xx/2]>>((xx&1)*4))&15;if(ink||!transparent)ca_pixel(p,x+i*8+dx,y+j*8+dy,colour(ca_bgpal+pal*32,ink));}}
}
static void ca_scroll(int *sx,int *sy){CmArena *a=&cm_arena;CmArenaUnit *u=&a->units[0];int x=(u->hp?u->x/8:a->hqx*16+8)-128,y=(u->hp?u->y/8:a->hqy*16+8)-96;int maxx=a->map.width*16-256,maxy=a->map.height*16-192;if(x>maxx)x=maxx;if(y>maxy)y=maxy;*sx=x<0?0:x;*sy=y<0?0:y;}
static void ca_unit_draw(u32 *p,const CmArenaUnit *u,int x,int y){
 if(!u->hp||u->kind<1||u->kind>5)return;unsigned base=u->kind<=2?108:u->kind==3?252:u->kind==4?396:540;if(u->kind<=2&&u->team==1&&cm_setup.co_slot>=3)base=684;
 if(u->facing==1)base+=96;else if(u->facing==2)base+=48;base+=((u->walk>>3)%3)*16;
 ca_texture(p,x-16,y-16,32,32,ca_units,sizeof(ca_units),base-108,ca_unitpal+(u->team-1)*32,u->facing==4);
 if(u->hp<91)port_ui_text(p,x,y+1,(char[2]){(char)('0'+(u->hp+9)/10),0},0xffffffff);
}
static void ca_map_draw(u32 *p){
 CmArena *a=&cm_arena;int sx,sy;ca_scroll(&sx,&sy);for(unsigned i=0;i<256*192;++i)p[i]=0xffb5dc78;
 for(unsigned y=0;y<a->map.height;++y)for(unsigned x=0;x<a->map.width;++x){unsigned c=a->map.cells[y*a->map.width+x];int dx=x*16-sx,dy=y*16-sy;ca_metatile(p,dx,dy,c,ca_lower,-1,0);}
 /* Overlay 3's raised terrain texture art: mountains, woods, properties. */
 for(unsigned y=0;y<a->map.height;++y)for(unsigned x=0;x<a->map.width;++x){unsigned c=a->map.cells[y*a->map.width+x],info=a->terrain[c],owner=info>>5,terrain=info&31;int dx=x*16-sx,dy=y*16-sy;unsigned tile=0,pal=0;int show=1;
 switch(terrain){case 3:tile=0;pal=0;break;case 4:tile=4;pal=1;break;case 8:if(owner<1||owner>4){show=0;break;}tile=8+(owner-1)*4;pal=owner+3;break;case 6:tile=28;pal=owner+3;break;case 14:tile=56;pal=owner+3;break;case 10:tile=36;pal=owner+3;break;case 11:tile=40;pal=owner+3;break;case 22:tile=44;pal=owner+3;break;case 20:tile=48;pal=owner+3;break;default:show=0;break;}
 if(show&&pal<11)ca_texture(p,dx,dy-16,16,16,ca_tex,sizeof(ca_tex),tile,ca_texpal+pal*32,0);
 }
 for(unsigned i=0;i<16;++i)if(a->units[i].hp)ca_unit_draw(p,&a->units[i],a->units[i].x/8-sx,a->units[i].y/8-sy);
 for(unsigned i=0;i<CM_ARENA_SHOTS;++i)if(a->shots[i].life){int x=a->shots[i].x/8-sx,y=a->shots[i].y/8-sy;for(int j=-1;j<=1;++j)for(int k=-1;k<=1;++k)ca_pixel(p,x+j,y+k,0xffffe55a);}
 for(unsigned i=0;i<CM_ARENA_ITEMS;++i){CmArenaItem *it=&a->items[i];if(it->timer&&it->kind>=1&&it->kind<=5&&(it->timer>=120||!(a->frames&2)))ca_texture(p,it->x/8-sx-8,it->y/8-sy-8,16,16,ca_items,sizeof(ca_items),(it->kind-1)*4,ca_itempal,0);}
 /* Temporary strike warning: retail scripted impact sprites still pending. */
 for(unsigned i=0;i<CM_ARENA_STRIKES;++i){CmArenaStrike *st=&a->strikes[i];if(!st->timer)continue;int x=st->x/8-sx,y=st->y/8-sy;for(int d=-6;d<=6;++d){ca_pixel(p,x+d,y,0xffffb840);ca_pixel(p,x,y+d,0xffffb840);}}
 if(cm_arena_power_ready(a,1))sprite(p,224,160,32,32,ca_control,ca_controlpal);
 if(a->phase==CM_ARENA_PLACE){sprite(p,224,160,32,32,ca_control+512,ca_controlpal);}
 if(a->phase==CM_ARENA_WIN||a->phase==CM_ARENA_LOSE){selector_window(p,48,72,20,6);selector_map_name(p,56,80,144,a->phase==CM_ARENA_WIN?"Stage cleared!":"Defeated",0);selector_map_name(p,56,104,144,a->phase==CM_ARENA_WIN?(cm_result_saved?"A: Next  B: Exit":"A: Save  B: Exit"):"A/B: Exit",0);}
}
static void ca_draw_portrait(u32 *p,unsigned co,int x,int flip){char path[64];u8 *raw=NULL,body[0x3600];size_t len,n,used;snprintf(path,sizeof(path),"syogun/%s",co_info_body_files[co][0]);if(!read_file(path,&raw,&len)){if(!port_lz77(raw,len,body,sizeof(body),&n,&used))campaign_cells(p,body,n,port_co_mood_palettes[co][0],co_info_body_oam,0,x,128,256,flip);free(raw);}}
/* Like the Versus power panel (power_state.c), draw 4bpp star cells at
 * six-pixel intervals with a palette cycle and a phased bounce. Combat
 * uses its own localized OBJ bank and Ov003Row_DrawCharge quantization.
 * Retail OBJ palette entry 15 cycles every four main-loop frames. The
 * localized sprite bank begins at DS OBJ tile 16 (byte address 0x200). */
static void ca_draw_hud(u32 *p,const CmArena *a,unsigned tick){
 u8 pal[32];memcpy(pal,ca_hud_pal,sizeof(pal));memcpy(pal+30,ca_hud_cycle+2*((tick>>2)&15),2);
 for(unsigned row=0;row<2;++row){const CmArenaPower *pw=&a->power[row];unsigned limit=a->rules.power_limit[pw->co];int x=72+row*64;
  if(pw->timer){sprite(p,x,176,32,16,ca_hud_obj+(24-16)*32,pal);sprite(p,x+32,176,8,16,ca_hud_obj+(32-16)*32,pal);continue;}
  unsigned cells=cm_arena_gauge_cells(limit);if(cells>8)cells=8;
  /* Lower OAM indices (earlier stars) are in front where stars overlap. */
  for(unsigned i=cells;i-- >0;){unsigned fill=cm_arena_gauge_fill(limit,pw->charge,i),bob=pw->charge>=limit?cm_arena_gauge_bob(tick,i):0;sprite(p,x+i*6,184-bob,8,8,ca_hud_obj+fill*64,pal);}
 }
 if(a->phase==CM_ARENA_PLACE&&a->selected<a->roster_count&&!a->used[a->selected]){
  unsigned i=a->selected;sprite(p,68+(i/10)*24,(i%10)*16,32,32,ca_hud_obj+(44-16)*32,pal);
 }
}
static int ca_draw(u32 *p,int upper){
 if(!upper){ca_map_draw(p);return 0;}if(wallpaper(p,1))return -1;CmArena *a=&cm_arena;unsigned co=cm_cos[cm_setup.co_slot],enemy=a->rules.enemy_co;
 enemy=a->power[1].co;
 /* Original BG panel block is stored bottom row first. */
 for(unsigned row=0;row<2;++row)for(unsigned y=0;y<24;++y)for(unsigned x=0;x<8;++x){unsigned off=2*((23-y)*8+x),e=ca_panelmap[off]|(ca_panelmap[off+1]<<8),tile=e&1023;if(tile>=20)continue;for(unsigned dy=0;dy<8;++dy)for(unsigned dx=0;dx<8;++dx){unsigned sx=e&1024?7-dx:dx,sy=e&2048?7-dy:dy,ink=(ca_panel[tile*32+sy*4+sx/2]>>((sx&1)*4))&15;if(ink)ca_pixel(p,64+row*64+x*8+dx,y*8+dy,colour(ca_panelpal,ink));}}
 ca_draw_portrait(p,co,32,1);ca_draw_portrait(p,cm_cos[enemy>=1&&enemy<=7?enemy-1:2],224,0);
 for(unsigned row=0;row<2;++row){unsigned count=row?a->rules.count:a->roster_count;for(unsigned i=0;i<count&&i<20;++i){unsigned k=row?a->rules.spawns[i].kind:a->roster[i];unsigned base=k<=2?((row?enemy>=4:cm_setup.co_slot>=3)?0x270:0x200):k==3?0x21c:k==4?0x238:0x254;int x=76+row*64+(i/10)*24,y=8+(i%10)*16;int dead=row?(a->enemy_status[i]==2):(a->used[i]&&(i!=a->selected||!a->units[0].hp));unsigned frame=dead?6:((a->frames/8)%3);unsigned at=(base-0x200+frame*4)*32;if(at+128<=sizeof(ca_roster))sprite(p,x,y,16,16,ca_roster+at,ca_rosterpal+row*32);}}
 ca_draw_hud(p,a,frame);
 if(a->rules.minutes){char time[16];unsigned seconds=(a->rules.minutes*3600>a->frames?(a->rules.minutes*3600-a->frames)/60:0);snprintf(time,sizeof(time),"%u:%02u",seconds/60,seconds%60);port_ui_text(p,215,4,time,0xff303030);}return 0;
}
static int ca_save_result(void){
 CmArena *a=&cm_arena;if(cm_result_saved)return 1;
 uint32_t lost=0;for(unsigned i=0;i<a->roster_count;++i)if(a->used[i]&&(i!=a->selected||!a->units[0].hp))lost|=1u<<i;
 if(cm_stage+1==PORT_CM_STAGE_COUNT){if(!port_combat_checkpoint_commit(NULL,cm_difficulty))return 0;}
 else {u8 raw[24];if(!port_cm_checkpoint_encode(raw,&cm_setup,cm_stage+1,cm_difficulty,lost)||!port_combat_checkpoint_commit(raw,-1))return 0;}
 cm_dead=lost;cm_result_saved=1;return 1;
}
static void ca_keys(unsigned pressed,unsigned repeat,unsigned held){CmArena *a=&cm_arena;
 if(a->phase==CM_ARENA_WIN){if(pressed&(PAD_BUTTON_A|PAD_BUTTON_B)){if(!ca_save_result()){port_diagnostic("Combat checkpoint write failed; previous save retained");return;}
  if((pressed&PAD_BUTTON_B)||cm_stage+1==PORT_CM_STAGE_COUNT){cm_return_page=5;cm_leave();return;}++cm_stage;cm_page=CM_SHOP;cm_finish();if(cm_page!=CM_ARENA){cm_return_page=5;cm_leave();}return;}return;}
 if(a->phase==CM_ARENA_LOSE){if(pressed&(PAD_BUTTON_A|PAD_BUTTON_B)){cm_return_page=5;cm_leave();}return;}
 if(pressed&PAD_BUTTON_B){if(cm_stage){cm_return_page=5;cm_leave();}else cm_page=CM_SHOP;return;}
 if(a->phase==CM_ARENA_PLACE){void Sound_PlaySe(u32);if((repeat&PAD_KEY_UP)&&cm_arena_select(a,PORT_CM_UP))Sound_PlaySe(0x10002);if((repeat&PAD_KEY_DOWN)&&cm_arena_select(a,PORT_CM_DOWN))Sound_PlaySe(0x10002);if((repeat&PAD_KEY_LEFT)&&cm_arena_select(a,PORT_CM_LEFT))Sound_PlaySe(0x10002);if((repeat&PAD_KEY_RIGHT)&&cm_arena_select(a,PORT_CM_RIGHT))Sound_PlaySe(0x10002);if(pressed&(PAD_BUTTON_A|PAD_BUTTON_Y))cm_arena_place(a);return;}
 unsigned in=0;if(pressed&PAD_BUTTON_L)in|=CM_ARENA_POWER;if(held&PAD_KEY_LEFT)in|=CM_ARENA_LEFT;if(held&PAD_KEY_RIGHT)in|=CM_ARENA_RIGHT;if(held&PAD_KEY_UP)in|=CM_ARENA_UP;if(held&PAD_KEY_DOWN)in|=CM_ARENA_DOWN;if(held&(PAD_BUTTON_A|PAD_BUTTON_Y))in|=CM_ARENA_FIRE;if(pressed&(PAD_BUTTON_A|PAD_BUTTON_Y))in|=CM_ARENA_FIRE_PRESS;unsigned pickups=a->pickup_count;cm_arena_step(a,in);if(a->pickup_count!=pickups){void Sound_PlaySe(u32);Sound_PlaySe(244);}
}
static void ca_click(int x,int y){if(cm_arena.phase==CM_ARENA_PLACE){if(x>=216&&y>=152)cm_arena_place(&cm_arena);return;}if(cm_arena.phase==CM_ARENA_PLAY){if((x-240)*(x-240)+(y-176)*(y-176)<=24*24&&cm_arena_activate_power(&cm_arena,1))return;int sx,sy;ca_scroll(&sx,&sy);cm_arena_aim(&cm_arena,(x+sx)*8,(y+sy)*8);}}
