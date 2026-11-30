import test from 'node:test';import assert from 'node:assert/strict';
import {TrainerClient} from './client.js';
globalThis.sessionStorage={getItem:()=>'',setItem:()=>{}};
const deferred=()=>{let resolve;const promise=new Promise(r=>resolve=r);return {promise,resolve};};
test('a pre-start poll cannot clear ownership after a successful start',async()=>{
 const c=new TrainerClient(),old=deferred();let requests=0;
 c.request=async(path,body)=>{if(path==='state'){requests++;if(requests===1)return old.promise;return {owner:c.clientId,state:'running'};}return {ok:true};};
 const poll=c.poll(),start=c.command('start');await Promise.resolve();assert.equal(c.transitioning,true);
 old.resolve({owner:null,state:'disarmed'});await poll;await start;assert.equal(c.owned,true);assert.equal(c.state.state,'running');
});
test('stop interrupts a pending start and is repeated after acknowledgement',async()=>{
 const c=new TrainerClient(),pending=deferred(),calls=[];
 c.request=async(path,body)=>{calls.push(body?.action||path);if(body?.action==='start')return pending.promise;if(path==='state')return {owner:null,state:'disarmed'};return {ok:true};};
 const start=c.command('start');await Promise.resolve();await c.command('stop');pending.resolve({ok:true});await start;
 assert.equal(c.owned,false);assert.deepEqual(calls,['start','stop','stop','state']);
});
test('failed state refresh after start triggers best-effort stop',async()=>{
 const c=new TrainerClient(),calls=[];c.request=async(path,body)=>{calls.push(body?.action||path);if(path==='state')throw new Error('offline');return {};};
 await assert.rejects(c.command('start'),/offline/);assert.equal(c.owned,false);assert.deepEqual(calls,['start','state','stop']);
});
test('in-flight heartbeat at normal rep target completion is not a connection error',async()=>{
 const c=new TrainerClient(),events=[],calls=[];c.owned=true;c.addEventListener('error',e=>events.push(e.detail));
 c.request=async(path,body)=>{calls.push(body?.action||path);if(body?.action==='keepalive'){const e=new Error('This client does not hold the control lease');e.status=409;throw e;}if(path==='state')return {state:'disarmed',owner:null,fault:null};return {};};
 await c.heartbeat();assert.deepEqual(events,[]);assert.equal(c.owned,false);assert.deepEqual(calls,['keepalive','state','stop']);
});
test('a failed heartbeat with a fault remains visible and requests stop',async()=>{
 const c=new TrainerClient(),events=[],calls=[];c.owned=true;c.addEventListener('error',e=>events.push(e.detail));
 c.request=async(path,body)=>{calls.push(body?.action||path);if(body?.action==='keepalive'){const e=new Error('lease ended');e.status=409;throw e;}if(path==='state')return {state:'fault',owner:null,fault:'lease_expired'};return {};};
 await c.heartbeat();assert.equal(events.length,1);assert.equal(c.owned,false);assert.deepEqual(calls,['keepalive','state','stop']);
});
test('Find zero holds the lease; a failed Find zero requests stop',async()=>{
 const c=new TrainerClient(),calls=[];
 c.request=async(path,body)=>{calls.push(body?.action||path);if(path==='state')return {owner:c.clientId,state:'running',setup:{homing:true}};return {};};
 await c.command('home');assert.equal(c.owned,true);assert.deepEqual(calls,['home','state']);
 const d=new TrainerClient(),seen=[];
 d.request=async(path,body)=>{seen.push(body?.action||path);if(body?.action==='home')throw new Error('Find zero is not commissioned');return {};};
 await assert.rejects(d.command('home'),/not commissioned/);assert.equal(d.owned,false);assert.deepEqual(seen,['home','stop']);
});
test('reload retains set identity but never resumes control automatically',async()=>{
 const previous=globalThis.sessionStorage,stored=new Map();
 globalThis.sessionStorage={getItem:key=>stored.get(key)||null,setItem:(key,value)=>stored.set(key,value)};
 try{
  const before=new TrainerClient();before.owned=true;
  const after=new TrainerClient();assert.equal(after.clientId,before.clientId);assert.equal(after.owned,false);
  const commands=[];after.request=async(path,body)=>{if(body)commands.push(body);if(path==='state')return {state:'running',owner:before.clientId,fault:null};return {};};
  await after.command('start');assert.equal(after.owned,true);assert.equal(commands[0].clientId,before.clientId);
  await after.finish();assert.equal(commands.at(-1).clientId,before.clientId);assert.equal(after.owned,false);
 }finally{globalThis.sessionStorage=previous;}
});
