export const names={standard:'Standard',eccentric:'Eccentric',chain:'Chain',band:'Band','reverse-chain':'Reverse Chain'};
export const descriptions={standard:'Steady load through the full rep.',eccentric:'Extra resistance on the return.',chain:'Resistance rises evenly with cable travel.',band:'Resistance builds gradually, then more sharply.', 'reverse-chain':'Starts heavier and eases as you extend.'};
export const number=(value,digits=0)=>Number.isFinite(value)?value.toFixed(digits):'—';
// end: the time at the right edge (the touchscreen moves it on every frame, Nov 26, 2026); by default the newest sample's.
export function travelPath(samples,average,width=480,height=180,end){
 if(!samples.length)return '';
 const last=samples.at(-1);end=Math.max(end??last.time,last.time);const scale=Math.max(.05,average||.8)*1.15;
 const shown=end>last.time?[...samples,{time:end,positionM:last.positionM}]:samples;
 return shown.filter(s=>end-s.time<=6).map((s,i)=>`${i?'L':'M'}${Math.max(0,width*(1-(end-s.time)/6)).toFixed(1)},${(height-8-(height-16)*Math.max(0,Math.min(1,s.positionM/scale))).toFixed(1)}`).join(' ');
}
export function summarize(sessions){return {sets:sessions.length,reps:sessions.reduce((sum,s)=>sum+(s.reps||0),0),minutes:sessions.reduce((sum,s)=>sum+(s.durationSeconds||0),0)/60,workJ:sessions.reduce((sum,s)=>sum+(s.workJ||0),0)};}
export function nextSet(plan,exercise,set){
 if(!plan.length)return {exercise:0,set:1,done:true};
 if(set<plan[exercise].sets)return {exercise,set:set+1,done:false};
 if(exercise+1<plan.length)return {exercise:exercise+1,set:1,done:false};
 return {exercise,set,done:true};
}
