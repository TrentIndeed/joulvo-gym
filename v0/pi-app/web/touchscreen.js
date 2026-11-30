// Original film touchscreen markup/styles; live data now comes from the Pi service.
import {TrainerClient} from './client.js';
import {names,descriptions,number,travelPath,summarize} from './model.js';
const $=id=>document.getElementById(id),client=new TrainerClient();
let mode='standard',initialized=false,dragging=false,samples=[],lastTime=-1,busy=false,trainingType='free',sending=false,again=false;
// Live changes during a set (owner, Nov 24, 2026): the dial, the buttons, the sliders, the curve and the return curve, on the screen that runs the set.
const live=()=>client.owned&&client.state?.state==='running'&&client.state.setup?.homing!==true,low=()=>Number($('target').max)<=20;
async function adjust(){
 if(!live())return;if(sending){again=true;return;}sending=true;
 try{do{again=false;const p=profile();p.travelM=client.state.profile.travelM;p.repTarget=client.state.profile.repTarget;await client.request('adjust',{clientId:client.clientId,profile:p});error('');}while(again&&live());}catch(e){error(e.message);}finally{sending=false;}
}
function error(text){$('screen-error').textContent=text;$('screen-error').hidden=!text;document.querySelectorAll('.dialog-error').forEach(el=>el.remove());const dialog=document.querySelector('dialog[open]');if(text&&dialog){const p=document.createElement('p');p.className='dialog-error';p.setAttribute('role','alert');p.textContent=text;dialog.prepend(p);}}
async function act(fn){if(busy)return;busy=true;try{error('');await fn();}catch(e){error(e.message);}finally{busy=false;}}
function preview(){
 const target=Number($('target').value),intensity=Number($('modifier').value),returnMode=$('return-profile').value;
 $('target-output').textContent=`${target} LB`;$('modifier-output').textContent=`+${intensity}% · up to ${Math.min(Number($('target').max),target*(1+intensity/100)).toFixed(0)} LB`;
 $('description').textContent=descriptions[mode];$('mode-options').hidden=mode==='standard'&&['same','standard'].includes(returnMode);
 $('resistance-arc').setAttribute('aria-valuenow',target);$('resistance-arc').setAttribute('aria-valuetext',`${target} pounds base resistance`);
 document.querySelectorAll('[data-mode]').forEach(b=>{b.classList.toggle('selected',b.dataset.mode===mode);b.setAttribute('aria-pressed',String(b.dataset.mode===mode));});
 if(client.state?.state==='disarmed'||dragging)drawArc(target);
}
function profile(){return {...client.state.profile,mode,targetLb:Number($('target').value),intensityPercent:Number($('modifier').value),returnMode:$('return-profile').value,repTarget:trainingType==='goal'?12:0};}
// A paused set keeps its travel and rep target; its resistance and curve may change.
function kept(p){const s=client.state;return s.session.elapsedSeconds||s.telemetry.reps?{...p,travelM:s.profile.travelM,repTarget:s.profile.repTarget}:p;}
function fill(p){mode=p.mode;$('target').value=p.targetLb;$('modifier').value=p.intensityPercent;$('return-profile').value=p.returnMode;trainingType=p.repTarget?'goal':'free';preview();}
for(const id of ['target','modifier','return-profile']){$(id).oninput=preview;$(id).onchange=()=>{preview();adjust();};}
document.querySelectorAll('[data-mode]').forEach(b=>b.onclick=()=>{mode=b.dataset.mode;preview();adjust();});
for(const [id,way] of [['decrease',-1],['increase',1]])$(id).onclick=()=>{$('target').value=Number($('target').value)+way*(low()?1:5);preview();adjust();};
document.querySelectorAll('[data-close]').forEach(b=>b.onclick=()=>b.closest('dialog').close());
for(const [button,dialog] of [['modes','settings-dialog'],['training','training-dialog'],['past','history-dialog']])$(button).onclick=()=>act(async()=>{if(button==='past')await history();$(dialog).showModal();});
$('device-status').onclick=()=>$('device-dialog').showModal();
$('open-device').onclick=()=>{$('training-dialog').close();$('device-dialog').showModal();};
$('pair-save').onclick=()=>act(async()=>{client.setToken($('pair-token').value);$('pair-token').value='';await client.request('history');await client.poll();$('device-dialog').close();});
// Find zero (owner, Nov 10, 2026): no reference button. The cable reels in at low force;
// the stall when the knot and carabiner reach the exit sets the zero. Start waits for it.
$('find-zero').onclick=()=>act(()=>client.command('home'));
// Find zero's pull, a developer setting (owner, Nov 26, 2026): 1 to 20 lb in 1 lb steps; the trainer forgets it at restart.
const homeForce=step=>act(async()=>{const now=client.state?.setup?.homeForceLb;if(typeof now!=='number')throw new Error('This trainer program has no Find zero pull setting');
 const lb=Math.max(1,Math.min(20,Math.round(now)+step));if(lb!==now)client.acceptState?.(await client.request('home-force',{lb}));});
