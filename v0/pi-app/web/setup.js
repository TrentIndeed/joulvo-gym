const $=id=>document.getElementById(id);
let token=sessionStorage.getItem('kinetiq-token')||'', clientId=crypto.randomUUID(), owned=false, online=false, busy=false, starting=false, stopRequested=false;
async function api(path,body){
  const r=await fetch('/api/'+path,{method:body===undefined?'GET':'POST',headers:{Authorization:`Bearer ${token}`,...(body===undefined?{}:{'Content-Type':'application/json'})},body:body===undefined?undefined:JSON.stringify(body),signal:AbortSignal.timeout(3000)});
  const d=await r.json();if(!r.ok)throw Error(d.error||'Request failed');return d;
}
async function act(fn){$('setup-error').textContent='';try{await fn();}catch(e){$('setup-error').textContent=e.message;}}
const command=action=>api('command',{action,clientId});
async function poll(){
  if(busy)return;busy=true;
  try{
    const s=await api('state');online=true;owned=s.owner===clientId&&['arming','running'].includes(s.state);
    $('setup-status').textContent=`${s.transport} · ${s.state}${s.fault?' · '+s.fault:''}`;
    document.body.classList.toggle('setup-running',owned);
    const x=s.setup||{};
    $('home-status').textContent=x.homing?`Finding zero: reeling in slowly, ${(x.homeTravelM||0).toFixed(3)} m so far.`:x.referenced?'Zero set at the exit.':s.fault?'No zero. Reset after inspection, then Find zero again.':'No zero yet.';
    $('home').textContent=x.homing?'Finding zero…':x.referenced?'Find zero again':'Find zero';
    $('home').disabled=starting||s.state!=='disarmed'||!x.feedbackFresh||!x.homingEnabled;
    $('capture').disabled=s.transport!=='serial'||s.state!=='disarmed'||!x.feedbackFresh||!x.referenced;
  }catch(e){online=owned=false;$('setup-status').textContent=e.message;for(const id of ['home','capture'])$(id).disabled=true;}
  finally{busy=false;}
}
$('home').onclick=()=>act(async()=>{if(starting)return;starting=true;stopRequested=false;
  try{await command('home');if(stopRequested)await command('stop');else owned=true;}
  catch(e){owned=false;await command('stop').catch(()=>{});throw e;}
  finally{starting=false;await poll();}
});
$('stop').onclick=()=>act(async()=>{stopRequested=true;owned=false;await command('stop');await poll();});
$('reset').onclick=()=>act(async()=>{await command('reset');await poll();});
$('capture').onclick=()=>act(async()=>{const p=await api('v2/capture-start',{});$('home-status').textContent=`Saved engagement offset: ${p.startM.toFixed(3)} m`;});
$('scale-form').onsubmit=e=>{e.preventDefault();act(async()=>{
  const f=e.target.elements,points=f.points.value.trim().split(/\r?\n/).map(line=>{const parts=line.split(',').map(x=>x.trim());if(parts.length!==2||parts.some(x=>!x||!Number.isFinite(Number(x))))throw Error('Each reading must be two finite numbers: commanded lb, measured lb');return {commandLb:Number(parts[0]),measuredLb:Number(parts[1])};});
  const record=await api('v2/calibration',{rigId:f.rigId.value,geometryId:f.geometryId.value,scaleId:f.scaleId.value,resolutionLb:Number(f.resolutionLb.value),appliedScale:Number(f.appliedScale.value),points});
  $('scale-status').textContent='Saved. Correction is pending an independent check and has not been applied to hardware.';
  $('scale-result').textContent=JSON.stringify(record,null,2);
});};
$('export').onclick=()=>act(async()=>{const data=await api('v2/calibration');const url=URL.createObjectURL(new Blob([JSON.stringify(data,null,2)],{type:'application/json'}));const a=document.createElement('a');a.href=url;a.download='joulvo-force-calibration.json';a.click();setTimeout(()=>URL.revokeObjectURL(url),1000);});
async function init(){await act(async()=>{const b=await api('bootstrap');token=b.token;sessionStorage.setItem('kinetiq-token',token);});await poll();setInterval(poll,300);setInterval(()=>{if(online&&owned)command('keepalive').catch(async e=>{owned=false;stopRequested=true;const s=await api('state').catch(()=>null);/* A finished Find zero releases the lease: not an error. */if(!s||s.state!=='disarmed'||s.fault)$('setup-error').textContent=e.message;await command('stop').catch(()=>{});});},400);}
addEventListener('pagehide',()=>{stopRequested=true;if(owned||starting)fetch('/api/command',{method:'POST',headers:{Authorization:`Bearer ${token}`,'Content-Type':'application/json'},body:JSON.stringify({action:'stop',clientId}),keepalive:true}).catch(()=>{});});
init();
