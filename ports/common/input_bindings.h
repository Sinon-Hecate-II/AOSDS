#ifndef AWDS_INPUT_BINDINGS_H
#define AWDS_INPUT_BINDINGS_H
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* DS button order matches KEYINPUT bits 0..11. Swap is host-only. Keyboard
 * values are SDL2 physical scancodes; pad values are SDL2 mapped button IDs
 * 0..20 or our digital axis directions 21..30. Never store in game saves. */
#define AWDS_INPUT_ENV "AWDS_INPUT_BINDINGS"
#define AWDS_INPUT_TEXT_SIZE 256
enum { INPUT_A, INPUT_B, INPUT_SELECT, INPUT_START, INPUT_RIGHT, INPUT_LEFT,
       INPUT_UP, INPUT_DOWN, INPUT_R, INPUT_L, INPUT_X, INPUT_Y, INPUT_SWAP, INPUT_COUNT };
enum { PAD_LX_NEG=21, PAD_LX_POS, PAD_LY_NEG, PAD_LY_POS, PAD_RX_NEG, PAD_RX_POS,
       PAD_RY_NEG, PAD_RY_POS, PAD_LT, PAD_RT, INPUT_PAD_COUNT };
typedef struct InputBindings { int key[INPUT_COUNT], pad[INPUT_COUNT]; int controller_enabled; } InputBindings;
static const char *const input_action_names[INPUT_COUNT]={"A","B","Select","Start","Right","Left","Up","Down","R","L","X","Y","Swap screens"};
static inline InputBindings input_defaults(void){
 return (InputBindings){{29,27,19,40,79,80,82,81,8,20,6,28,43},
                        {0,1,4,6,14,13,11,12,10,9,2,3,8},1};
}
/* Escape quits and M mutes; leave these host shortcuts reserved. */
static inline int input_key_valid(int k){return k>=4 && k<512 && k!=41 && k!=16;}
static inline int input_pad_valid(int p){return p>=0 && p<INPUT_PAD_COUNT && p!=5;}
static inline int input_equal(const InputBindings *a,const InputBindings *b){
 return a->controller_enabled==b->controller_enabled && !memcmp(a->key,b->key,sizeof a->key) && !memcmp(a->pad,b->pad,sizeof a->pad);
}
/* A conflicting binding swaps the previous primary assignment. This keeps all
 * actions reachable without silently assigning one press to two DS buttons. */
static inline int input_rebind(InputBindings *b,int action,int pad,int value){
 if(action<0 || action>=INPUT_COUNT || !(pad?input_pad_valid(value):input_key_valid(value)))return 0;
 int *v=pad?b->pad:b->key;
 for(int i=0;i<INPUT_COUNT;i++)if(i!=action && v[i]==value){v[i]=v[action];break;}
 v[action]=value;return 1;
}
static inline void input_format(char out[AWDS_INPUT_TEXT_SIZE],const InputBindings *b){
 int n=snprintf(out,AWDS_INPUT_TEXT_SIZE,"1,%d",b->controller_enabled);
 for(int i=0;i<INPUT_COUNT;i++)n+=snprintf(out+n,AWDS_INPUT_TEXT_SIZE-n,",%d,%d",b->key[i],b->pad[i]);
}
/* All-or-nothing parser, including duplicate/range checks. Older settings with
 * no Input section use defaults. Invalid/truncated values never partially load. */
