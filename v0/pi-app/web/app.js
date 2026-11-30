import {TrainerClient} from './client.js';
import {names,descriptions,number,travelPath,summarize,nextSet} from './model.js';
const $=id=>document.getElementById(id),client=new TrainerClient();
let mode='standard',initialized=false,samples=[],lastTime=-1,plan=[],sessions=[],days=7,progress={exercise:0,set:1,done:false},plannedActive=false,restUntil=0,busy=false;
const escape=s=>String(s).replace(/[&<>"']/g,c=>({'&':'&amp;','<':'&lt;','>':'&gt;','"':'&quot;',"'":'&#39;'}[c]));
function message(text){$('error').textContent=text;$('error').hidden=!text;document.querySelectorAll('.dialog-error').forEach(el=>el.remove());const dialog=document.querySelector('dialog[open]');if(text&&dialog){const p=document.createElement('p');p.className='error dialog-error';p.setAttribute('role','alert');p.textContent=text;dialog.prepend(p);}}
async function act(fn){if(busy)return;busy=true;try{message('');await fn();}catch(e){message(e.message);}finally{busy=false;}}
function show(page){document.querySelectorAll('[data-page]').forEach(el=>el.hidden=el.dataset.page!==page);document.querySelectorAll('[data-tab]').forEach(el=>{if(el.dataset.tab===page)el.setAttribute('aria-current','page');else el.removeAttribute('aria-current');});if(page==='history')loadHistory().catch(e=>message(e.message));window.scrollTo(0,0);}
document.querySelectorAll('[data-tab]').forEach(b=>b.onclick=()=>show(b.dataset.tab));
for(const [key,label] of Object.entries(names)){const b=document.createElement('button');b.textContent=label;b.dataset.mode=key;b.onclick=()=>{mode=key;preview();};$('modes').append(b);}
function preview(){
 $('load-value').textContent=$('load').value;$('intensity-value').textContent=`${$('intensity').value}%`;
 $('profile-description').textContent=descriptions[mode];
 const overload=mode!=='standard'||!['same','standard'].includes($('return-mode').value);
 $('peak-load').textContent=overload?`Up to ${Math.min(Number($('load').max),Number($('load').value)*(1+Number($('intensity').value)/100)).toFixed(0)} lb within the configured limit.`:'Constant resistance through the selected profile.';
 document.querySelectorAll('[data-mode]').forEach(b=>b.setAttribute('aria-pressed',String(b.dataset.mode===mode)));
}
for(const id of ['load','intensity','return-mode','travel','rep-target'])$(id).addEventListener('input',preview);
function currentProfile(){return {mode,targetLb:Number($('load').value),returnMode:$('return-mode').value,intensityPercent:Number($('intensity').value),travelM:Number($('travel').value),repTarget:Number($('rep-target').value)};}
function fillProfile(p){mode=p.mode;for(const [id,key] of [['load','targetLb'],['return-mode','returnMode'],['intensity','intensityPercent'],['travel','travelM'],['rep-target','repTarget']])$(id).value=p[key];preview();}
async function start(profile){await client.request('profile',profile);await client.command('start');samples=[];lastTime=-1;show('live');}
$('start').onclick=()=>act(async()=>{
 const s=client.state,unfinished=s.session.elapsedSeconds>0||s.telemetry.reps>0;
 if(unfinished){
  const draft=currentProfile();if(Object.keys(draft).some(key=>draft[key]!==s.profile[key]))throw new Error('Finish and save the current set before changing its resistance profile.');
  await client.command('start');show('live');
 }else{plannedActive=false;await start(currentProfile());}
});
document.querySelectorAll('[data-stop]').forEach(b=>b.onclick=()=>client.command('stop').catch(e=>message(e.message)));
$('reset-fault').onclick=()=>act(()=>client.command('reset'));
async function finishSet(){
 const result=await client.finish();
 if(plannedActive&&!result.saved){plannedActive=false;restUntil=0;renderPlan();show('session');message('There was no current set to save. Your planned set has not advanced.');return;}
 if(plannedActive){const exercise=plan[progress.exercise];restUntil=Date.now()+(exercise?.restSeconds||0)*1000;progress=nextSet(plan,progress.exercise,progress.set);plannedActive=false;renderPlan();show('session');}
 else show('history');
 await loadHistory();
}
$('finish').onclick=()=>act(finishSet);$('finish-planned').onclick=()=>act(finishSet);
client.addEventListener('state',({detail:s})=>{
 if(!initialized){fillProfile(s.profile);initialized=true;}
 const active=['running','arming'].includes(s.state),t=s.telemetry,sim=s.transport==='simulation',x=s.setup||{},homing=x.homing===true,zeroed=x.referenced===true;
 $('connection').textContent=`${sim?'Simulation':'Trainer'} · ${s.state}`;$('connection').classList.toggle('fault',s.state==='fault');
 $('notice').hidden=false;$('notice').textContent=sim?'Simulation · The app is connected to the training simulator. No motor is being driven.':!s.limits.hardwareEnabled?'Hardware connected · Motor control is disabled until commissioning is complete.':'Connected to trainer · Load is estimated from motor torque.';
 if(s.fault){$('notice').textContent=`Stopped · ${s.fault}. Correct the cause before clearing the fault.`;}
 if(!s.fault&&homing)$('notice').textContent='Finding zero · the cable is reeling in slowly to the exit. Stop is always available.';
 else if(!s.fault&&!zeroed&&!active)$('notice').textContent+=' Find zero before your first set: tap the status badge at the top, then Cable zero.';
 if(active&&!homing&&s.owner!==client.clientId)$('notice').textContent+=' Another screen controls this set.';
 $('zero-status').textContent=homing?`Finding zero: ${number(x.homeTravelM,2)} m reeled in so far.`:zeroed?'Zero set at the exit.':'No zero yet. Pull the cable out about 10 cm and let go first.';
 $('find-zero').textContent=homing?'Finding zero…':zeroed?'Find zero again':'Find zero';
 $('find-zero').disabled=homing||s.state!=='disarmed'||!s.connected||!x.homingEnabled||!x.feedbackFresh;
 for(const el of document.querySelectorAll('#modes button,#load,#intensity,#return-mode,#travel,#rep-target'))el.disabled=active;
 $('load').max=s.limits.maxForceLb;$('limit-label').textContent=`${s.limits.maxForceLb} lb`;
 $('start').disabled=active||s.state==='fault'||!s.connected||!zeroed||(!sim&&!s.limits.hardwareEnabled); // Start waits for Find zero
 $('start').textContent=s.session.elapsedSeconds>0||t.reps>0?'Resume set':'Start set';
 $('reset-fault').hidden=s.state!=='fault';
 $('live-caption').textContent=`${names[s.profile.mode]||s.profile.mode} · ${s.profile.targetLb} lb base${s.profile.repTarget?` · ${s.profile.repTarget} rep target`:''}`;
 $('travel-value').textContent=`${number(t.positionM,2)} m`;$('average').textContent=`Average ${number(t.averageRepM,2)} m`;
 $('reps').textContent=number(t.reps);$('force').textContent=number(t.forceLb);$('force-label').textContent=sim?'SIM LOAD / LB':'EST LOAD / LB';$('speed').textContent=number(t.peakVelocityMps,2);
 const elapsed=Math.floor(s.session.elapsedSeconds||0);$('elapsed').textContent=`${Math.floor(elapsed/60)}:${String(elapsed%60).padStart(2,'0')}`;$('work').textContent=`${number(s.session.workJ)} joules of positive cable work`;
 $('status-text').textContent=s.fault?`Stopped: ${s.fault}`:homing?'Finding zero. Stop at any time.':active?'Set in progress. Stop at any time.':!zeroed?'Find zero before your first set.':t.reps?'Set stopped. Finish & save to keep your progress.':'Ready for a new set.';
 if(t.time<lastTime){samples=[];}if(t.time!==lastTime){samples.push({time:t.time,positionM:t.positionM});samples=samples.filter(p=>t.time-p.time<=6).slice(-180);lastTime=t.time;}
 $('travel-line').setAttribute('d',travelPath(samples,t.averageRepM));
 $('device-info').textContent=`${sim?'Simulator':'USB / Teensy / CAN'} · ${s.state}. Bus ${number(t.busVoltage,1)} V · motor ${number(t.motorTempC,1)} °C · driver ${number(t.fetTempC,1)} °C. ${sim?'No hardware connection.':'Force is a torque estimate, not a load-cell reading.'}`;
 renderPlanProgress();
});
client.addEventListener('offline',()=>{$('connection').textContent='Disconnected';$('connection').classList.add('fault');$('notice').hidden=false;$('notice').textContent='Connection lost. Controls are unavailable. Reconnect, then start a new set explicitly.';$('start').disabled=true;$('start-planned').disabled=true;});
client.addEventListener('error',({detail})=>message(detail));
$('find-zero').onclick=()=>act(()=>client.command('home')); // no reference button: the stall at the exit sets the zero
$('connection').onclick=()=>$('pair-dialog').showModal();$('pair-save').onclick=()=>act(async()=>{client.setToken($('pair-token').value);$('pair-token').value='';await Promise.all([loadPlan(),loadHistory()]);await client.poll();$('pair-dialog').close();});
async function loadPlan(){const data=await client.request('plan');plan=data.exercises;renderPlan();}
function renderPlan(){
 $('plan-summary').textContent=`${plan.length} exercises · ${plan.reduce((n,e)=>n+e.sets,0)} sets`;
 $('exercise-list').innerHTML=plan.length?plan.map((e,i)=>`<article class="card exercise ${i===progress.exercise&&!progress.done?'active':''}"><span class="index">${String(i+1).padStart(2,'0')}</span><div class="exercise-detail"><h2>${escape(e.name)}</h2><p>${e.sets} sets / ${e.reps} reps / ${e.restSeconds}s rest</p></div><strong>${e.loadLb} lb</strong></article>`).join(''):'<p class="empty">Add your first exercise to build a repeatable session.</p>';
 renderPlanProgress();
}
function renderPlanProgress(){
 const e=plan[progress.exercise],remaining=Math.max(0,Math.ceil((restUntil-Date.now())/1000)),s=client.state,active=s&&['running','arming'].includes(s.state);
 $('session-label').textContent=progress.done?'SESSION COMPLETE':plannedActive?'CURRENT SET':remaining?'RECOVERY':'READY WHEN YOU ARE';
 $('next-exercise').textContent=progress.done?'All planned sets saved':e?.name||'Build your session';
 $('set-instruction').textContent=progress.done?'Your completed sets are in History.':e?`${plannedActive?'Current':'Next'}: set ${progress.set} of ${e.sets} · ${e.reps} reps · ${e.loadLb} lb${remaining?` · rest ${remaining}s`:''}`:'Add an exercise to get started.';
 $('start-planned').hidden=plannedActive||progress.done;$('finish-planned').hidden=!plannedActive;
 $('start-planned').disabled=!e||!client.online||Boolean(active)||remaining>0||s?.state==='fault'||s?.setup?.referenced!==true||(s?.transport==='serial'&&!s?.limits.hardwareEnabled);
 $('start-planned').textContent=remaining?`Rest · ${remaining}s`:'Start planned set';
 $('edit-plan').disabled=plannedActive||Boolean(active);$('restart-plan').disabled=plannedActive||Boolean(active);
 $('film-routine').disabled=plannedActive||Boolean(active);$('film-routine').hidden=plan.length>0;
}
$('start-planned').onclick=()=>act(async()=>{const e=plan[progress.exercise];if(!e||progress.done)return;const p={...currentProfile(),targetLb:e.loadLb,repTarget:e.reps};await start(p);fillProfile(p);plannedActive=true;renderPlan();});
$('restart-plan').onclick=()=>{progress={exercise:0,set:1,done:false};restUntil=0;renderPlan();};
function addPlanRow(e={name:'',sets:3,reps:10,restSeconds:90,loadLb:20}){
 const row=document.createElement('div');row.className='plan-row';row.innerHTML=`<label>Exercise<input required name="name" type="text" maxlength="80" value="${escape(e.name)}" placeholder="Cable row"></label><div class="fields">${[['sets','Sets',1,20],['reps','Reps',1,100],['restSeconds','Rest',0,600],['loadLb','Load',0,200]].map(([key,label,min,max])=>`<label>${label}<input required name="${key}" type="number" min="${min}" max="${max}" step="1" value="${e[key]}"></label>`).join('')}</div><button type="button" class="remove">Remove exercise</button>`;row.querySelector('button').onclick=()=>row.remove();$('plan-rows').append(row);
}
$('edit-plan').onclick=()=>{$('plan-rows').replaceChildren();plan.forEach(addPlanRow);if(!plan.length)addPlanRow();$('plan-dialog').showModal();};$('close-plan').onclick=()=>$('plan-dialog').close();$('add-exercise').onclick=()=>addPlanRow();
$('film-routine').onclick=()=>{
 $('plan-rows').replaceChildren();
 [{name:'Cable row',sets:3,reps:10,restSeconds:90,loadLb:80},{name:'Split squat',sets:3,reps:8,restSeconds:90,loadLb:60},{name:'Lateral raise',sets:3,reps:12,restSeconds:60,loadLb:15}].forEach(addPlanRow);
 $('plan-dialog').showModal();
};
$('plan-form').onsubmit=e=>{e.preventDefault();act(async()=>{const exercises=[...$('plan-rows').children].map(row=>Object.fromEntries([...row.querySelectorAll('input')].map(input=>[input.name,input.name==='name'?input.value:Number(input.value)])));await client.request('plan',{exercises});plan=exercises;progress={exercise:0,set:1,done:false};restUntil=0;renderPlan();$('plan-dialog').close();});};
async function loadHistory(){sessions=(await client.request('history')).sessions;renderHistory();}
document.querySelectorAll('[data-days]').forEach(b=>b.onclick=()=>{days=Number(b.dataset.days);document.querySelectorAll('[data-days]').forEach(el=>el.setAttribute('aria-pressed',String(el===b)));renderHistory();});
function renderHistory(){
 const filtered=sessions.filter(s=>!days||Date.now()-new Date(s.finishedAt).getTime()<days*86400000),summary=summarize(filtered);
 $('history-count').textContent=summary.sets;$('history-minutes').textContent=`${summary.minutes.toFixed(1)} minutes · ${summary.reps} reps`;$('history-work').textContent=`${(summary.workJ/1000).toFixed(1)} kJ`;
 $('history-list').innerHTML=filtered.length?[...filtered].sort((a,b)=>new Date(b.finishedAt)-new Date(a.finishedAt)).map(s=>`<article class="card history-row"><div><h3>${escape(names[s.profile.mode]||s.profile.mode)} · ${s.profile.targetLb} lb</h3><p>${escape(new Date(s.finishedAt).toLocaleString())} · ${s.transport==='simulation'?'SIMULATION':'TRAINER / ESTIMATED LOAD'}</p></div><strong>${s.reps} reps</strong></article>`).join(''):'<p class="empty">No saved sets yet.<br>Finish a set to see your progress here.</p>';
 const dayRows=Array.from({length:7},(_,i)=>{const date=new Date();date.setDate(date.getDate()-6+i);const stamp=date.toDateString();return {label:date.toLocaleDateString(undefined,{weekday:'narrow'}),value:filtered.filter(s=>new Date(s.finishedAt).toDateString()===stamp).reduce((n,s)=>n+(s.workJ||0),0)};}),max=Math.max(1,...dayRows.map(d=>d.value));
 $('volume-bars').innerHTML=dayRows.map(d=>`<div title="${Math.round(d.value)} J"><i></i><span>${escape(d.label)}</span></div>`).join('');
 [...$('volume-bars').querySelectorAll('i')].forEach((bar,i)=>{bar.style.height=`${Math.max(2,dayRows[i].value/max*100)}px`;});
}
preview();setInterval(renderPlanProgress,500);client.connect().then(()=>Promise.all([loadPlan(),loadHistory()])).catch(e=>message(e.message));
