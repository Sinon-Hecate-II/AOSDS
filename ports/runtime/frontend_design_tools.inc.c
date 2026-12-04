/* The eight buttons follow Ov006_PressMenuButton's order. The palette
 * panels expose the same brushes and army choices as the keyboard editor. */
/* Retail root (data_ov006_0236b15c), File submenu and a host test battle
 * shortcut. Destructive actions always require an explicit confirmation. */
enum DesignPopupChoice { DESIGN_POPUP_FILE, DESIGN_POPUP_HELP, DESIGN_POPUP_FILL,
 DESIGN_POPUP_EXIT, DESIGN_POPUP_COUNT };
static const char *const design_popup_labels[]={"File","Help","Fill","Exit"};
static const char *const design_file_labels[]={"Load","Save","Name Entry"};
static const char *const design_fill_labels[]={"Sea","Plain","Mtn","Wood","Random"};
static const unsigned design_fill_terrain[]={TERRAIN_SEA,TERRAIN_PLAIN,TERRAIN_MOUNTAIN,TERRAIN_WOOD};
enum DesignConfirmAction { DESIGN_CONFIRM_EXIT, DESIGN_CONFIRM_LOAD, DESIGN_CONFIRM_SAVE, DESIGN_CONFIRM_FILL, DESIGN_CONFIRM_NAME_CANCEL, DESIGN_CONFIRM_NAME_OK };
static enum DesignConfirmAction design_confirm_action;
static unsigned design_confirm_target;
static enum DesignPanel design_confirm_parent;

#include "design_ui_layout.h"
#include "design_name_entry.h"
#include "game/text_print.h"
enum {
 DESIGN_TOOLBAR_HEIGHT=32,
 DESIGN_PANEL_X=16, DESIGN_PANEL_Y=32, DESIGN_POPUP_STEP=16,
 DESIGN_POPUP_WIDTH=24*8
};
static PortDesignRect design_army_button(unsigned army)
{
 if(design_retail)return port_design_retail_army(design_panel==DESIGN_PANEL_UNITS,army);
 return (PortDesignRect){60+(int)army*32,164,30,24};
}
static const PortDesignRect design_palette_back={224,160,32,32};

static unsigned design_active_armies(void)
{
 return design_retail_map?design_retail_map->playerCount:2;
}

