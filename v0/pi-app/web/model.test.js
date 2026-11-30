import test from 'node:test';import assert from 'node:assert/strict';
import {travelPath,summarize,nextSet,number} from './model.js';
test('travel graph uses common average rather than stretching short reps',()=>{assert.equal(travelPath([{time:0,positionM:0},{time:6,positionM:.4}],.8),'M0.0,172.0 L480.0,100.7');});
test('graph discards stale samples and bounds output',()=>{assert.equal(travelPath([{time:0,positionM:10},{time:8,positionM:-5}],.8),'M480.0,172.0');});
test('history aggregates actual completed sets only',()=>{assert.deepEqual(summarize([]),{sets:0,reps:0,minutes:0,workJ:0});assert.deepEqual(summarize([{reps:10,durationSeconds:90,workJ:300}]),{sets:1,reps:10,minutes:1.5,workJ:300});});
test('session progression advances sets then exercises and never wraps automatically',()=>{const p=[{sets:2},{sets:1}];assert.deepEqual(nextSet(p,0,1),{exercise:0,set:2,done:false});assert.deepEqual(nextSet(p,0,2),{exercise:1,set:1,done:false});assert.deepEqual(nextSet(p,1,1),{exercise:1,set:1,done:true});});
test('missing telemetry is visibly unknown',()=>{assert.equal(number(null),'—');assert.equal(number(0),'0');});