$('home-force-down').onclick=()=>homeForce(-1);$('home-force-up').onclick=()=>homeForce(1);
$('apply-profile').onclick=()=>act(async()=>{if(live())await adjust();else await client.request('profile',kept(profile()));$('settings-dialog').close();});
$('start').onclick=()=>act(async()=>{const s=client.state;if(['running','arming'].includes(s.state)){await client.command('stop');return;}await client.request('profile',kept(profile()));await client.command('start');$('training-dialog').close();});
for(const id of ['stop','stop-now'])$(id).onclick=()=>client.command('stop').catch(e=>error(e.message));
$('reset').onclick=()=>act(()=>client.command('reset'));
$('finish-set').onclick=()=>act(async()=>{await client.finish();samples=[];lastTime=-1;$('training-dialog').close();await history();$('history-dialog').showModal();});
document.querySelectorAll('[data-training]').forEach(b=>b.onclick=()=>{trainingType=b.dataset.training;document.querySelectorAll('[data-training]').forEach(el=>{el.classList.toggle('selected',el===b);el.setAttribute('aria-pressed',String(el===b));});});
// The arc and its knob show the set resistance; the big number shows `live` when given: during a set the pull right now, so a curve
// (eccentric, chain, band) changes it every rep (owner, Nov 27, 2026: "the big number was supposed to change and only the highlight
// slider show the set resistance").
function drawArc(force,live=force){
 const maximum=Number($('target').max)||200,fraction=Math.max(0,Math.min(1,force/maximum)),angle=(150+fraction*240)*Math.PI/180;
 $('force').textContent=low()&&live<9.95&&live%1?number(live,1):number(live);$('arc-value').setAttribute('stroke-dasharray',`${fraction*100} 100`);$('arc-knob').setAttribute('cx',200+145*Math.cos(angle));$('arc-knob').setAttribute('cy',178+145*Math.sin(angle));
}
function arcInput(event){
 if(client.state?.state!=='disarmed'&&!live())return;
 const point=new DOMPoint(event.clientX,event.clientY).matrixTransform($('resistance-arc').getScreenCTM().inverse());let angle=Math.atan2(point.y-178,point.x-200)*180/Math.PI;
 if(angle<150)angle+=360;if(angle>390)angle=angle>450?150:390;
 const step=low()?2:1;$('target').value=Math.round(step*Number($('target').max)*Math.max(0,Math.min(1,(angle-150)/240)))/step;preview();
}
$('resistance-arc').onpointerdown=e=>{dragging=true;e.currentTarget.setPointerCapture(e.pointerId);arcInput(e);};$('resistance-arc').onpointermove=e=>{if(dragging)arcInput(e);};for(const end of ['onpointerup','onpointercancel'])$('resistance-arc')[end]=()=>{if(dragging){dragging=false;adjust();}};
$('resistance-arc').onkeydown=e=>{if(client.state?.state!=='disarmed'&&!live())return;let value=Number($('target').value);if(['ArrowRight','ArrowUp'].includes(e.key))value++;else if(['ArrowLeft','ArrowDown'].includes(e.key))value--;else if(e.key==='Home')value=0;else if(e.key==='End')value=Number($('target').max);else return;e.preventDefault();$('target').value=value;preview();adjust();};
async function history(){
 const rows=(await client.request('history')).sessions,totals=summarize(rows);$('total-sets').textContent=totals.sets;$('total-reps').textContent=totals.reps;$('set-history').replaceChildren();
 if(!rows.length){const p=document.createElement('p');p.className='empty-state';p.textContent='No completed sets yet. Finish a set from Training to save it.';$('set-history').append(p);return;}
 [...rows].sort((a,b)=>new Date(b.finishedAt)-new Date(a.finishedAt)).forEach(s=>{const row=document.createElement('div');row.className='history-row';const details=document.createElement('div'),title=document.createElement('span'),meta=document.createElement('small'),count=document.createElement('strong');title.textContent=`${names[s.profile.mode]} · ${s.profile.targetLb} lb`;meta.textContent=`${new Date(s.finishedAt).toLocaleString()} · ${s.transport==='simulation'?'Simulation':'Trainer / estimated load'}`;count.textContent=`${s.reps} reps`;details.append(title,meta);row.append(details,count);$('set-history').append(row);});
}
client.addEventListener('state',({detail:s})=>{
 // Back online (Nov 27, 2026): the "Connection lost" note goes as soon as the app answers again.
 if($('screen-error').textContent.startsWith('Connection lost'))error('');
 if(!initialized){fill(s.profile);initialized=true;}
 const t=s.telemetry,x=s.setup||{},homing=x.homing===true,zeroed=x.referenced===true,active=['running','arming'].includes(s.state)&&!homing,sim=s.transport==='simulation';
 $('device-status').textContent=`${sim?'SIMULATION':'TRAINER'} · ${homing?'FINDING ZERO':s.state.toUpperCase()}${!zeroed&&!homing&&s.state==='disarmed'?' · NO ZERO':''}`;
 $('zero-status').textContent=homing?`Finding zero: reeling in slowly, ${number(x.homeTravelM,2)} m so far. Keep hands clear. Stop is always available.`:zeroed?'Zero set at the exit. Ready for a set.':s.fault?'No zero. Clear the fault, then Find zero.':'No zero yet. Pull the cable out about 10 cm and let go, then press Find zero. The cable reels in slowly until the carabiner stops at the exit; that stop sets the zero.';
 $('find-zero').textContent=homing?'Finding zero…':zeroed?'Find zero again':'Find zero';$('find-zero').classList.toggle('primary',!zeroed);
 $('find-zero').disabled=homing||active||s.state!=='disarmed'||!s.connected||!x.homingEnabled||!x.feedbackFresh;
 {const hf=x.homeForceLb,known=typeof hf==='number',idle=s.state==='disarmed'&&!homing&&s.connected;$('home-force-row').hidden=sim;$('home-force').textContent=known?`${number(hf,0)} lb`:'–';
  $('home-force-down').disabled=!known||!idle||hf<=1;$('home-force-up').disabled=!known||!idle||hf>=20;}
 const lim=s.limits.testLimit!==false;$('test-limit-state').textContent=lim?`On · the app allows up to ${s.limits.testLimitLb} lb.`:`Off · the app allows up to ${s.limits.appMaxLb} lb. The trainer's own program keeps its own limit.`;$('test-limit-on').hidden=lim;if(!lim)$('test-limit-confirm').hidden=true;$('test-limit-off').hidden=!lim||!$('test-limit-confirm').hidden;for(const id of ['test-limit-off','test-limit-on','test-limit-confirm-off'])$(id).disabled=active||homing||s.state!=='disarmed';
 {const max=s.limits.maxForceLb,was=Number($('target').max);if(max>0){$('target').max=max;if(was<=0||Number($('target').value)<=0)$('target').value=Math.min(s.profile.targetLb,max);}}/* a 0 limit while the app starts must not set the dial to 0 (Nov 27, 2026) */$('resistance-arc').setAttribute('aria-valuemax',s.limits.maxForceLb);document.querySelectorAll('.arc-end')[1].textContent=s.limits.maxForceLb;
 $('mode-chip').textContent=homing?'FIND ZERO':active?(t.positionM<.02?'PULL THE ROPE OUT':`${names[s.profile.mode].toUpperCase()} · PULL ${number(t.forceLb,1)} LB`):`SET · ${names[s.profile.mode].toUpperCase()}`;if(active&&!client.owned)$('target').value=s.profile.targetLb;drawArc(homing?t.forceLb:Number($('target').value),homing||active?Number(t.forceLb)||0:Number($('target').value));$('rep-count').textContent=String(t.reps).padStart(2,'0');$('scale').textContent=`AVG ${number(t.averageRepM,2)} M`;
 if(t.time<lastTime)samples=[];if(t.time!==lastTime){samples.push({time:t.time,positionM:t.positionM});samples=samples.filter(p=>t.time-p.time<=6).slice(-200);lastTime=t.time;seenAt=performance.now();}
 chartAvg=t.averageRepM;
 // Start stays disabled until a zero exists; Find zero is the only way to set one.
 $('start').textContent=active?'Stop set':s.session.elapsedSeconds?'Resume set':'Start set';$('start').disabled=!s.connected||s.state==='fault'||homing||(!active&&!zeroed)||(!sim&&!s.limits.hardwareEnabled);$('reset').hidden=s.state!=='fault';$('stop-now').hidden=!active&&!homing;$('past').hidden=active||homing;
 $('connection-note').textContent=s.fault?`Stopped: ${s.fault}`:homing?'Finding zero · Stop is always available.':sim?'Simulation · No motor is being driven.':'Trainer connected · Load is a torque estimate.';
 $('device-info').textContent=`${sim?'Simulator':'USB / Teensy / CAN'} · ${s.state}. Bus ${number(t.busVoltage,1)} V · motor ${number(t.motorTempC,1)} °C · driver ${number(t.fetTempC,1)} °C.`;
 $('training-progress').textContent=`${t.reps}${s.profile.repTarget?` / ${s.profile.repTarget}`:''} reps this set`;$('training-cadence').textContent=`${Math.floor(s.session.elapsedSeconds)} seconds`;
 for(const el of document.querySelectorAll('#settings-dialog input,#settings-dialog select,#settings-dialog .mode,#apply-profile,#increase,#decrease'))el.disabled=homing||(active&&!live());
 $('settings-note').textContent=homing?'Settings wait until Find zero ends.':active?(live()?'Changes apply at once; the pull moves there gradually.':'This set runs on another screen.'):'Settings apply at Start, and can be changed during the set.';
});
// The test limit: off only through its confirm step; on in one press. The service checks the confirmation too.
$('test-limit-off').onclick=()=>{$('test-limit-confirm').hidden=false;$('test-limit-off').hidden=true;};
$('test-limit-cancel').onclick=()=>{$('test-limit-confirm').hidden=true;$('test-limit-off').hidden=false;};
$('test-limit-confirm-off').onclick=()=>act(async()=>{await client.request('test-limit',{on:false,confirm:'turn-off-3lb-test-limit'});$('test-limit-confirm').hidden=true;await client.poll();});
$('test-limit-on').onclick=()=>act(async()=>{await client.request('test-limit',{on:true});await client.poll();});
client.addEventListener('error',({detail})=>error(detail));client.addEventListener('offline',()=>{$('device-status').textContent='DISCONNECTED';$('start').disabled=true;error('Connection lost. Reconnect before starting a set.');});
client.connect().catch(e=>error(e.message));
// The rep travel graph scrolls on every frame (owner, Nov 26, 2026: "graph framerate on touchscreen is really bad"): the right edge moves on
// from the newest reading for up to 0.25 s, so it glides between readings instead of jumping 5 times a second.
let chartAvg=.8,seenAt=0,drawn='';
function chartFrame(){
 const end=lastTime<0?0:lastTime+Math.min(.25,(performance.now()-seenAt)/1000),path=travelPath(samples,chartAvg,400,125,end);
 if(path!==drawn){drawn=path;$('line').setAttribute('d',path);$('area').setAttribute('d',path?`${path} L400,117 L0,117 Z`:'');$('cursor').setAttribute('r','0');}
 requestAnimationFrame(chartFrame);
}
requestAnimationFrame(chartFrame);