static int design_slot_present[DESIGN_SLOTS],design_slot_valid[DESIGN_SLOTS];
static DesignMapRecord design_slot_records[DESIGN_SLOTS];
static char design_name_edit[PORT_NAME_CAPACITY];
static unsigned design_name_target,design_name_cursor;
static int design_name_column;
static const char *design_name_message;
static int design_name_intro;
static unsigned design_name_prompt_frame;
static int design_confirm_forced;
static int design_save_success;
static unsigned design_file_slots(void){return design_retail?LINK_DESIGN_MAPS_PER_PLAYER:DESIGN_SLOTS;}
static int design_slot_exists(unsigned slot)
{
 if(port_retail_save_enabled())return port_retail_design_map(slot)!=NULL;
 char path[1024];design_slot_path(path,sizeof(path),slot,design_retail);
 FILE *f=design_open_slot(path);
 if(f){fclose(f);return 1;}
 return design_retail==DESIGN_IMPORTED_SLOT && port_retail_design_map(slot)!=NULL;
}
/* Read previews without mutating the current draft, cursor or save state. */
static int design_read_slot_record(unsigned slot,DesignMapRecord *out)
{
 if(!design_retail)return 0;
 const DesignMapRecord *imported=port_retail_design_map(slot);
 if(port_retail_save_enabled()){
  if(!imported)return 0;
  *out=*imported;return port_retail_design_record_valid(out);
 }
 char path[1024];design_slot_path(path,sizeof path,slot,design_retail);
 FILE *f=design_open_slot(path);
 if(f){int valid=fread(out,1,sizeof *out,f)==sizeof *out && fgetc(f)==EOF && !ferror(f);fclose(f);
  return valid && port_retail_design_record_valid(out);}
 if(errno==ENOENT && design_retail==DESIGN_IMPORTED_SLOT && imported){*out=*imported;return port_retail_design_record_valid(out);}
 return 0;
}
static void design_refresh_slot_previews(void)
{
 memset(design_slot_present,0,sizeof design_slot_present);memset(design_slot_valid,0,sizeof design_slot_valid);
 for(unsigned i=0;i<design_file_slots();++i){design_slot_present[i]=design_slot_exists(i);
  if(design_retail && design_slot_present[i])design_slot_valid[i]=design_read_slot_record(i,&design_slot_records[i]);
  else if(!design_retail)design_slot_valid[i]=design_slot_present[i];}
}
static int design_any_slot(void)
{
 for(unsigned i=0;i<design_file_slots();++i)if(design_slot_valid[i])return 1;
 return 0;
}
static void design_show_no_data(void)
{
 design_no_data=1;design_no_data_frame=frame;port_unit_audio_effect(0x10008);
}
static int design_no_data_input(void)
{
 if(frame-design_no_data_frame<12)return DESIGN_STAY;
 /* First press completes the text; a following press dismisses it. */
 if(frame-design_no_data_frame<44){design_no_data_frame=frame-44;return DESIGN_STAY;}
 design_no_data=0;return DESIGN_STAY;
}
static int design_preview_slot(void)
{
 if(design_panel==DESIGN_PANEL_LOAD || design_panel==DESIGN_PANEL_SAVE)
  return design_slot_valid[design_panel_selection]?(int)design_panel_selection:-1;
 if(design_panel==DESIGN_PANEL_CONFIRM && (design_confirm_action==DESIGN_CONFIRM_LOAD || design_confirm_action==DESIGN_CONFIRM_SAVE))return design_slot_valid[design_confirm_target]?(int)design_confirm_target:-1;
 return -1;
}
static int design_is_popup(void)
{
 return design_panel==DESIGN_PANEL_MENU || design_panel==DESIGN_PANEL_FILE ||
        design_panel==DESIGN_PANEL_LOAD || design_panel==DESIGN_PANEL_SAVE ||
        design_panel==DESIGN_PANEL_FILL || design_panel==DESIGN_PANEL_CONFIRM;
}
static unsigned design_palette_armies(void)
{
 return design_active_armies()+(design_panel==DESIGN_PANEL_TERRAIN && design_retail?1:0);
}
static unsigned design_palette_army(void)
{
 return design_panel==DESIGN_PANEL_TERRAIN && design_retail?design_terrain_owner:design_army;
}
static void design_palette_apply_army(unsigned page)
{
 if(design_panel==DESIGN_PANEL_TERRAIN && design_retail){
  design_terrain_owner=page;
  if(!page && design_retail_brushes[design_panel_selection].terrain==TERRAIN_HQ)
   design_panel_selection=13; /* HQ is absent on the neutral page. */
 }else design_army=page;
}
static int design_is_palette(enum DesignPanel p){return p==DESIGN_PANEL_UNITS || p==DESIGN_PANEL_TERRAIN;}
static void design_palette_set_army(unsigned page)
{
 if(page==design_palette_army()){port_unit_audio_effect(0x10008);return;}
 port_unit_audio_effect(0x10001);
 design_pending_army=page;design_transition_frame=frame;
 design_transition_applied=0;design_transition=DESIGN_TRANS_PALETTE_PAGE;
}
static int design_palette_selectable(unsigned i)
{
 if(design_retail && design_panel==DESIGN_PANEL_UNITS && !i)return 0;
 return !(design_panel==DESIGN_PANEL_TERRAIN && design_retail &&
          !design_terrain_owner && design_retail_brushes[i].terrain==TERRAIN_HQ);
}
static void design_set_panel(enum DesignPanel panel,unsigned selection)
{
 design_panel=panel;design_panel_selection=selection;
 if(panel==DESIGN_PANEL_NONE)design_toolbar_frame=frame;
 if(panel==DESIGN_PANEL_NAME)design_name_frame=frame;
 if(panel==DESIGN_PANEL_FILE || panel==DESIGN_PANEL_LOAD || panel==DESIGN_PANEL_SAVE)
  design_refresh_slot_previews();
 if(design_is_palette(panel)){
  design_transition_frame=frame;design_transition=DESIGN_TRANS_PALETTE_IN;
 }
}
static void design_show_panel(enum DesignPanel panel,unsigned selection)
{
 if(design_is_palette(design_panel) && panel==DESIGN_PANEL_NONE){
  design_pending_panel=panel;design_pending_selection=selection;
  design_transition_frame=frame;design_transition=DESIGN_TRANS_PALETTE_OUT;port_unit_audio_effect(0x10009);return;
 }
 if(design_panel==DESIGN_PANEL_FILE && (panel==DESIGN_PANEL_LOAD || panel==DESIGN_PANEL_SAVE)){
  design_pending_panel=panel;design_pending_selection=selection;
  design_transition_frame=frame;design_transition=DESIGN_TRANS_SLOT_OPEN;return;
 }
 /* The original NameEntry task asks its question while the keyboard is
  * still present. Only leaving the keyboard starts the exit transition. */
 if(design_panel==DESIGN_PANEL_NAME && panel==DESIGN_PANEL_CONFIRM){design_set_panel(panel,selection);return;}
 int from_name_confirm=design_panel==DESIGN_PANEL_CONFIRM && design_confirm_parent==DESIGN_PANEL_NAME;
 if(from_name_confirm && panel==DESIGN_PANEL_NAME){design_set_panel(panel,selection);design_name_frame=frame-32;return;}
 if((design_panel==DESIGN_PANEL_NAME || from_name_confirm) && panel!=DESIGN_PANEL_NAME){
  design_panel=DESIGN_PANEL_NAME;
  design_pending_panel=panel;design_pending_selection=selection;
  design_transition=DESIGN_TRANS_NAME_OUT;design_name_frame=frame;return;
 }
 design_set_panel(panel,selection);
}
static void design_open_toolbar_panel(enum DesignPanel panel,unsigned selection)
{
 design_pending_panel=panel;design_pending_selection=selection;
 design_toolbar_frame=frame;design_transition=DESIGN_TRANS_TOOLBAR_OUT;
}
static void design_load_slot_checked(unsigned slot);
static void design_save_slot_checked(unsigned slot);
static void design_fill_map(unsigned item);
static void design_start_operation(enum DesignTransition kind,unsigned target,unsigned delay)
{
 design_transition=kind;design_transition_frame=frame;design_transition_target=target;
 design_transition_delay=delay;design_transition_applied=0;
 if(kind==DESIGN_TRANS_SAVE){design_save_success=0;port_unit_audio_effect(68);}
}
static void design_transition_tick(void)
{
 unsigned age=frame-design_transition_frame;
 int finish=0;
 switch(design_transition){
 case DESIGN_TRANS_TOOLBAR_OUT:
  finish=port_design_toolbar_x(7,frame-design_toolbar_frame,1)==-32;break;
 case DESIGN_TRANS_NAME_OUT:
  finish=frame-design_name_frame>=32;break;
 case DESIGN_TRANS_PALETTE_IN:
  if(age==2)port_unit_audio_effect(0x1000a);
  if(port_design_palette_window(age,design_panel==DESIGN_PANEL_UNITS,0).done){
   design_transition=DESIGN_TRANS_NONE;
  }
  return;
 case DESIGN_TRANS_PALETTE_OUT:
  finish=port_design_palette_window(age,design_panel==DESIGN_PANEL_UNITS,1).done;break;
 case DESIGN_TRANS_PALETTE_PAGE:
  if(age>=5 && !design_transition_applied){design_palette_apply_army(design_pending_army);design_transition_applied=1;}
  if(age>=12){port_unit_audio_effect(0x1000a);design_transition=DESIGN_TRANS_NONE;}
  return;
 case DESIGN_TRANS_SLOT_OPEN:
  finish=age>=PORT_DESIGN_SLOT_WAIT;break;
 case DESIGN_TRANS_FILL:case DESIGN_TRANS_LOAD:case DESIGN_TRANS_SAVE: {
  enum DesignTransition kind=design_transition;
  if(!design_transition_applied && age>=design_transition_delay){
   if(kind==DESIGN_TRANS_FILL)design_fill_map(design_transition_target);
   else if(kind==DESIGN_TRANS_LOAD)design_load_slot_checked(design_transition_target);
   else design_save_slot_checked(design_transition_target);
   /* Loading resets the native editor state. Restore the pending script
    * explicitly so held input cannot enter the replacement draft early. */
   design_transition=kind;design_transition_applied=1;
   design_panel=DESIGN_PANEL_NONE;
  }
  if(kind==DESIGN_TRANS_SAVE && design_save_success && age==design_transition_delay+2)port_unit_audio_effect(67);
  unsigned tail=kind==DESIGN_TRANS_FILL?PORT_DESIGN_FILL_AFTER:
    kind==DESIGN_TRANS_LOAD?PORT_DESIGN_LOAD_AFTER:PORT_DESIGN_SAVE_AFTER+12;
  if(age>=design_transition_delay+tail){design_transition=DESIGN_TRANS_NONE;design_set_panel(DESIGN_PANEL_NONE,0);}
  return;
 }
 default:return;
 }
 if(finish){design_transition=DESIGN_TRANS_NONE;design_set_panel(design_pending_panel,design_pending_selection);}
}
/* These ROM records contain a printable question, CR, then a choice
 * opcode (23 for map events, 22 for NameEntry). No retail text is embedded. */
