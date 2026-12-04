#ifndef PORT_BATTLE_MENU_H
#define PORT_BATTLE_MENU_H
#include <stdint.h>
int port_menu_active(void);
int port_menu_pointer_row(int x,int y);
void port_menu_choose_row(int row,int activate);
int port_menu_take_return(void);
void port_menu_open_unit(void);
void port_menu_open_factory(void);
void port_menu_open_destination(void);
void port_menu_open_attack(void);
void port_menu_open_battle(void);
void port_menu_input(void);
int port_menu_field_input(unsigned pressed);
int port_menu_delete_active(void);
int port_menu_draw_upper(uint32_t *);
int port_menu_co_preview_draw(uint32_t *,int,unsigned,unsigned,unsigned,unsigned,const uint8_t *,const uint8_t *);
int port_menu_attack_confirmation_active(void);
void port_battle_forecast_draw(uint32_t *pixels);
void port_battle_draw_field_hud(uint32_t *pixels,int dual_screen);
void port_menu_draw(uint32_t *pixels);
void port_battle_draw_terrain_frame(uint32_t *pixels);
void port_battle_draw_terrain_description(uint32_t *pixels,const char *description);
void port_ui_text(uint32_t *,int,int,const char *,uint32_t);
void port_menu_close(void);
#endif
