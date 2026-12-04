/* Clip GX camera-space quads before perspective division. Texture coordinates
 * are interpolated in homogeneous space; the rasterizer divides by w later. */
#include "camera_clip.h"
#include <string.h>
static double distance(const PortCameraClipVertex *v,unsigned plane){
 const PortCameraVertex *p=&v->p;
 switch(plane){case 0:return p->clip_x+p->w;case 1:return p->w-p->clip_x;case 2:return p->clip_y+p->w;case 3:return p->w-p->clip_y;case 4:return p->clip_z+p->w;default:return p->w-p->clip_z;}
}
static PortCameraClipVertex edge(const PortCameraClipVertex *a,const PortCameraClipVertex *b,double t){
 PortCameraClipVertex o={0};
 o.p.clip_x=a->p.clip_x+(b->p.clip_x-a->p.clip_x)*t;
 o.p.clip_y=a->p.clip_y+(b->p.clip_y-a->p.clip_y)*t;
 o.p.clip_z=a->p.clip_z+(b->p.clip_z-a->p.clip_z)*t;
 o.p.w=a->p.w+(b->p.w-a->p.w)*t;
 o.u=a->u+(b->u-a->u)*t;o.v=a->v+(b->v-a->v)*t;return o;
}
unsigned port_camera_clip_quad(const PortCameraVertex in[4],PortCameraClipVertex out[PORT_CAMERA_CLIP_VERTICES]){
 static const double uv[4][2]={{1,1},{1,0},{0,0},{0,1}};
 PortCameraClipVertex a[PORT_CAMERA_CLIP_VERTICES],b[PORT_CAMERA_CLIP_VERTICES];unsigned count=4;
 for(unsigned i=0;i<4;++i)a[i]=(PortCameraClipVertex){in[i],uv[i][0],uv[i][1]};
 for(unsigned plane=0;plane<6 && count;++plane){unsigned next=0;
  for(unsigned i=0;i<count;++i){const PortCameraClipVertex *prev=&a[(i+count-1)%count],*cur=&a[i];double da=distance(prev,plane),db=distance(cur,plane);
   if((da<0)!=(db<0)){if(next==PORT_CAMERA_CLIP_VERTICES)return 0;b[next++]=edge(prev,cur,da/(da-db));}
   if(db>=0){if(next==PORT_CAMERA_CLIP_VERTICES)return 0;b[next++]=*cur;}
  }
  count=next;memcpy(a,b,count*sizeof(*a));
 }
 for(unsigned i=0;i<count;++i){if(a[i].p.w<=0)return 0;a[i].p.x=128+128*a[i].p.clip_x/a[i].p.w;a[i].p.y=96-96*a[i].p.clip_y/a[i].p.w;out[i]=a[i];}
 return count;
}