static const u8 *design_confirm_text(void)
{
 u32 id=0x7e000014;
 switch(design_confirm_action){
 case DESIGN_CONFIRM_EXIT:id=design_dirty?0x7e000023:0x7e000022;break;
 case DESIGN_CONFIRM_LOAD:id=0x7e000013;break;
 case DESIGN_CONFIRM_SAVE:id=0x7e000014;break;
 case DESIGN_CONFIRM_FILL:id=0x7e00001d+design_confirm_target;break;
 case DESIGN_CONFIRM_NAME_CANCEL:id=0xc00002fd;break;
 case DESIGN_CONFIRM_NAME_OK:id=0xc00002fc;break;
 }
 return Text_Get(id);
}
static unsigned design_confirm_question(char *out,size_t size)
{
 const u8 *p=design_confirm_text();unsigned n=0;
 if(p)while(*p>=32 && n<127){if(out && n+1<size)out[n]=(char)*p;++n;++p;}
 if(out && size)out[n<size?n:size-1]=0;
 return n;
}
static unsigned design_confirm_visible(void)
{
 unsigned n=design_confirm_question(NULL,0),age=frame-design_confirm_frame;
 if(design_confirm_forced)return n;
 unsigned shown=age<12?0:(age-12)/2;return shown<n?shown:n;
}
static int design_confirm_ready(void)
{
 return frame-design_confirm_frame>=12 && (design_confirm_forced ||
  frame-design_confirm_frame>=12+2*(design_confirm_question(NULL,0)+2));
}
static void design_confirm(enum DesignConfirmAction action,unsigned target,enum DesignPanel parent)
{
 design_confirm_action=action;design_confirm_target=target;design_confirm_parent=parent;
 design_confirm_frame=frame;design_confirm_spoken=0;design_confirm_forced=0;
 /* Original choice opcode 22 starts on Yes, 23 starts on No. */
 design_show_panel(DESIGN_PANEL_CONFIRM,parent==DESIGN_PANEL_NAME?0:1);
}
static void design_back_panel(void)
{
 switch(design_panel){
 case DESIGN_PANEL_LOAD:case DESIGN_PANEL_SAVE:design_show_panel(DESIGN_PANEL_FILE,design_retail?0:design_panel==DESIGN_PANEL_SAVE);break;
 case DESIGN_PANEL_NAME:design_show_panel(DESIGN_PANEL_NONE,0);break;
 case DESIGN_PANEL_CONFIRM:design_show_panel(design_confirm_parent,design_confirm_parent==DESIGN_PANEL_NAME?0:design_confirm_target);break;
 case DESIGN_PANEL_HELP:if(design_retail){design_show_panel(DESIGN_PANEL_NONE,0);break;} /* fall through */
 case DESIGN_PANEL_FILE:case DESIGN_PANEL_FILL:design_show_panel(DESIGN_PANEL_MENU,design_panel==DESIGN_PANEL_FILL?DESIGN_POPUP_FILL:design_panel==DESIGN_PANEL_HELP?DESIGN_POPUP_HELP:DESIGN_POPUP_FILE);break;
 default:design_show_panel(DESIGN_PANEL_NONE,0);break;
 }
}
static void design_begin_name(unsigned slot)
{
 design_name_target=slot;design_name_cursor=0;design_name_column=0;
 design_name_message=NULL;design_name_intro=1;design_name_prompt_frame=frame+32;
 port_design_name_copy(design_name_edit,design_retail_map->name);
 design_show_panel(DESIGN_PANEL_NAME,0);
}
static void design_name_delete(void)
{
 size_t n=strlen(design_name_edit);if(n)design_name_edit[n-1]=0;design_name_message=NULL;port_unit_audio_effect(0x10009);
}
static void design_name_activate(unsigned key)
{
 if(key==PORT_NAME_CANCEL){design_confirm(DESIGN_CONFIRM_NAME_CANCEL,design_name_target,DESIGN_PANEL_NAME);return;}
 if(key==PORT_NAME_DELETE){design_name_delete();return;}
 if(key==PORT_NAME_OK){
  if(!port_design_name_nonblank(design_name_edit)){design_name_message="Enter a map name";return;}
  if(Text_GetPrintWidth(design_name_edit)>=PORT_NAME_PIXELS){design_name_message="Name is too wide";return;}
  design_confirm(DESIGN_CONFIRM_NAME_OK,design_name_target,DESIGN_PANEL_NAME);return;
 }
 if(key<PORT_NAME_KEYS){design_name_message=port_design_name_append(design_name_edit,port_design_name_char(key),Text_GetPrintWidth)?NULL:"Name is full";if(!design_name_message)port_unit_audio_effect(0x10006);}
}
/* NameEntry_Update steps 2-7: the initial Rachel script owns input until
 * the greeting is acknowledged. B cannot delete or cancel during it. */
