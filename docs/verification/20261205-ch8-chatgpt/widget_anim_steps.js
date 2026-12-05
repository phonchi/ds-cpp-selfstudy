const fs=require('fs'); const html=fs.readFileSync(process.argv[2],'utf8');
const ba=html.match(/function buildAdjacency[\s\S]*?\n}\n/)[0];
const cfg=html.match(/const dijGraphConfig = [\s\S]*?\n};\n/)[0];
const gen=html.match(/class DijkstraController \{[\s\S]*?\n  applyStep/)[0].replace(/\n  applyStep$/,'\n}');
eval(ba+cfg+gen+';globalThis.DC=DijkstraController;globalThis.CFG=dijGraphConfig;');
const lines=[...html.matchAll(/data-l="(\d+)"/g)];
const panel=html.match(/id="dijCode">([\s\S]*?)<\/div>/)[1];
const dl=new Set([...panel.matchAll(/data-l="(\d+)"/g)].map(m=>+m[1]));
for (const s of Object.keys(CFG.vertices)) {
  const c=new DC(); c.generate(s); const last=c.steps[c.steps.length-1];
  const kinds={}; let bad=0;
  for (const st of c.steps){kinds[st.kind]=(kinds[st.kind]||0)+1; if(st.codeLine!=null&&!dl.has(st.codeLine))bad++;}
  console.log(s, JSON.stringify(last.dist), JSON.stringify(last.prev), JSON.stringify(kinds), 'badLines', bad);
}
