#include <stdio.h>
#include <string.h>
#include "game/terrain.h"
#include "game/map_data.h"
#include "game/design_map_edit.h"
#include "../runtime/design_terrain.h"
#define CHECK(x) do {if(!(x)){fprintf(stderr,"%d: %s\n",__LINE__,#x);return 1;}}while(0)
/* Synthetic fixtures, optionally replaced by a private ROM-derived fixture. */
s16 data_ov006_0236cadc[512],data_ov006_0236cedc[512];
static void fill(u16 *c,unsigned n,u16 value){for(unsigned i=0;i<n;++i)c[i]=value;}
int main(int argc,char **argv){
 u8 types[MAP_TILE_CODE_COUNT]={0};u16 cells[25];
 types[1]=TERRAIN_PLAIN;types[42]=TERRAIN_SEA;types[24]=types[57]=TERRAIN_RIVER;
 types[21]=types[22]=TERRAIN_BRIDGE;
 const u16 pipe[]={0x142,0x143,0x140,0x141,0x160,0x161,0x120,0x121,0x102,0x103};
 for(unsigned i=0;i<sizeof(pipe)/sizeof(*pipe);++i)types[pipe[i]]=TERRAIN_PIPE;
 types[0x162]=types[0x163]=TERRAIN_PIPE_SEAM;
 types[0xfc]=types[0xfd]=types[0x11c]=types[0x11d]=TERRAIN_SEA;
 fill(cells,9,1);
 CHECK(port_design_connected_cell(cells,types,3,3,1,1,TERRAIN_PIPE)==0x142);
 const unsigned a[]={3,1,5,7};const u16 expected[]={0x142,0x143,0x142,0x143};
 for(unsigned i=0;i<4;++i){cells[a[i]]=0x142;CHECK(port_design_connected_cell(cells,types,3,3,1,1,TERRAIN_PIPE)==expected[i]);cells[a[i]]=1;}
 cells[5]=cells[7]=0x142;CHECK(port_design_connected_cell(cells,types,3,3,1,1,TERRAIN_PIPE)==0x140);
 cells[3]=0x142;CHECK(port_design_connected_cell(cells,types,3,3,1,1,TERRAIN_PIPE)==0x142);
 fill(cells,9,1);CHECK(port_design_connected_cell(cells,types,3,3,1,1,TERRAIN_PIPE_SEAM)==-1);
 cells[4]=0x142;CHECK(port_design_connected_cell(cells,types,3,3,1,1,TERRAIN_PIPE_SEAM)==0x162);
 cells[3]=0x162;CHECK(port_design_connected_cell(cells,types,3,3,1,1,TERRAIN_PIPE_SEAM)==-1);
 fill(cells,9,42);
 cells[3]=cells[5]=1;CHECK(port_design_connected_cell(cells,types,3,3,1,1,TERRAIN_BRIDGE)==21);
 cells[3]=cells[5]=42;cells[1]=cells[7]=1;CHECK(port_design_connected_cell(cells,types,3,3,1,1,TERRAIN_BRIDGE)==22);
 cells[3]=1;CHECK(port_design_connected_cell(cells,types,3,3,1,1,TERRAIN_BRIDGE)==22); /* three land neighbours */
 cells[7]=42;CHECK(port_design_connected_cell(cells,types,3,3,1,1,TERRAIN_BRIDGE)==-1); /* corner rejected */
 cells[4]=1;CHECK(port_design_connected_cell(cells,types,3,3,1,1,TERRAIN_BRIDGE)==-1);
 fill(cells,9,42);cells[7]=22;CHECK(port_design_connected_cell(cells,types,3,3,1,1,TERRAIN_BRIDGE)==22);
 fill(cells,9,1);cells[4]=24;cells[1]=24;CHECK(port_design_connected_cell(cells,types,3,3,1,1,TERRAIN_BRIDGE)==21);
 fill(cells,9,1);
 data_ov006_0236cadc[511]=24;CHECK(port_design_connected_cell(cells,types,3,3,1,1,TERRAIN_RIVER)==24);
 data_ov006_0236cedc[511]=0x4000|57;cells[3]=24;data_ov006_0236cedc[32]=0x4000|57;
 CHECK(port_design_connected_cell(cells,types,3,3,1,1,TERRAIN_RIVER)==57);
 data_ov006_0236cedc[511]=-1;CHECK(port_design_connected_cell(cells,types,3,3,1,1,TERRAIN_RIVER)==-1);
 cells[4]=42;CHECK(port_design_connected_cell(cells,types,3,3,1,1,TERRAIN_RIVER)==-1);
 cells[4]=0xffff;CHECK(port_design_connected_cell(cells,types,3,3,1,1,TERRAIN_RIVER)==-1);
 CHECK(port_design_connected_cell(cells,types,3,3,3,1,TERRAIN_PIPE)==-1);
 CHECK(port_design_connected_cell(cells,types,31,3,1,1,TERRAIN_PIPE)==-1);
 fill(cells,9,1);cells[4]=cells[5]=0x143;port_design_refit_connections(cells,types,3,3,1,1);
 CHECK(cells[4]==0x120 && cells[5]==0x121 && cells[0]==1 && cells[8]==1);
 fill(cells,25,1);cells[11]=0x120;cells[12]=0x142;cells[13]=0x121;
 port_design_refit_connections(cells,types,5,5,2,2);CHECK(cells[12]==0x142);
 cells[12]=0x162;port_design_refit_connections(cells,types,5,5,2,2);CHECK(cells[12]==0x162);
 cells[11]=1;port_design_refit_connections(cells,types,5,5,1,2);CHECK(cells[12]==0x120);
 CHECK(port_design_is_river_mouth(0xfc) && port_design_is_river_mouth(0x11d) && !port_design_is_river_mouth(42));
 /* Refresh differs from placement: zero leaves the existing cell, a
  * positive raw piece is stored, and a negative piece becomes plain. */
 memset(data_ov006_0236cedc,0,sizeof data_ov006_0236cedc);
 fill(cells,25,1);cells[11]=24;cells[12]=57;cells[13]=24;
 port_design_refit_connections(cells,types,5,5,2,1);
 CHECK(cells[11]==24 && cells[12]==57 && cells[13]==24);
 data_ov006_0236cedc[40]=24;
 port_design_refit_connections(cells,types,5,5,2,1);CHECK(cells[12]==24);
 data_ov006_0236cedc[40]=-1;data_ov006_0236cedc[0]=-1;
 port_design_refit_connections(cells,types,5,5,2,1);
 CHECK(cells[11]==1 && cells[12]==1 && cells[13]==1 && cells[0]==1 && cells[24]==1);
 memset(data_ov006_0236cedc,0,sizeof data_ov006_0236cedc);
 /* Exhaustive 4-neighbour combinations of straight, corner, seam and end
  * pieces. No result may escape the 9-bit cell range; unrelated corners stay intact. */
 const u16 neighbors[]={1,0x142,0x143,0x140,0x141,0x160,0x161,0x162,0x163,0x120,0x121,0x102,0x103};
 unsigned combinations=0;
 for(unsigned i=0;i<13;++i)for(unsigned j=0;j<13;++j)for(unsigned k=0;k<13;++k)for(unsigned l=0;l<13;++l){
  fill(cells,9,1);cells[3]=neighbors[i];cells[5]=neighbors[j];cells[1]=neighbors[k];cells[7]=neighbors[l];
  int c=port_design_connected_cell(cells,types,3,3,1,1,TERRAIN_PIPE);CHECK(c>=0 && c<MAP_TILE_CODE_COUNT && MAP_CELL_IS_PIPE(c));
  cells[4]=(u16)c;port_design_refit_connections(cells,types,3,3,1,1);
  for(unsigned n=0;n<9;++n)CHECK(cells[n]<MAP_TILE_CODE_COUNT);
  CHECK(cells[0]==1 && cells[2]==1 && cells[6]==1 && cells[8]==1);++combinations;
 }
 if(argc>1){FILE *f=fopen(argv[1],"rb");CHECK(f);
  CHECK(fread(data_ov006_0236cadc,2,512,f)==512 && fread(data_ov006_0236cedc,2,512,f)==512 && fread(types,1,sizeof types,f)==sizeof types && fgetc(f)==EOF);fclose(f);
  CHECK(types[0xfc]==TERRAIN_SEA && types[0x120]==TERRAIN_PIPE && types[0x162]==TERRAIN_PIPE_SEAM);
  fill(cells,9,1);CHECK(port_design_connected_cell(cells,types,3,3,1,1,TERRAIN_RIVER)==57);
  fill(cells,25,42);cells[11]=1;cells[12]=57;cells[13]=57;
  port_design_refit_connections(cells,types,5,5,2,2);
  CHECK(cells[14]==0xfd); /* river flows into the open sea */
  cells[13]=42;cells[12]=42;port_design_refit_connections(cells,types,5,5,3,2);
  CHECK(!port_design_is_river_mouth(cells[14]));
  puts("ROM-derived river and terrain lookup fixture passed");
 }
 printf("Design connected-terrain tests passed (%u pipe combinations)\n",combinations);return 0;
}