static int design_name_prompt_input(void)
{
 if(frame-design_name_prompt_frame<12)return DESIGN_STAY;
 if(frame-design_name_prompt_frame<56){design_name_prompt_frame=frame-56;return DESIGN_STAY;}
 design_name_intro=0;return DESIGN_STAY;
}
static int design_name_keys(u16 pressed,u16 repeat)
{
 if(design_name_intro)return pressed&(PAD_BUTTON_A|PAD_BUTTON_START)?design_name_prompt_input():DESIGN_STAY;
 int dx=(repeat&PAD_KEY_RIGHT?1:0)-(repeat&PAD_KEY_LEFT?1:0),dy=(repeat&PAD_KEY_DOWN?1:0)-(repeat&PAD_KEY_UP?1:0);
 unsigned old=design_name_cursor;
 design_name_cursor=port_design_name_move(design_name_cursor,&design_name_column,dx,dy);
 if(old!=design_name_cursor)port_unit_audio_effect(0x10002);
 if(pressed&PAD_BUTTON_B)design_name_delete();
 else if(pressed&PAD_BUTTON_START)design_name_activate(PORT_NAME_OK);
 else if(pressed&PAD_BUTTON_A)design_name_activate(design_name_cursor);
 return DESIGN_STAY;
}
static void design_load_slot_checked(unsigned slot)
{
 if(!design_slot_exists(slot) || !design_slot_valid[slot]){design_status="No readable map in slot";return;}
 /* Keep the active draft if a file vanished or failed validation. */
 DesignMapRecord old=design_retail_draft;
 u8 old_tiles[sizeof(design_tiles)],old_units[sizeof(design_roster)];
 memcpy(old_tiles,design_tiles,sizeof old_tiles);memcpy(old_units,design_roster,sizeof old_units);
 unsigned old_slot=design_slot,old_x=design_x,old_y=design_y,old_army=design_army,old_owner=design_terrain_owner;
 int dirty=design_dirty,invalid=design_invalid,had_map=design_retail_map!=NULL;
 design_slot=slot;design_load();
 if(design_invalid || (design_retail && !design_retail_map) || !design_slot_exists(slot)){
  design_retail_draft=old;design_retail_map=had_map?&design_retail_draft:NULL;
  memcpy(design_tiles,old_tiles,sizeof old_tiles);memcpy(design_roster,old_units,sizeof old_units);
  design_slot=old_slot;design_x=old_x;design_y=old_y;design_army=old_army;design_terrain_owner=old_owner;
  design_dirty=dirty;design_invalid=invalid;design_status="Could not load map; draft retained";
 }
}
static void design_save_slot_checked(unsigned slot)
{
 unsigned old_slot=design_slot;int dirty=design_dirty;
 char old_name[16]={0};u8 old_terminator=0;int temporary_name=0;
 if(design_retail_map && !design_retail_map->name[0]){
  const char *fallback=Text_Get(0x7e000015+slot);
  if(fallback){memcpy(old_name,design_retail_map->name,16);old_terminator=design_retail_map->unk_4c2;
   memset(design_retail_map->name,0,16);size_t n=strlen(fallback);if(n>16)n=16;
   memcpy(design_retail_map->name,fallback,n);design_retail_map->unk_4c2=0;temporary_name=1;}
 }
 design_slot=slot;design_save();
 design_save_success=!strcmp(design_status,"Map saved") || !strcmp(design_status,"Map saved to retail file");
 if(!design_save_success){design_slot=old_slot;design_dirty=dirty;}
 if(temporary_name){memcpy(design_retail_map->name,old_name,16);design_retail_map->unk_4c2=old_terminator;}
}
static void design_fill_map(unsigned item)
{
 if(!design_retail_map || design_invalid){design_status="Fill requires a retail-format draft";return;}
 if(item==4){
  char name[sizeof(design_retail_map->name)];memcpy(name,design_retail_map->name,sizeof name);
  design_generate_map();design_retail_map=&design_retail_draft;
  memcpy(design_retail_draft.name,name,sizeof name);
  design_army=0;design_terrain_owner=1;
 }else{
  unsigned code=design_find_retail_code(design_fill_terrain[item]);
  if(code>=MAP_TILE_CODE_COUNT){design_status="Terrain unavailable";return;}
  unsigned n=design_retail_map->width*design_retail_map->height;
  for(unsigned i=0;i<n;++i){design_retail_map->tileCodes[i]=(u16)code;design_retail_map->units[i]=0;}
  design_retail_map->propertyCount=0;design_retail_map->unk_4ca=1;
  design_refit_generated_draft(design_retail_map);
 }
 port_map_editor_reset_view();design_dirty=1;design_status="Unsaved changes";
}

