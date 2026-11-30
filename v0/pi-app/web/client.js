export class TrainerClient extends EventTarget {
 constructor(){
  super();this.state=null;this.online=false;this.owned=false;this.pollPromise=null;this.transitioning=false;this.beating=false;
  this.token=sessionStorage.getItem('kinetiq-token')||'';
  // Preserve the stopped set's owner across reloads and navigation between the
  // companion and touchscreen in this tab. Restoring identity does not arm or
  // restore heartbeat ownership: an explicit successful Start is still needed.
  this.clientId=sessionStorage.getItem('kinetiq-client-id')||crypto.randomUUID?.()||`tab-${Date.now()}-${Math.random()}`;
  sessionStorage.setItem('kinetiq-client-id',this.clientId);
 }
 emit(type,detail){this.dispatchEvent(new CustomEvent(type,{detail}));}
 // After the app restarts it has a new key: on the trainer's own screen fetch it again once and repeat the request (Nov 27, 2026).
 async request(path,body,again=true){
  try{return await this.send(path,body);}
  catch(e){if(!(again&&e.status===401&&path!=='bootstrap'))throw e;
   const data=await this.send('bootstrap');this.token=data.token;try{sessionStorage.setItem('kinetiq-token',this.token);}catch{}return this.send(path,body);}
 }
 async send(path,body){
  const response=await fetch(`/api/${path}`,{method:body===undefined?'GET':'POST',headers:{...(this.token?{'Authorization':`Bearer ${this.token}`} : {}),...(body===undefined?{}:{'Content-Type':'application/json'})},body:body===undefined?undefined:JSON.stringify(body),signal:AbortSignal.timeout(2500),cache:'no-store'});
  const data=await response.json();if(!response.ok){const error=new Error(data.error||`Request failed (${response.status})`);error.status=response.status;throw error;}return data;
 }
 async connect(){
  try{const data=await this.request('bootstrap');this.token=data.token;sessionStorage.setItem('kinetiq-token',this.token);}catch{/* Remote access requires a locally configured pairing token. */}
  await this.poll();this.pollTimer=setInterval(()=>this.poll(),50);
  this.beatTimer=setInterval(()=>this.heartbeat(),400);
  addEventListener('pagehide',()=>this.release());
  // A hidden controller must never keep an unattended motor session alive.
  document.addEventListener('visibilitychange',()=>{if(document.hidden&&this.owned)this.command('stop').catch(()=>{});});
 }
 async heartbeat(){
  if(!this.owned||this.beating)return;this.beating=true;
  try{await this.request('command',{action:'keepalive',clientId:this.clientId});}
  catch(e){
   this.owned=false;
   // A target-complete stop releases the lease before the browser's next poll.
   // Confirm that normal stop before presenting an in-flight 409 as a fault.
   // A trainer fault also releases the lease (Nov 27, 2026): then the screen shows that fault, not a lost connection.
   let normalStop=false,faulted=false;
   if(e.status===409){try{const state=await this.request('state');this.acceptState(state);normalStop=state.state==='disarmed'&&!state.fault;faulted=state.state==='fault'&&!!state.fault;if(faulted)this.emit('error',`Stopped: ${state.fault}`);}catch{}}
   this.request('command',{action:'stop',clientId:this.clientId}).catch(()=>{});
   if(!normalStop&&!faulted)this.emit('error',`Control connection lost: ${e.message}`);
  }finally{this.beating=false;}
 }
 acceptState(state){this.state=state;this.online=true;if(state.owner!==this.clientId||!['running','arming'].includes(state.state))this.owned=false;this.emit('state',state);}
 async poll(){if(this.transitioning)return;if(this.pollPromise)return this.pollPromise;this.pollPromise=(async()=>{try{this.acceptState(await this.request('state'));}catch(e){this.online=false;this.owned=false;this.emit('offline',e.message);}finally{this.pollPromise=null;}})();return this.pollPromise;}
 setToken(token){this.token=token.trim();sessionStorage.setItem('kinetiq-token',this.token);}
 async transition(path,body,wantsControl=false){
  if(this.transitioning)throw new Error('A trainer command is already pending.');
  this.transitioning=true;this.stopRequested=false;this.owned=false;
  try{
   // Drain any pre-command snapshot before changing ownership. Interval polls
   // cannot race a successful start and replace it with an old disarmed state.
   if(this.pollPromise)await this.pollPromise;
   const result=await this.request(path,body);
   if(this.stopRequested)await this.request('command',{action:'stop',clientId:this.clientId});
   this.acceptState(await this.request('state'));
   this.owned=wantsControl&&!this.stopRequested&&this.state.owner===this.clientId&&['running','arming'].includes(this.state.state);
   return result;
  }catch(e){if(wantsControl)this.request('command',{action:'stop',clientId:this.clientId}).catch(()=>{});throw e;}
  finally{this.transitioning=false;}
 }
 async command(action){
  // Stop can interrupt a slow start; repeat it after that transition so a late
  // start acknowledgement cannot re-establish ownership or resume motion.
  if(action==='stop'&&this.transitioning){this.stopRequested=true;this.owned=false;return this.request('command',{action,clientId:this.clientId});}
  // Find zero ('home') holds the control lease like a set: keepalive, and stop if hidden.
  return this.transition('command',{action,clientId:this.clientId},action==='start'||action==='home');
 }
 async finish(){return this.transition('finish',{clientId:this.clientId});}
 release(){if(!this.owned)return;this.owned=false;fetch('/api/command',{method:'POST',headers:{'Content-Type':'application/json','Authorization':`Bearer ${this.token}`},body:JSON.stringify({action:'stop',clientId:this.clientId}),keepalive:true}).catch(()=>{});}
}