static inline int input_parse(const char *s,InputBindings *out){
 if(!s || strlen(s)>=AWDS_INPUT_TEXT_SIZE)return 0;
 InputBindings tmp=input_defaults();
 for(int i=0;i<2+2*INPUT_COUNT;i++){
  if(*s<'0'||*s>'9')return 0;
  char *end;long v=strtol(s,&end,10);
  if(v<0 || v>511 || (*end!=(i==1+2*INPUT_COUNT?'\0':',')))return 0;
  if(i==0){if(v!=1)return 0;}
  else if(i==1){if(v>1)return 0;tmp.controller_enabled=(int)v;}
  else if(i%2==0){if(!input_key_valid((int)v))return 0;tmp.key[(i-2)/2]=(int)v;}
  else {if(!input_pad_valid((int)v))return 0;tmp.pad[(i-3)/2]=(int)v;}
  s=end+1;
 }
 for(int i=0;i<INPUT_COUNT;i++)for(int j=0;j<i;j++)if(tmp.key[i]==tmp.key[j]||tmp.pad[i]==tmp.pad[j])return 0;
 *out=tmp;return 1;
}
static inline int input_key_down(const uint8_t *keys,int count,int k){return keys && k>=0 && k<count && keys[k];}
/* Keep historical Space/PageDown/PageUp aliases only for unchanged primaries,
 * and only when the alias has not explicitly been assigned elsewhere. */
static inline int input_keyboard_action(const InputBindings *b,const uint8_t *keys,int count,int a){
 if(input_key_down(keys,count,b->key[a]))return 1;
 int alt=a==INPUT_A&&b->key[a]==29?44:a==INPUT_X&&b->key[a]==6?78:a==INPUT_Y&&b->key[a]==28?75:-1;
 if(alt<0)return 0;
 for(int i=0;i<INPUT_COUNT;i++)if(b->key[i]==alt)return 0;
 return input_key_down(keys,count,alt);
}
static inline int input_pad_action(const InputBindings *b,uint32_t state,int a){
 if(!b->controller_enabled)return 0;
 if(state & (UINT32_C(1)<<b->pad[a]))return 1;
 /* Default D-pad bindings also accept the left stick unless explicitly used
  * by another action. This is a digital DS pad, not analog movement. */
 int alt=a==INPUT_RIGHT&&b->pad[a]==14?PAD_LX_POS:a==INPUT_LEFT&&b->pad[a]==13?PAD_LX_NEG:
         a==INPUT_UP&&b->pad[a]==11?PAD_LY_NEG:a==INPUT_DOWN&&b->pad[a]==12?PAD_LY_POS:-1;
 if(alt<0)return 0;
 for(int i=0;i<INPUT_COUNT;i++)if(b->pad[i]==alt)return 0;
 return (state & (UINT32_C(1)<<alt))!=0;
}
static inline uint16_t input_ds_bits(const InputBindings *b,const uint8_t *keys,int count,uint32_t state){
 uint16_t bits=0;
 for(int a=0;a<INPUT_SWAP;a++)if(input_keyboard_action(b,keys,count,a)||input_pad_action(b,state,a))bits|=(uint16_t)(1u<<a);
 return bits;
}
/* Hysteresis: press above 50%, release below 37.5%. Avoid jitter at the threshold. */
static inline uint32_t input_axis_bits(uint32_t old,int axis,int value){
 int pos=axis<4?PAD_LX_POS+axis*2:PAD_LT+axis-4;
 int neg=pos-1;
 uint32_t p=UINT32_C(1)<<pos,n=axis<4?UINT32_C(1)<<neg:0;
 uint32_t r=0;
 if(value>=(old&p?12288:16384))r|=p;
 if(n && value<=-(old&n?12288:16384))r|=n;
 return r;
}
static inline const char *input_pad_name(int p){
 static const char *const names[]={"A / Cross","B / Circle","X / Square","Y / Triangle","Back / Share","Guide","Start / Options","L3","R3","LB / L1","RB / R1","D-pad Up","D-pad Down","D-pad Left","D-pad Right","Misc","Paddle 1","Paddle 2","Paddle 3","Paddle 4","Touchpad","Left stick Left","Left stick Right","Left stick Up","Left stick Down","Right stick Left","Right stick Right","Right stick Up","Right stick Down","LT / L2","RT / R2"};
 return p>=0&&p<INPUT_PAD_COUNT?names[p]:"Unknown";
}
#endif