static unsigned design_panel_count(void)
{
 switch(design_panel){
 case DESIGN_PANEL_MENU: return DESIGN_POPUP_COUNT;
 case DESIGN_PANEL_FILE: return design_retail_map?ARRAY_COUNT(design_file_labels):2;
 case DESIGN_PANEL_LOAD:case DESIGN_PANEL_SAVE:return design_file_slots();
 case DESIGN_PANEL_FILL:return ARRAY_COUNT(design_fill_labels);
 case DESIGN_PANEL_CONFIRM:return 2;
 case DESIGN_PANEL_UNITS: return design_palette_count();
 case DESIGN_PANEL_TERRAIN:
  return design_retail?ARRAY_COUNT(design_retail_brushes):DESIGN_BRUSHES;
 default: return 0;
 }
}

static PortDesignRect design_popup_box(void)
{
 unsigned n=design_panel_count();
 if(design_panel==DESIGN_PANEL_CONFIRM)return (PortDesignRect){16,8,192,(int)n*16+32};
 if(design_retail && (design_panel==DESIGN_PANEL_LOAD || design_panel==DESIGN_PANEL_SAVE))return (PortDesignRect){16,40,96,(int)n*16+16};
 if(design_panel==DESIGN_PANEL_FILE)return (PortDesignRect){16,24,design_retail?88:96,(int)n*16+16};
 if(design_panel==DESIGN_PANEL_MENU)return (PortDesignRect){16,16,48,(int)n*16+16};
 if(design_panel==DESIGN_PANEL_FILL)return (PortDesignRect){16,16,design_retail?56:104,(int)n*16+16};
 return (PortDesignRect){16,24,192,(int)n*16+16};
}
static PortDesignRect design_popup_row(unsigned row)
{
 if(design_retail && (design_panel==DESIGN_PANEL_LOAD || design_panel==DESIGN_PANEL_SAVE))return port_design_slot_row(row);
 PortDesignRect box=design_popup_box();
 return (PortDesignRect){box.x+8,box.y+(design_panel==DESIGN_PANEL_CONFIRM?24:8)+(int)row*16,box.w-16,16};
}
static void design_choose_tool(enum DesignToolbarButton tool)
{
 int units=tool>=DESIGN_PICK_UNIT && tool<=DESIGN_UNIT_PALETTE;
 design_pointer_tool=tool;
 design_unit_mode=units;
 design_retail_tool=units?DESIGN_EDIT_UNITS:DESIGN_EDIT_TERRAIN;
}

/* Ov006_PickToolAtCursor: empty units and unchanged tools do nothing.
 * A successful copy selects the corresponding paint button. */
