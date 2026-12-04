#include "../common/input_bindings.h"
#define CHECK(c) do{if(!(c)){fprintf(stderr,"line %d: %s\n",__LINE__,#c);return 1;}}while(0)
int main(void){
 InputBindings b=input_defaults(),old=b,c=b;
 char text[AWDS_INPUT_TEXT_SIZE];uint8_t keys[512]={0};
 input_format(text,&b);CHECK(input_parse(text,&c)&&input_equal(&b,&c));
 CHECK(!input_parse(NULL,&c)&&input_equal(&b,&c));CHECK(!input_parse("1,1,29",&c));CHECK(!input_parse("2,1",&c));
 CHECK(!input_rebind(&b,INPUT_A,0,41));CHECK(!input_rebind(&b,INPUT_A,0,16));CHECK(!input_rebind(&b,INPUT_A,1,5));
 for(int a=0;a<INPUT_SWAP;a++){keys[b.key[a]]=1;CHECK(input_ds_bits(&b,keys,512,0)==(1u<<a));keys[b.key[a]]=0;CHECK(input_ds_bits(&b,keys,512,1u<<b.pad[a])==(1u<<a));}
 keys[44]=1;keys[75]=1;keys[78]=1;CHECK(input_ds_bits(&b,keys,512,0)==((1u<<INPUT_A)|(1u<<INPUT_X)|(1u<<INPUT_Y)));memset(keys,0,sizeof keys);
 CHECK(input_ds_bits(&b,keys,512,1u<<PAD_LX_NEG)==(1u<<INPUT_LEFT));
 CHECK(input_ds_bits(&b,keys,512,1u<<b.pad[INPUT_SWAP])==0);
 CHECK(input_pad_action(&b,1u<<8,INPUT_SWAP));
 CHECK(input_rebind(&b,INPUT_A,0,27));CHECK(b.key[INPUT_B]==29 && b.key[INPUT_A]==27);
 CHECK(input_rebind(&b,INPUT_SWAP,1,0));CHECK(b.pad[INPUT_A]==8&&b.pad[INPUT_SWAP]==0);
 CHECK(input_rebind(&b,INPUT_R,0,44));keys[44]=1;CHECK(input_ds_bits(&b,keys,512,0)==(1u<<INPUT_R));
 b=old;CHECK(input_rebind(&b,INPUT_L,1,PAD_LX_NEG));CHECK(input_ds_bits(&b,NULL,0,1u<<PAD_LX_NEG)==(1u<<INPUT_L));
 b.controller_enabled=0;CHECK(input_ds_bits(&b,NULL,0,UINT32_MAX)==0);
 input_format(text,&b);CHECK(input_parse(text,&c)&&input_equal(&b,&c));
 strcat(text,",0");CHECK(!input_parse(text,&c)&&input_equal(&b,&c));
 c=old;c.key[INPUT_B]=c.key[INPUT_A];input_format(text,&c);CHECK(!input_parse(text,&b));
 CHECK(input_axis_bits(0,0,16383)==0);CHECK(input_axis_bits(0,0,16384)==(1u<<PAD_LX_POS));
 CHECK(input_axis_bits(1u<<PAD_LX_POS,0,13000)==(1u<<PAD_LX_POS));CHECK(!input_axis_bits(1u<<PAD_LX_POS,0,12000));
 CHECK(input_axis_bits(0,3,-32768)==(1u<<PAD_RY_NEG));CHECK(input_axis_bits(0,4,20000)==(1u<<PAD_LT));CHECK(input_axis_bits(0,4,-32768)==0);
 CHECK(!input_ds_bits(&old,keys,4,0));
 puts("Input binding defaults, validation, conflicts, legacy aliases, digital axes, disable and persistence passed.");return 0;
}
