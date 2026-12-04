/* Exercise the real front-end clock, original callbacks and OAM transport. */
static int campaign_effects_checks(void){
 PortCampaignEffectsInfo before,after;u32 saved_top[256*192];unsigned entered[2]={0},exited[2]={0},moving[2]={0};
 CHECK(!port_front_init());CHECK(port_front_campaign_preview(1));u32 rng=gRngState;
 port_front_campaign_effects(&before);CHECK(before.state[0]==2 && before.state[1]==2 && before.step==1);
 for(unsigned t=0;t<1600;++t){
  port_front_campaign_effects(&before);CHECK(!port_front_draw(pixels));port_front_campaign_effects(&after);
  for(unsigned k=0;k<2;++k){
   if(before.state[k]==0){++entered[k];if(k==0){CHECK(after.x[k]==-16+56);CHECK(after.y[k]>=112+48 && after.y[k]<=208+48);}else {CHECK(after.x[k]>=56 && after.x[k]<=56+128);CHECK(after.y[k]==192+48);}}
   if(before.state[k]==1){++moving[k];int dx=k?((before.step&3)==3):((before.step&1)!=0),dy=k?((before.step&1)?0:-1):((before.step&3)==2?-1:0);CHECK(after.x[k]==before.x[k]+dx && after.y[k]==before.y[k]+dy);if(after.state[k]==2){++exited[k];CHECK(after.wait[k]>=30 && after.wait[k]<=128);}}
  }
  if(t==240)dump("build/native/campaign-ambient-sprites.ppm");
 }
 CHECK(entered[0]>=2 && entered[1]>=2 && exited[0]>=1 && exited[1]>=1 && moving[0]>400 && moving[1]>400);CHECK(gRngState==rng);
 CHECK(!port_front_draw_top(pixels));memcpy(saved_top,pixels,sizeof(saved_top));port_front_campaign_effects(&before);
 CHECK(!port_front_draw_top(pixels));port_front_campaign_effects(&after);CHECK(!memcmp(&before,&after,sizeof(before)) && !memcmp(saved_top,pixels,sizeof(saved_top)));
 port_front_campaign_return(0);port_front_campaign_effects(&after);CHECK(!after.burst_count && !after.arrival_count && !after.return_stage);
 /* A victory runs the source clear callbacks at 0,24,48, waits until the
  * original FREE command, scrolls, then waits for the arrival sprite. */
 CHECK(port_front_campaign_preview(1));port_front_campaign_return(1);unsigned saw[9]={0},guard=0;
 do{CHECK(!port_front_draw(pixels));port_front_campaign_effects(&after);CHECK(++guard<1200);CHECK(after.done_mask&1);CHECK(after.burst_count<=3 && after.arrival_count<=1);
  if(after.return_stage && after.return_stage<6){int x,y;port_front_campaign_view(&x,&y);CHECK(x==56 && y==48);}
  if(after.return_stage<=8)++saw[after.return_stage];
  if(after.return_stage==4){CHECK(after.burst_count==(after.return_age<24?1u:after.return_age<48?2u:3u));if(after.return_age==56)dump("build/native/campaign-clear-bursts.ppm");}
  if(after.return_stage==7 && after.return_age==12)dump("build/native/campaign-next-arrival.ppm");
  if(after.return_stage==2 && after.return_age==30)dump("build/native/campaign-mission-clear-callout.ppm");
 }while(port_front_campaign_transition());
 for(unsigned i=1;i<=8;++i){CHECK(saw[i]);}
 CHECK(after.burst_count==3 && after.arrival_count==1 && !after.pending && port_front_campaign_mission()==1);CHECK(gRngState==rng);
 port_front_campaign_return(0);port_front_campaign_effects(&after);CHECK(!after.return_stage && !after.burst_count && (after.done_mask&1));
 CHECK(port_front_campaign_preview(1));port_front_campaign_return(1);for(unsigned t=0;t<40;++t)CHECK(!port_front_draw(pixels));
 port_front_input(0);port_front_input(PAD_BUTTON_B);CHECK(port_front_screen()==PORT_FRONT_MODES);port_front_campaign_effects(&after);CHECK(!after.return_stage && !after.queued);port_front_input(0);
 port_front_close();puts("PASS: original ambient crossing states, diagonal steps, repeat waits and animation transport; cosmetic RNG isolation; victory-only three staggered mission-clear bursts, completed markers, delayed scroll/arrival, lifecycle reset and render-pure top screen");return 0;
}