static void design_pick_cursor(int units)
{
 if(units){
  unsigned code=design_unit_at(design_x,design_y);
  if(design_retail && !code)return;
  unsigned owner=code>>DESIGN_OWNER_SHIFT;
  for(unsigned i=0;i<design_palette_count();++i){
   if(design_selected_unit(i)==(code&DESIGN_UNIT_MASK)){
    if(design_retail && design_unit==i && design_army==owner)return;
    design_unit=i;if(code)design_army=owner;
    if(design_retail){design_choose_tool(DESIGN_PAINT_UNIT);port_unit_audio_effect(0x1000a);}
    return;
   }
  }
  return;
 }
 unsigned tile=design_terrain_at(design_x,design_y);
 if(!design_retail){design_brush=design_tiles[design_y][design_x];return;}
 if(design_brush_tile(design_retail_brush)==tile)return;
 unsigned owner=MAP_TILE_OWNER(tile);
 for(unsigned i=0;i<ARRAY_COUNT(design_retail_brushes);++i){
  if(design_retail_brushes[i].terrain==MAP_TILE_TERRAIN(tile)){
   design_retail_brush=i;
   if(design_retail_brushes[i].owned && owner<=design_active_armies())design_terrain_owner=owner;
   design_choose_tool(DESIGN_PAINT_TERRAIN);port_unit_audio_effect(0x1000a);return;
  }
 }
 design_status="This terrain is unavailable in the brush list";
}
static void design_pick_tool(void)
{
 design_pick_cursor(design_pointer_tool==DESIGN_PICK_UNIT);
}

static void design_use_tool(void)
{
 if(design_pointer_tool==-2)return;
 if(design_pointer_tool==DESIGN_PICK_UNIT || design_pointer_tool==DESIGN_PICK_TERRAIN){
  design_pick_tool();
 }else if(!design_retail){
  design_apply_legacy_brush();
 }else if(design_retail_tool==DESIGN_EDIT_UNITS){
  design_retail_place_unit();
 }else if(design_retail_tool==DESIGN_EDIT_TERRAIN){
  design_retail_paint();
 }
}

static int design_request_play(void)
{
 if(!design_can_play()){
  port_diagnostic("Design Room: test battle rejected (%s)",design_status);
  return DESIGN_STAY;
 }
 return DESIGN_PLAY;
}

static int design_panel_confirm(void)
{
 enum DesignPanel panel=design_panel;
 unsigned item=design_panel_selection;
 if(panel==DESIGN_PANEL_MENU){
  switch(item){
  case DESIGN_POPUP_FILE:design_show_panel(DESIGN_PANEL_FILE,0);break;
  case DESIGN_POPUP_HELP:design_help_page=0;design_show_panel(DESIGN_PANEL_HELP,0);break;
  case DESIGN_POPUP_FILL:design_show_panel(DESIGN_PANEL_FILL,0);break;
  case DESIGN_POPUP_EXIT:design_confirm(DESIGN_CONFIRM_EXIT,item,panel);break;
  }
 }else if(panel==DESIGN_PANEL_FILE){
  if(item==2 && design_retail_map)design_begin_name(item);
  else if(!item && design_retail && !design_any_slot())design_show_no_data();
  else design_show_panel(item?DESIGN_PANEL_SAVE:DESIGN_PANEL_LOAD,design_slot%design_file_slots());
 }else if(panel==DESIGN_PANEL_LOAD){
  if(!design_slot_present[item] || !design_slot_valid[item]){if(design_retail)design_show_no_data();else design_status="No readable map in slot";return DESIGN_STAY;}
  if(design_dirty)design_confirm(DESIGN_CONFIRM_LOAD,item,panel);
  else {design_panel=DESIGN_PANEL_NONE;design_start_operation(DESIGN_TRANS_LOAD,item,PORT_DESIGN_LOAD_WAIT);}
 }else if(panel==DESIGN_PANEL_SAVE){
  if((design_retail_map && !design_invalid) || !design_retail)design_confirm(DESIGN_CONFIRM_SAVE,item,panel);
  else design_status="No editable draft";
 }else if(panel==DESIGN_PANEL_FILL){
  design_confirm(DESIGN_CONFIRM_FILL,item,panel);
 }else if(panel==DESIGN_PANEL_CONFIRM){
  if(!design_confirm_ready())return DESIGN_STAY;
  port_unit_audio_effect(0x1000a);
  if(item){design_back_panel();return DESIGN_STAY;}
  switch(design_confirm_action){
  case DESIGN_CONFIRM_EXIT:return DESIGN_LEAVE;
  case DESIGN_CONFIRM_LOAD:
   design_panel=DESIGN_PANEL_NONE;
   design_start_operation(DESIGN_TRANS_LOAD,design_confirm_target,PORT_DESIGN_LOAD_WAIT);break;
  case DESIGN_CONFIRM_SAVE:
   design_panel=DESIGN_PANEL_NONE;
   design_start_operation(DESIGN_TRANS_SAVE,design_confirm_target,
    design_slot_present[design_confirm_target]?PORT_DESIGN_SAVE_OVERWRITE_WAIT:PORT_DESIGN_SAVE_EMPTY_WAIT);break;
  case DESIGN_CONFIRM_FILL:
   design_panel=DESIGN_PANEL_NONE;
   design_start_operation(DESIGN_TRANS_FILL,design_confirm_target,PORT_DESIGN_FILL_BEFORE);break;
  case DESIGN_CONFIRM_NAME_CANCEL:design_show_panel(DESIGN_PANEL_NONE,0);break;
  case DESIGN_CONFIRM_NAME_OK:
   if(design_retail_map){memset(design_retail_map->name,0,16);memcpy(design_retail_map->name,design_name_edit,strlen(design_name_edit));
    design_retail_map->unk_4c2=0;design_dirty=1;design_status="Unsaved changes";}
   design_show_panel(DESIGN_PANEL_NONE,0);break;
  }
 }else if(panel==DESIGN_PANEL_HELP){
  design_help_page^=1; /* Ov006_UpdateTextPages: A cycles; B exits. */
 }else if(design_palette_selectable(item)){
  design_show_panel(DESIGN_PANEL_NONE,0);
  if(panel==DESIGN_PANEL_UNITS){design_unit=item;design_choose_tool(DESIGN_PAINT_UNIT);}
  else if(panel==DESIGN_PANEL_TERRAIN){
   if(design_retail)design_retail_brush=item;else design_brush=item;
   design_choose_tool(DESIGN_PAINT_TERRAIN);
  }
 }
 return DESIGN_STAY;
}

