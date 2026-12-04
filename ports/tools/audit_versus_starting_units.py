#!/usr/bin/env python3
"""Report original two/three/four-player playlist unit lists, without filtering by playlist."""
from pathlib import Path
import hashlib,json,re
ROOT=Path(__file__).resolve().parents[2]
def main():
 rows=[]
 for path in sorted(list((ROOT/'extracted/AWRE/assets/maps/versus').glob('*.yaml'))+list((ROOT/'extracted/AWRE/assets/maps/warroom').glob('*.yaml'))):
  text=path.read_text();header=text.split('tiles:')[0]
  players=int(re.search(r'playerCount: (\d+)',header)[1]);category=int(re.search(r'mapCase: (\d+)',header)[1])
  if path.parent.name=='warroom':category=7
  if players not in (2,3,4) or category not in (2,3,4,5,6,7):continue
  count=len(re.findall(r'type: UNIT_\w+',text))
  rows.append({'id':int(path.name[:3],16),'players':players,'name':path.stem[4:],'playlist':{2:'Classic',3:'2 COs',4:'Pre-Deployed',5:'3 COs',6:'4 COs',7:'War Room'}[category],'original_starting_units':count,'source':str(path.relative_to(ROOT)),'sha256':hashlib.sha256(path.read_bytes()).hexdigest()})
 if len(rows)!=187:raise ValueError('Expected 187 supported original Versus/War Room maps')
 report={'maps':rows,'classic_with_starting_units':[r['id'] for r in rows if r['playlist']=='Classic' and r['original_starting_units']],'policy':'Use original MapHeader.units; never infer an empty roster from playlist category. No synthetic HQ infantry in playable entry paths.'}
 output=ROOT/'ports/audit/versus-starting-units.json';output.write_text(json.dumps(report,indent=2)+'\n');print(f'Audited {len(rows)} source maps; Classic starting-unit exceptions: '+str(report['classic_with_starting_units']))
if __name__=='__main__':main()
