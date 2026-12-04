#!/usr/bin/env python3
"""Compare every indexed battle clip with deterministic source-resolution captures.
Requires ffmpeg, Pillow and NumPy. Diagnostics do not certify pixel equality.
First run awds_cutscene_checks --reference-case N for each catalogued index.
"""
import argparse,csv,json,subprocess
from pathlib import Path
import numpy as np
from PIL import Image,ImageDraw

def signals(a):
    r,g,b=a.astype(np.int16).transpose(2,0,1)
    # Exclude CO/HP panels; air units use the upper part of their viewport.
    return np.array([((r>225)&(g>185)&(b<130))[60:175].sum(),
                     ((b-r>25)&(b-g>15))[65:175].sum(),
                     ((r-g>55)&(r-b>55))[60:175].sum()],dtype=float)

def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('--video',type=Path,required=True);p.add_argument('--catalog',type=Path,default=Path('ports/audit/reference-battle-cases.json'))
    p.add_argument('--native-dir',type=Path,default=Path('build/native'));p.add_argument('--work-dir',type=Path,required=True);p.add_argument('--output',type=Path,required=True)
    a=p.parse_args();catalog=json.loads(a.catalog.read_text());results=[];a.work_dir.mkdir(parents=True,exist_ok=True)
    for c in catalog['cases']:
        n=c['index'];folder=a.work_dir/f'original-{n:02}';folder.mkdir(exist_ok=True)
        # Frame-select avoids imprecise seeking at compressed keyframes.
        if len(list(folder.glob('*.png')))!=c['last']-c['first']+1:
            subprocess.run(['ffmpeg','-v','error','-y','-i',str(a.video),'-vf',f"select=between(n\\,{c['first']}\\,{c['last']}),crop=662:498:0:498,scale=256:192:flags=neighbor",'-fps_mode','passthrough',str(folder/'%04d.png')],check=True)
        originals=[np.asarray(Image.open(f).convert('RGB')) for f in sorted(folder.glob('*.png'))]
        events=list(csv.DictReader((a.native_dir/f'reference-case-{n:02}.csv').open()))
        native=[np.asarray(Image.open(a.native_dir/f"reference-case-{n:02}-{int(row['frame']):03}.ppm").convert('RGB')) for row in events]
        if not originals or not native:raise ValueError(f'Incomplete case {n}')
        rs=np.array([signals(x) for x in originals]);ns=np.array([signals(x) for x in native]);candidates=[]
        for lag in range(-90,91):
            lo=max(20,lag);hi=min(len(originals)-15,len(native)+lag)
            if hi-lo<90:continue
            x=rs[lo:hi];y=ns[lo-lag:hi-lag];valid=(x.std(0)>25)&(y.std(0)>25)
            if not valid.any():continue
            score=float(np.mean([np.corrcoef(x[:,j],y[:,j])[0,1] for j in np.where(valid)[0]]))
            if np.isfinite(score):candidates.append((score,lag))
        candidates.sort(reverse=True);lag=candidates[0][1] if candidates else 0
        events=list(csv.DictReader((a.native_dir/f'reference-case-{n:02}.csv').open()))
        changes={}
        for key in ('launches','arrivals','shot_cues','dead','flash'):
            old=0;changes[key]=[]
            for row in events:
                v=int(row[key])
                if v!=old:changes[key].append([int(row['frame']),v]);old=v
        shot=changes['shot_cues'] or changes['launches'];first=shot[0][0] if shot else len(native)//2
        sample=sorted(set([40,max(0,first-12),first,first+10,first+30,min(len(native)-1,first+70)]))
        sheet=Image.new('RGB',(256*len(sample),416),'#202020');d=ImageDraw.Draw(sheet)
        for col,i in enumerate(sample):
            j=min(len(originals)-1,max(0,i+lag));i=min(len(native)-1,i)
            d.text((col*256+4,2),f"{n:02} {c['name']} ref {j}",fill='white');sheet.paste(Image.fromarray(originals[j]),(col*256,18))
            d.text((col*256+4,211),f'native {i}; lag {lag}',fill='white');sheet.paste(Image.fromarray(native[i]),(col*256,228))
        sheet.save(a.work_dir/f'comparison-{n:02}.png')
        impact=changes['arrivals'] or changes['flash'] or changes['dead']
        hit=impact[0][0] if impact else first+80
        impact_samples=[max(0,hit-5),hit,hit+12,hit+28,hit+48,len(native)-1]
        sheet=Image.new('RGB',(1536,416),'#202020');d=ImageDraw.Draw(sheet)
        for col,i in enumerate(impact_samples):
            i=min(len(native)-1,i);j=min(len(originals)-1,max(0,i+lag))
            d.text((col*256+4,2),f"{n:02} {c['name']} ref {j}",fill='white');sheet.paste(Image.fromarray(originals[j]),(col*256,18))
            d.text((col*256+4,211),f'native {i}; impact / exit',fill='white');sheet.paste(Image.fromarray(native[i]),(col*256,228))
        sheet.save(a.work_dir/f'impact-{n:02}.png')
        with (a.work_dir/f'metrics-{n:02}.csv').open('w',newline='') as f:
            w=csv.writer(f);w.writerow(['frame','reference_yellow','reference_blue','reference_red','native_yellow','native_blue','native_red'])
            for i in range(max(len(rs),len(ns))):w.writerow([i,*(rs[i] if i<len(rs) else ['']*3),*(ns[i] if i<len(ns) else ['']*3)])
        result={'index':n,'name':c['name'],'reference_frames':len(originals),'native_frames':len(native),'candidate_lag':lag,'candidate_signal_correlation':candidates[0][0] if candidates else None,'native_event_changes':changes,'comparison_sheet':f'comparison-{n:02}.png','status':'captured; manual review required'}
        results.append(result);print(f"case {n:02}: {len(originals)}/{len(native)} frames, candidate lag {lag}",flush=True)
    out={'reference_sha256':catalog['reference_sha256'],'lag_definition':'reference[i+lag] versus native[i]','limits':catalog['limits']+['Colour-count correlation is a diagnostic alignment candidate, not pixel equality or proof of event timing.','Beginning/end include different scene transition boundaries.'],'cases':results}
    a.output.parent.mkdir(parents=True,exist_ok=True);a.output.write_text(json.dumps(out,indent=2)+'\n')
if __name__=='__main__':main()