static int design_panel_keys(u16 pressed,u16 repeat)
{
 if(design_no_data)return pressed&(PAD_BUTTON_A|PAD_BUTTON_START)?design_no_data_input():DESIGN_STAY;
 if(design_panel==DESIGN_PANEL_NAME)return design_name_keys(pressed,repeat);
 if(design_panel==DESIGN_PANEL_CONFIRM && !design_confirm_ready()){
  if(frame-design_confirm_frame>=12 && (pressed&(PAD_BUTTON_A|PAD_BUTTON_START)))design_confirm_forced=1;
  return DESIGN_STAY;
 }
 if(pressed&PAD_BUTTON_B){design_back_panel();return DESIGN_STAY;}
 if(design_panel==DESIGN_PANEL_HELP)return pressed&(PAD_BUTTON_A|PAD_BUTTON_START)?design_panel_confirm():DESIGN_STAY;
 unsigned count=design_panel_count();
 if(!count){design_panel=DESIGN_PANEL_NONE;return DESIGN_STAY;}
 int dx=(repeat&PAD_KEY_RIGHT?1:0)-(repeat&PAD_KEY_LEFT?1:0);
 int dy=(repeat&PAD_KEY_DOWN?1:0)-(repeat&PAD_KEY_UP?1:0);
 if(design_panel==DESIGN_PANEL_CONFIRM){
  unsigned old=design_panel_selection;int delta=dx?dx:dy;
  if(delta<0)design_panel_selection=0;else if(delta>0)design_panel_selection=1;
  if(old!=design_panel_selection)port_unit_audio_effect(0x10002);
 }else if(design_is_popup()){
  int delta=dy?dy:dx;
  design_panel_selection=(unsigned)(((int)design_panel_selection+(int)count+delta)%(int)count);
 }else if(design_retail){
  unsigned old=design_panel_selection;
  design_panel_selection=port_design_retail_move(old,design_panel==DESIGN_PANEL_UNITS,count,dx,dy);
  /* The neutral page omits HQ: skip it horizontally or retain the
   * current selection if the vertical target is absent. */
  if(!design_palette_selectable(design_panel_selection))
   design_panel_selection=dx?port_design_retail_move(design_panel_selection,0,count,dx,0):old;
 }else design_panel_selection=port_design_palette_move(design_panel_selection,count,design_panel==DESIGN_PANEL_UNITS,dx,dy);
 if(!design_is_popup() && (pressed&(PAD_BUTTON_L|PAD_BUTTON_R|PAD_BUTTON_X|PAD_BUTTON_Y))){
  unsigned armies=design_palette_armies();
  design_palette_set_army((design_palette_army()+((pressed&(PAD_BUTTON_L|PAD_BUTTON_Y))?armies-1:1))%armies);
  if(design_transition)return DESIGN_STAY;
 }
 if(!design_is_popup() && !design_palette_selectable(design_panel_selection)){
  if(design_panel==DESIGN_PANEL_UNITS)design_panel_selection=dx<0?count-1:1;
  else design_panel_selection=dx<0?11:13;
 }
 return pressed&(PAD_BUTTON_A|PAD_BUTTON_START)?design_panel_confirm():DESIGN_STAY;
}


static void design_apply_pointer_tile(int x,int y)
{
 design_x=(unsigned)x;
 design_y=(unsigned)y;
 design_leave=0;
 design_use_tool();
}

static void design_stroke(int x,int y)
{
 int tile_x,tile_y;
 if(design_intro || design_transition || design_panel!=DESIGN_PANEL_NONE || y<DESIGN_TOOLBAR_HEIGHT ||
    !port_camera_screen_tile(x,y,design_width(),design_height(),&tile_x,&tile_y)){
  design_stroke_active=0;
  return;
 }

 int current_x=(int)design_x,current_y=(int)design_y;
 if(design_pointer_tool==-2 || design_pointer_tool==DESIGN_PICK_UNIT || design_pointer_tool==DESIGN_PICK_TERRAIN){
  design_x=(unsigned)tile_x;
  design_y=(unsigned)tile_y;
  return;
 }

 /* Mouse events can skip tiles. Walk the segment using the map grid. */
 int dx=abs(tile_x-current_x),dy=-abs(tile_y-current_y);
 int step_x=current_x<tile_x?1:-1,step_y=current_y<tile_y?1:-1;
 int error=dx+dy;
 while(current_x!=tile_x || current_y!=tile_y){
  int twice=error*2;
  if(twice>=dy){error+=dy;current_x+=step_x;}
  if(twice<=dx){error+=dx;current_y+=step_y;}
  design_apply_pointer_tile(current_x,current_y);
 }
}

