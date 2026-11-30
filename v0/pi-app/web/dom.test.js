import test from 'node:test';import assert from 'node:assert/strict';import {readFileSync} from 'node:fs';
for(const [htmlName,jsName] of [['index.html','app.js'],['touchscreen.html','touchscreen.js']]){
 test(`${jsName}: every literal DOM ID exists once in its paired screen`,()=>{
  const html=readFileSync(new URL(htmlName,import.meta.url),'utf8'),js=readFileSync(new URL(jsName,import.meta.url),'utf8');
  const ids=[...html.matchAll(/\bid="([^"]+)"/g)].map(m=>m[1]);
  assert.equal(new Set(ids).size,ids.length,'Markup contains duplicate IDs');
  const used=new Set([...js.matchAll(/\$\(['"]([^'"]+)['"]\)/g)].map(m=>m[1]));
  for(const id of used)assert.ok(ids.includes(id),`${jsName} references missing #${id} in ${htmlName}`);
 });
}