static int design_click(int x,int y)
{
 design_stroke_active=0;
 if(design_return_release || design_transition || (design_panel==DESIGN_PANEL_NAME && frame-design_name_frame<32))return DESIGN_STAY;
 if(x<0 || x>=256 || y<0 || y>=192)return DESIGN_STAY;
 if(design_intro){design_guide_advance();return DESIGN_STAY;}
 if(design_no_data)return design_no_data_input();
 if(design_panel==DESIGN_PANEL_NAME){if(design_name_intro)return design_name_prompt_input();int key=port_design_name_hit(x,y);if(key>=0){design_name_cursor=(unsigned)key;
  if(key<PORT_NAME_KEYS)design_name_column=key%15;design_name_activate((unsigned)key);}return DESIGN_STAY;}
 if(design_panel==DESIGN_PANEL_HELP){if(x>=224 && y>=160)design_back_panel();else if(!design_retail || (x>=224 && y>=128 && y<160))design_panel_confirm();return DESIGN_STAY;}
 if(design_panel==DESIGN_PANEL_UNITS || design_panel==DESIGN_PANEL_TERRAIN){
  if(port_design_contains(design_palette_back,x,y)){
   design_show_panel(DESIGN_PANEL_NONE,0);return DESIGN_STAY;
  }
  unsigned active=design_palette_armies(),shown=design_retail?(design_panel==DESIGN_PANEL_UNITS?4:5):active;
  for(unsigned army=0;army<shown;++army){
   if(port_design_contains(design_army_button(army),x,y)){
    if(army<active)design_palette_set_army(army);
    else port_unit_audio_effect(0x10008); /* inactive draft slot */
    return DESIGN_STAY;
   }
  }
  unsigned count=design_panel_count();
  unsigned item=count;
 if(design_retail){
  for(unsigned i=0;i<count;++i)if(design_palette_selectable(i) &&
    port_design_contains(port_design_retail_entry(i,design_panel==DESIGN_PANEL_UNITS,count),x,y)){item=i;break;}
 }else item=port_design_palette_hit(x,y,design_panel==DESIGN_PANEL_UNITS,count);
  if(item<count && design_palette_selectable(item)){design_panel_selection=item;return design_panel_confirm();}
  return DESIGN_STAY;
 }
 if(design_panel==DESIGN_PANEL_CONFIRM){
  if(!design_confirm_ready()){if(frame-design_confirm_frame>=12)design_confirm_forced=1;return DESIGN_STAY;}
  int left=design_retail && design_confirm_parent!=DESIGN_PANEL_NAME?64:24;
  if(y>=168 && y<184 && x>=left && x<left+64){design_panel_selection=x<left+32?0:1;return design_panel_confirm();}
  return DESIGN_STAY;
 }
 if(design_is_popup()){
  for(unsigned row=0;row<design_panel_count();++row)if(port_design_contains(design_popup_row(row),x,y)){design_panel_selection=row;return design_panel_confirm();}
  /* The visible B/CANCEL control owns the cancel hit region. */
  if(!design_retail || (x>=112 && x<144 && y<16))design_back_panel();
  return DESIGN_STAY;
 }
 if(y<DESIGN_TOOLBAR_HEIGHT){
  if(port_design_toolbar_x(7,frame-design_toolbar_frame,0)!=224)return DESIGN_STAY;
  enum DesignToolbarButton button=(enum DesignToolbarButton)(x/32);
  if(button==DESIGN_MENU){
   design_open_toolbar_panel(DESIGN_PANEL_MENU,DESIGN_POPUP_FILE);
   return DESIGN_STAY;
  }
  if(!design_width() || design_invalid)return DESIGN_STAY;
  design_leave=0;
  design_panel=DESIGN_PANEL_NONE;
  if(button==DESIGN_UNIT_PALETTE){
   design_open_toolbar_panel(DESIGN_PANEL_UNITS,design_retail && !design_unit?1:design_unit);
  }else if(button==DESIGN_TERRAIN_PALETTE){
   unsigned brush=design_retail?design_retail_brush:design_brush;
   if(design_retail && !design_terrain_owner && brush==12)brush=13;
   design_open_toolbar_panel(DESIGN_PANEL_TERRAIN,brush);
  }else if(design_pointer_tool==(int)button){
   design_pointer_tool=-2;port_unit_audio_effect(0x10002);
  }else{design_choose_tool(button);port_unit_audio_effect(0x10001);}
  return DESIGN_STAY;
 }

 if(!design_width() || design_invalid)return DESIGN_STAY;
 int tile_x,tile_y;
 if(port_camera_screen_tile(x,y,design_width(),design_height(),&tile_x,&tile_y)){
  int picking=design_pointer_tool==DESIGN_PICK_UNIT || design_pointer_tool==DESIGN_PICK_TERRAIN;
  design_apply_pointer_tile(tile_x,tile_y);
  design_stroke_active=!picking;
 }
 return DESIGN_STAY;
}
